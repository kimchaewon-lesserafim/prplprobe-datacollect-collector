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

// collectors
#include <collectors.h>
#include <boot.h>
#include <cpu.h>
#include <memory.h>
#include <wifi.h>

#define ME "collector"

int main(void) {
    // Init sah traces
    sahTraceOpen("dc-boot", TRACE_TYPE_SYSLOG);
    sahTraceAddZone(500, ME);
    sahTraceAddZone(500, "dc_lib");
    sahTraceAddZone(500, "amx_client");
    sahTraceAddZone(500, "deviceinfo");
    sahTraceAddZone(500, "cpu");
    sahTraceAddZone(500, "memory");
    sahTraceAddZone(500, "wifi");
    sahTraceSetLevel(500);

    // Init DataCollect Lib
    initDataCollectLib();

    //get deviceinfo
    init_deviceinfo();

    cpu_init();
    memory_init();

    while (1) {
        boot_UpTime();
        sleep(1);

        cpu_Top10();
        sleep(1);

        cpu_Global();
        sleep(1);

        memory_Top10();
        sleep(1);

        memory_Leak();
        sleep(1);

        memory_Global();
        sleep(1);


        wifi_InterfaceStats("Radio");
        sleep(1);

        wifi_InterfaceStats("SSID");
        sleep(1);

        wifi_Radio();
        sleep(1);

        wifi_RadioAirStats();
        sleep(1);

        wifi_Scan();
        sleep(1);

        wifi_ScanCount();
        sleep(1);

        wifi_StationStats();
        sleep(60);
    }

    // Module cleanup
    cpu_cleanup();
    memory_cleanup();

    clean_deviceinfo();

    // Lib cleanup
    cleanupDataCollectLib();

    // Trace cleanup
    sahTraceRemoveAllZones();
    sahTraceClose();
    return 0;
}
