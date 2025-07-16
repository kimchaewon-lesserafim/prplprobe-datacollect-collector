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

#include <amxrt/amxrt.h>
#include <collectors.h>
#include <boot.h>
#include <cpu.h>
#include <memory.h>
#include <wifi.h>
#include <networkmap.h>
#include <dc_event.h>
#include <deviceinfo.h>

#define ME "collector"

// Example from libamxrt: data model client application, that is, an application that doesn't provide a data model
static int init_amxrt_client(int argc, char* argv[]) {
    int retval = 0;
    int index = 0;
    amxc_var_t* syssigs = NULL;
    amxc_var_t* config = NULL;
    amxo_parser_t* parser = NULL;

    amxrt_new();

    config = amxrt_get_config();
    parser = amxrt_get_parser();

    // read env vars (AMXB_BACKENDS, AMXRT_PREFIX_PATH, AMXRT_PLUGIN_DIR, AMXRT_CFG_DIR)
    // set default directories configuration options (include-dirs, import-dirs, mib-dirs)
    // set name configuration option (name)
    // parse command line options (index is set to command line options where parsing has stopped)
    // the index will be set to the first non option command line argument
    retval = amxrt_config_init(argc, argv, &index, NULL);
    when_failed(retval, leave);

    // search for backends and known unix domain sockets, if auto-detect is set
    amxrt_config_scan_backend_dirs();

    // add the auto save - needs configuration in config section
    amxo_parser_add_entry_point(parser, amxrt_dm_save_load_main);

    // load all backends
    // connect to all sockets (if any)
    // create listen sockets (if any)
    // apply process settings (daemonize, set nice level, create pid file, open syslog)
    retval = amxrt_connect();
    when_failed(retval, leave);

    // enable linux signals
    syssigs = GET_ARG(config, "system-signals");
    if(syssigs != NULL) {
        amxrt_enable_syssigs(syssigs);
    }

    // create event loop
    retval = amxrt_el_create();
    when_failed(retval, leave);

leave:
    return retval;
}


int main(int argc, char* argv[]) {
    int retval = 0;
    // Init sah traces
    sahTraceOpen("dc-col", TRACE_TYPE_SYSLOG);
    sahTraceAddZone(500, ME);
    sahTraceAddZone(500, "dc_lib");
    sahTraceAddZone(500, "amx_client");
    sahTraceAddZone(500, "deviceinfo");
    sahTraceAddZone(500, "boot");
    sahTraceAddZone(500, "cpu");
    sahTraceAddZone(500, "memory");
    sahTraceAddZone(500, "wifi");
    sahTraceAddZone(500, "event");
    sahTraceAddZone(500, "event_format");
    sahTraceAddZone(500, "legacy");
    sahTraceAddZone(500, "networkmap");
    sahTraceSetLevel(500);

    retval = init_amxrt_client(argc, argv);
    when_failed(retval, leave);

    // Init DataCollect Lib
    initDataCollectLib();

    // init event list
    init_event_list();

    // get deviceinfo
    init_deviceinfo();
    cpu_init();
    memory_init();

    // send device info at boot
    device_Info();

    // init events
    init_periodic_event(300, boot_UpTime_event_cb, NULL);
    init_periodic_event(300, cpu_Top10_event_cb, NULL);
    init_periodic_event(300, cpu_Global_event_cb, NULL);
    init_periodic_event(300, memory_Top10_event_cb, NULL);
    init_periodic_event(300, memory_Leak_event_cb, NULL);
    init_periodic_event(300, memory_Global_event_cb, NULL);
    // TODO: Fix issue networkmap cb fails to send events if called after WiFi cb
    init_periodic_event(300, networkmap_Topology_event_cb, NULL);
    init_periodic_event(300, wifi_InterfaceStats, (void*) "Radio");
    init_periodic_event(300, wifi_InterfaceStats, (void*) "SSID");
    init_periodic_event(300, wifi_Radio, NULL);
    init_periodic_event(300, wifi_RadioAirStats, NULL);
    init_periodic_event(300, wifi_Scan, NULL);
    init_periodic_event(300, wifi_StationStats, NULL);

    // start the event loop
    amxrt_el_start(); // will block until amxrt_el_stop is called

leave:
    // Module cleanup
    cpu_cleanup();
    memory_cleanup();
    clean_deviceinfo();

    // del event list
    del_event_list();

    // Lib cleanup
    cleanupDataCollectLib();

    // stop amx runtime and cleanup
    amxrt_stop();
    amxrt_delete();

    // Trace cleanup
    sahTraceRemoveAllZones();
    sahTraceClose();
    return retval;
}
