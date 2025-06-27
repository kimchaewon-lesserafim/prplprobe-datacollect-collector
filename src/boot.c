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

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <sys/time.h>
#include <ctype.h>
#include <debug/sahtrace.h>
#include <components.h>

#include <boot_uptime.pb-c.h>
#include "cloudevent.h"
#include "dc_event.h"
#include "boot.h"

#define ME "boot"
#define TYPE_URL_BOOT_UPTIME "type.googleapis.com/kpi.boot.v1.BootUpTime"


static void get_boot_Uptime(amxc_var_t* kpi_var) {
    struct sysinfo s_info;
    int error = sysinfo(&s_info);
    if(error != 0) {
        SAH_TRACEZ_ERROR(ME, "code error sysinfo: %d", error);
    }

    SAH_TRACEZ_INFO(ME, "Up time read: %ld", s_info.uptime);
    amxc_var_add_key(uint64_t, kpi_var, "TimeUp", s_info.uptime);
}

#ifndef CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_LEGACY_DATA_FORMAT
static char* set_boot_Uptime_protobuf_msg(amxc_var_t* kpi_var) {
    // Init the event
    Prplprobe__Internal__V1__Event e_boot_uptime = PRPLPROBE__INTERNAL__V1__EVENT__INIT;
    init_event(&e_boot_uptime, "Boot", "UpTime");

    // KPI to recover
    Kpi__Boot__V1__BootUpTime kpi = KPI__BOOT__V1__BOOT_UP_TIME__INIT; // Boot UpTime message

    // add KPI to protobuf data type
    kpi.timeup = GET_UINT64(kpi_var, "TimeUp");

    // Macro to set data to any type of event (in this case for boot uptime)
    set_event_data(kpi__boot__v1__boot_up_time, e_boot_uptime, kpi, TYPE_URL_BOOT_UPTIME);

    // init ce_batch (of size 1 for Boot Uptime)
    Io__Cloudevents__V1__CloudEventBatch ce_batch = IO__CLOUDEVENTS__V1__CLOUD_EVENT_BATCH__INIT;
    init_ce_batch(&ce_batch, 1);

    // Add event to ce_batch
    add_event_to_batch(&ce_batch, e_boot_uptime);

    // generate base64 encoded serialized protobuf message (Free return pointer)
    char* b64_msg = gen_message(&ce_batch);

    // free all resources
    del_event(&e_boot_uptime);
    del_ce_batch(&ce_batch);

    return b64_msg; // free buffer
}
#endif

void boot_UpTime_event_cb(amxp_timer_t* timer UNUSED, void* priv UNUSED) {
    SAH_TRACEZ_INFO(ME, "Boot UpTime cb");
    // Initialize var to contain the KPIs
    INIT_VAR_ID_HTABLE(kpi_var);

    // retrieve KPIs
    get_boot_Uptime(&kpi_var);

    // Format and send Event
    char* b64_msg = NULL;
#ifndef CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_LEGACY_DATA_FORMAT
    b64_msg = set_boot_Uptime_protobuf_msg(&kpi_var);
#endif
    send_event("BOOT", "UpTime", &kpi_var, b64_msg);

    CLEAN_VAR_ID_HTABLE(kpi_var);
}
