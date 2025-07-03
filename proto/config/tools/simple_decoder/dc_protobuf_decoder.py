#!/usr/bin/python3

# SPDX-License-Identifier: BSD-2-Clause-Patent
#
# SPDX-FileCopyrightText: Copyright (c) 2023 SoftAtHome
#
# Redistribution and use in source and binary forms, with or
# without modification, are permitted provided that the following
# conditions are met:
#
# 1. Redistributions of source code must retain the above copyright
# notice, this list of conditions and the following disclaimer.
#
# 2. Redistributions in binary form must reproduce the above
# copyright notice, this list of conditions and the following
# disclaimer in the documentation and/or other materials provided
# with the distribution.
#
# Subject to the terms and conditions of this license, each
# copyright holder and contributor hereby grants to those receiving
# rights under this license a perpetual, worldwide, non-exclusive,
# no-charge, royalty-free, irrevocable (except for failure to
# satisfy the conditions of this license) patent license to make,
# have made, use, offer to sell, sell, import, and otherwise
# transfer this software, where such license applies only to those
# patent claims, already acquired or hereafter acquired, licensable
# by such copyright holder or contributor that are necessarily
# infringed by:
#
# (a) their Contribution(s) (the licensed copyrights of copyright
# holders and non-copyrightable additions of contributors, in
# source or binary form) alone; or
#
# (b) combination of their Contribution(s) with the work of
# authorship to which such Contribution(s) was added by such
# copyright holder or contributor, if, at the time the Contribution
# is added, such addition causes such combination to be necessarily
# infringed. The patent license shall not apply to any other
# combinations which include the Contribution.
#
# Except as expressly stated above, no rights or licenses from any
# copyright holder or contributor is granted under this license,
# whether expressly, by implication, estoppel or otherwise.
#
# DISCLAIMER
#
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
# CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
# INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
# MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
# DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR
# CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
# SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
# LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
# USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
# AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
# LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
# ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
# POSSIBILITY OF SUCH DAMAGE.


import sys
import argparse
import base64
import os
import importlib
import ssl
import json
import paho.mqtt.client as mqtt
from google.protobuf.json_format import MessageToJson

sys.path.append('./protobuf_modules')

from protobuf_modules import common_pb2
import protobuf_modules.cloudevent_pb2 as cloudevent_pb2


# Directory containing your protobuf modules
protobuf_dir = "protobuf_modules"

# Get a list of all .py files in the directory
protobuf_files = [f for f in os.listdir(protobuf_dir) if f.endswith(".py")]


# Function to recursively resolve Any fields and convert to JSON
def resolve_any_fields(event):
    # Get the message type from the type_url
    type_url_parts = event.proto_data.type_url.split('/')
    if len(type_url_parts) != 2:
        return

    message_name = type_url_parts[1]

    # Import all protobuf modules
    for protobuf_file in protobuf_files:
        # Extract module name
        module_name = protobuf_file[:-3]  # Remove the ".py" extension
        # Import module
        try:
            module = importlib.import_module(f"{protobuf_dir}.{module_name}")
        except:
            module = None
            continue
        # Check if the message class is in the module
        if hasattr(module, message_name):
            message_class = getattr(module, message_name)
            break
        else:
            module = None

    if module is None:
        return

    # Parse proto_data
    event_data = message_class()
    event.proto_data.Unpack(event_data)

    # Replace the field with the resolved message in JSON format
    event.proto_data = event_data


# Print protobuf message in JSON format
def print_protobuf_message(message):
    # Convert the protobuf message to JSON with indentation
    json_message = MessageToJson(message, including_default_value_fields=True, indent=4)
    # Print the indented JSON
    print(json.dumps(json.loads(json_message), indent=4))


# Callback when the MQTT client connects to the broker
def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print("Connected to MQTT broker successfully")
    else:
        print(f"Connection failed with error code {rc}")
        client.disconnect()


# Callback when a message is received from the MQTT topic
def on_message(client, userdata, msg, print_mode):
    try:
        # Decode base64
        decoded_data = base64.b64decode(msg.payload)

        # Parse the protobuf message
        protobuf_message = cloudevent_pb2.CloudEventBatch()
        protobuf_message.ParseFromString(decoded_data)

        # Resolve Any fields in the protobuf message
        for event in protobuf_message.events:
            resolve_any_fields(event)

        if print_mode in ["all", "batch"]:
            # Print the whole message
            print("Received message:")
            print_protobuf_message(protobuf_message)
            print()

        if print_mode in ["all", "event"]:
            for event in protobuf_message.events:
                # Display events
                print("Received event:")
                print_protobuf_message(event)
                print()

        if print_mode in ["all", "data"]:
            for event in protobuf_message.events:
                # Display events' data
                print("Received event data:")
                print(f"{event.type}:")
                print_protobuf_message(event.proto_data)
                print()

    except Exception as e:
        print("Error:", e)





def build_parser(parser):
    parser.add_argument("--broker_host", default="192.168.1.100", help="MQTT broker host (default: 192.168.1.100)")
    parser.add_argument("-p", "--port", type=int, default=1883, help="Port number for MQTT broker (default: 1883)")
    parser.add_argument("-t", "--topic", default="sah/to/service/eyeson/prpl_lan/#", help="MQTT topic (default: sah/to/service/eyeson/prpl_lan/#)")
    parser.add_argument("--client_cert", help="Path to client certificate")
    parser.add_argument("--private_key", help="Path to private key")
    parser.add_argument("--ca_cert", help="Path to CA certificate")
    parser.add_argument("-u", "--username", help="MQTT username")
    parser.add_argument("-P", "--password", help="MQTT password")
    parser.add_argument("--print_mode", choices=["batch", "event", "data", "all"], default="data",
                        help="Print mode for received messages (possible values: batch, event, data, all) (default: data)")



def main():
    parser = argparse.ArgumentParser(description="MQTT Client")
    build_parser(parser)
    args = parser.parse_args()

    # Display configuration
    print("dc_protobuf_decoder is configured with the following parameters:")
    for arg, value in vars(args).items():
        print(f"- {arg}: {value}")
    print()

    # Create an MQTT client with SSL/TLS support
    client = mqtt.Client()
    client.on_connect = on_connect
    client.on_message = lambda client, userdata, message: on_message(client, userdata, message, args.print_mode)

    # Set TLS options (for secure connection)
    if args.ca_cert:
        client.tls_set(ca_certs=args.ca_cert, certfile=args.client_cert, keyfile=args.private_key, tls_version=ssl.PROTOCOL_TLS)

    # Set username and password
    if args.username and args.password:
        client.username_pw_set(args.username, args.password)

    # Connect to the MQTT broker
    client.connect(args.broker_host, args.port, 60)

    # Subscribe to the topic
    client.subscribe(args.topic)

    # Start the MQTT client's loop
    client.loop_forever()


if __name__ == "__main__":
    main()
