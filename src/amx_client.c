/****************************************************************************
**
** SPDX-License-Identifier: BSD-2-Clause-Patent
**
** SPDX-FileCopyrightText: Copyright (c) 2024 SoftAtHome
**
** Redistribution and use in source and binary forms, with or
** without modification, are permitted provided that the following
** conditions are met:
**
** 1. Redistributions of source code must retain the above copyright
** notice, this list of conditions and the following disclaimer.
**
** 2. Redistributions in binary form must reproduce the above
** copyright notice, this list of conditions and the following
** disclaimer in the documentation and/or other materials provided
** with the distribution.
**
** Subject to the terms and conditions of this license, each
** copyright holder and contributor hereby grants to those receiving
** rights under this license a perpetual, worldwide, non-exclusive,
** no-charge, royalty-free, irrevocable (except for failure to
** satisfy the conditions of this license) patent license to make,
** have made, use, offer to sell, sell, import, and otherwise
** transfer this software, where such license applies only to those
** patent claims, already acquired or hereafter acquired, licensable
** by such copyright holder or contributor that are necessarily
** infringed by:
**
** (a) their Contribution(s) (the licensed copyrights of copyright
** holders and non-copyrightable additions of contributors, in
** source or binary form) alone; or
**
** (b) combination of their Contribution(s) with the work of
** authorship to which such Contribution(s) was added by such
** copyright holder or contributor, if, at the time the Contribution
** is added, such addition causes such combination to be necessarily
** infringed. The patent license shall not apply to any other
** combinations which include the Contribution.
**
** Except as expressly stated above, no rights or licenses from any
** copyright holder or contributor is granted under this license,
** whether expressly, by implication, estoppel or otherwise.
**
** DISCLAIMER
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
** CONTRIBUTORS AS IS AND ANY EXPRESS OR IMPLIED WARRANTIES,
** INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
** MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR
** CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
** USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
** AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
** LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
** ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
** POSSIBILITY OF SUCH DAMAGE.
**
****************************************************************************/

#include <amx_client.h>

#define ME "amx_client"

#define UBUS_SOCKET "/var/run/ubus/ubus.sock"
#define AMXB_BACKEND_PATH  "/usr/bin/mods/amxb/"
#define AMXB_UBUS_BACKEND AMXB_BACKEND_PATH "mod-amxb-ubus.so"
#define AMXB_UBUS_URI "ubus:/var/run/ubus/ubus.sock"

#define USP_SOCKET "/var/run/usp/broker_agent_path"
#define AMXB_USP_BACKEND AMXB_BACKEND_PATH "mod-amxb-usp.so"
#define AMXB_USP_URI "usp:/var/run/usp/broker_agent_path"

amxb_bus_ctx_t *bus_ctx;

amxb_bus_ctx_t *get_bus_ctx(void) {
    return bus_ctx;
}

//static int add_backend(const char *name, UNUSED void *priv) {
//    const char *extension = strstr(name, ".so");
//    if ((extension == NULL) || (extension[3] != 0)) {
//        goto exit;
//    }
//
//    SAH_TRACEZ_INFO(ME, "Loading backend: %s", name);
//    amxb_be_load(name);
//
//exit:
//    return 0;
//}

static void detect_sockets(uint32_t access) {
    struct stat sb;

SAH_TRACEZ_ERROR(ME, "Detect sockets");
    if (stat(USP_SOCKET, &sb) == 0) {
        int rv = amxb_connect(&bus_ctx, AMXB_USP_URI);
        if (rv != 0) {
            SAH_TRACEZ_INFO(ME, "Error connecting to usp socket");
        }
        else {
            SAH_TRACEZ_INFO(ME, "Connected to usp socket");
        }
        amxb_set_access(bus_ctx, access);
    }
SAH_TRACEZ_ERROR(ME, "Exit");
}

void init_amx(void) {
    char *eid = getenv("USP_ENDPOINT_ID");
    SAH_TRACEZ_INFO(ME, "USP Endpoint ID: %s", eid);

    // Load USP backend
    if (amxb_be_load(AMXB_USP_BACKEND) == 0) {
        SAH_TRACEZ_INFO(ME, "Loaded backend USP");
    }
    else {
        SAH_TRACEZ_INFO(ME, "Failed to load USP backend");
    }

    // Make sure config is set
    amxc_var_t* usp_section = NULL;
    amxc_var_t* config = NULL;
    amxc_var_new(&config);
    amxc_var_set_type(config, AMXC_VAR_ID_HTABLE);
    usp_section = amxc_var_add_key(amxc_htable_t, config, "usp", NULL);
    amxc_var_add_key(cstring_t, usp_section, "EndpointID", eid);
    amxb_set_config(config);

    // connect
    detect_sockets(AMXB_PUBLIC);
    if (bus_ctx == NULL) {
        SAH_TRACEZ_ERROR(ME, "Not connected to bus: bus_ctx is NULL");
        return;
    }
    else {
        SAH_TRACEZ_INFO(ME, "Connected to bus");
    }

}

void clean_amx(void) {
    amxb_free(&bus_ctx);
    amxb_be_remove_all();
}
