# Prerequisites

## Package

```
apt update
apt install -y python3-pip curl unzip
```

## Python

```
pip3 install -r requirements.txt
```

## Protoc

```
PB_REL="https://github.com/protocolbuffers/protobuf/releases"
PROTOC_VERSION=3.20.1
curl -LO $PB_REL/download/v$PROTOC_VERSION/protoc-$PROTOC_VERSION-linux-x86_64.zip
unzip protoc-$PROTOC_VERSION-linux-x86_64.zip -d $HOME/.local
export PATH="$PATH:$HOME/.local/bin"
rm protoc-$PROTOC_VERSION-linux-x86_64.zip
```

## Generate python packages

```
cd proto/config/tools/simple_decoder
mkdir protobuf_modules
protoc -I=../../proto_files/ --python_out=./protobuf_modules ../../proto_files/*.proto
```

# How to use it

## Usage



```
usage: dc_protobuf_decoder.py [-h] [--broker_host BROKER_HOST] [-p PORT] [-t TOPIC] [--client_cert CLIENT_CERT] [--private_key PRIVATE_KEY] [--ca_cert CA_CERT] [-u USERNAME] [-P PASSWORD]
                           [--print_mode {batch,event,data,all}]

MQTT Client

options:
  -h, --help            show this help message and exit
  --broker_host BROKER_HOST
                        MQTT broker host (default: 192.168.1.100)
  -p PORT, --port PORT  Port number for MQTT broker (default: 1883)
  -t TOPIC, --topic TOPIC
                        MQTT topic (default: sah/to/service/eyeson/prpl_lan/#)
  --client_cert CLIENT_CERT
                        Path to client certificate
  --private_key PRIVATE_KEY
                        Path to private key
  --ca_cert CA_CERT     Path to CA certificate
  -u USERNAME, --username USERNAME
                        MQTT username
  -P PASSWORD, --password PASSWORD
                        MQTT password
  --print_mode {batch,event,data,all}
                        Print mode for received messages (possible values: batch, event, data, all) (default: data)
```


## Run

```
python3 dc_protobuf_decoder.py
```

## Event parsing

By default we display only the data part:

<details>
<summary>Display</summary>

```html
~/datacollect-collector/proto/config/tools/simple_decoder$ python3 dc_protobuf_decoder.py
dc_protobuf_decode is configured with the following parameters:

- broker_host: 192.168.1.100
- port: 1883
- topic: sah/to/service/eyeson/prpl_lan/#
- client_cert: None
- private_key: None
- ca_cert: None
- username: None
- password: None
- print_mode: data

Connected to MQTT broker successfully

Received event data:
Boot.UpTime:
{
    "@type": "type.googleapis.com/kpi.boot.v1.BootUpTime",
    "timeup": "17581"
}

Received event data:
Wifi.RadioAirStats:
{
    "@type": "type.googleapis.com/kpi.wifi.v1.WifiRadioAirStats",
    "interface": "wifi0",
    "channel": 1,
    "txop": 0,
    "load": 0,
    "txtime": 0,
    "rxtime": 0,
    "inttime": 0,
    "freetime": 0,
    "totaltime": 0,
    "noise": 0,
    "shortpreambleerror": [],
    "longpreambleerror": [],
    "glitch": [],
    "badplcp": []
}

Received event data:
Wifi.RadioAirStats:
{
    "@type": "type.googleapis.com/kpi.wifi.v1.WifiRadioAirStats",
    "interface": "wifi1",
    "channel": 36,
    "txop": 0,
    "load": 0,
    "txtime": 0,
    "rxtime": 0,
    "inttime": 0,
    "freetime": 0,
    "totaltime": 0,
    "noise": 0,
    "shortpreambleerror": [],
    "longpreambleerror": [],
    "glitch": [],
    "badplcp": []
}

Received event data:
Wifi.RadioAirStats:
{
    "@type": "type.googleapis.com/kpi.wifi.v1.WifiRadioAirStats",
    "interface": "wifi2",
    "channel": 5,
    "txop": 0,
    "load": 0,
    "txtime": 0,
    "rxtime": 0,
    "inttime": 0,
    "freetime": 0,
    "totaltime": 0,
    "noise": 0,
    "shortpreambleerror": [],
    "longpreambleerror": [],
    "glitch": [],
    "badplcp": []
}

Received event data:
Meminfo.Global:
{
    "@type": "type.googleapis.com/kpi.meminfo.v1.MeminfoGlobal",
    "memtotal": "1013656",
    "memfree": "373468",
    "memavailable": "535736",
    "buffers": "18432",
    "cached": "188208"
}

Received event data:
Cpu.Global:
{
    "@type": "type.googleapis.com/kpi.cpu.v1.CpuGlobal",
    "cpuIdle": 99,
    "cpuUser": 0,
    "cpuNice": 0,
    "cpuSystem": 0,
    "cpuIowait": 0,
    "cpuIrq": 0,
    "cpuSoftirq": 0,
    "cpuStealTime": 0,
    "cpuGuestSystem": 0
}

Received event data:
Meminfopp.Leak:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppLeak",
    "name": "tr181-device",
    "pid": "4017",
    "used": "3508",
    "diff": "260"
}

Received event data:
Meminfopp.Leak:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppLeak",
    "name": "amxrt",
    "pid": "4162",
    "used": "12064",
    "diff": "80"
}

Received event data:
Meminfopp.Leak:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppLeak",
    "name": "wifi",
    "pid": "17714",
    "used": "17880",
    "diff": "264"
}

Received event data:
Cpupp.Top10:
{
    "@type": "type.googleapis.com/kpi.cpupp.v1.CpuppTop10",
    "rank": 1,
    "name": "tr181-led",
    "pid": 3023,
    "systemtimeticks": 99,
    "usertimeticks": 13,
    "percentagecpu": 0
}

Received event data:
Cpupp.Top10:
{
    "@type": "type.googleapis.com/kpi.cpupp.v1.CpuppTop10",
    "rank": 2,
    "name": "cthulhu",
    "pid": 4727,
    "systemtimeticks": 43,
    "usertimeticks": 19,
    "percentagecpu": 0
}

Received event data:
Cpupp.Top10:
{
    "@type": "type.googleapis.com/kpi.cpupp.v1.CpuppTop10",
    "rank": 3,
    "name": "amxrt",
    "pid": 4162,
    "systemtimeticks": 18,
    "usertimeticks": 37,
    "percentagecpu": 0
}

Received event data:
Cpupp.Top10:
{
    "@type": "type.googleapis.com/kpi.cpupp.v1.CpuppTop10",
    "rank": 4,
    "name": "fc_timer",
    "pid": 1643,
    "systemtimeticks": 33,
    "usertimeticks": 0,
    "percentagecpu": 0
}

Received event data:
Cpupp.Top10:
{
    "@type": "type.googleapis.com/kpi.cpupp.v1.CpuppTop10",
    "rank": 5,
    "name": "syslog-ng",
    "pid": 2838,
    "systemtimeticks": 15,
    "usertimeticks": 17,
    "percentagecpu": 0
}

Received event data:
Cpupp.Top10:
{
    "@type": "type.googleapis.com/kpi.cpupp.v1.CpuppTop10",
    "rank": 6,
    "name": "netmodel",
    "pid": 3083,
    "systemtimeticks": 1,
    "usertimeticks": 23,
    "percentagecpu": 0
}

Received event data:
Cpupp.Top10:
{
    "@type": "type.googleapis.com/kpi.cpupp.v1.CpuppTop10",
    "rank": 7,
    "name": "tr181-ppp",
    "pid": 3878,
    "systemtimeticks": 10,
    "usertimeticks": 8,
    "percentagecpu": 0
}

Received event data:
Cpupp.Top10:
{
    "@type": "type.googleapis.com/kpi.cpupp.v1.CpuppTop10",
    "rank": 8,
    "name": "ip-manager",
    "pid": 3577,
    "usertimeticks": 17,
    "systemtimeticks": 0,
    "percentagecpu": 0
}

Received event data:
Cpupp.Top10:
{
    "@type": "type.googleapis.com/kpi.cpupp.v1.CpuppTop10",
    "rank": 9,
    "name": "skb_free_task",
    "pid": 377,
    "systemtimeticks": 15,
    "usertimeticks": 0,
    "percentagecpu": 0
}

Received event data:
Cpupp.Top10:
{
    "@type": "type.googleapis.com/kpi.cpupp.v1.CpuppTop10",
    "rank": 10,
    "name": "sysbus",
    "pid": 1402,
    "systemtimeticks": 5,
    "usertimeticks": 9,
    "percentagecpu": 0
}

Received event data:
Meminfopp.Top10:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppTop10",
    "rank": "1",
    "name": "agent",
    "pid": "17651",
    "usedmemory": "18948",
    "memory": "697884"
}

Received event data:
Meminfopp.Top10:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppTop10",
    "rank": "2",
    "name": "wifi",
    "pid": "17714",
    "usedmemory": "17880",
    "memory": "323120"
}

Received event data:
Meminfopp.Top10:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppTop10",
    "rank": "3",
    "name": "embeddedfilteri",
    "pid": "4369",
    "usedmemory": "16532",
    "memory": "20512"
}

Received event data:
Meminfopp.Top10:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppTop10",
    "rank": "4",
    "name": "grpc",
    "pid": "17654",
    "usedmemory": "14324",
    "memory": "319984"
}

Received event data:
Meminfopp.Top10:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppTop10",
    "rank": "5",
    "name": "boot",
    "pid": "17701",
    "usedmemory": "13212",
    "memory": "392424"
}

Received event data:
Meminfopp.Top10:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppTop10",
    "rank": "6",
    "name": "devic",
    "pid": "17682",
    "usedmemory": "13164",
    "memory": "319776"
}

Received event data:
Meminfopp.Top10:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppTop10",
    "rank": "7",
    "name": "cpu",
    "pid": "17704",
    "usedmemory": "12996",
    "memory": "466288"
}

Received event data:
Meminfopp.Top10:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppTop10",
    "rank": "8",
    "name": "memor",
    "pid": "17707",
    "usedmemory": "12932",
    "memory": "540080"
}

Received event data:
Meminfopp.Top10:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppTop10",
    "rank": "9",
    "name": "voipapp",
    "pid": "4224",
    "usedmemory": "12876",
    "memory": "25824"
}

Received event data:
Meminfopp.Top10:
{
    "@type": "type.googleapis.com/kpi.meminfopp.v1.MeminfoppTop10",
    "rank": "10",
    "name": "amxrt",
    "pid": "4162",
    "usedmemory": "12064",
    "memory": "16828"
}
```

</details>

## Known issues

### Protobuf builder

If you encounter the following error:

```
ImportError: cannot import name 'builder' from 'google.protobuf.internal' (/usr/lib/python3/dist-packages/google/protobuf/internal/__init__.py)
```

Upgrade protobuf package

```
pip3 install --upgrade protobuf
```
