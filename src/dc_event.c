/****************************************************************************
**
** SPDX-License-Identifier: BSD-2-Clause-Patent
**
** SPDX-FileCopyrightText: Copyright (c) 2025 SoftAtHome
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

#include <debug/sahtrace.h>
#include <string.h>
#include <datacollect/datacollect.h>
#include <components.h>

#include "event_legacy.h"
#include "dc_event.h"
#include "utils.h"

#define ME "event"

static amxc_llist_t event_list;

void init_event_list(void) {
    amxc_llist_init(&event_list);
}

/** @implements amxc_llist_it_delete_t */
static void delete_event(amxc_llist_it_t* it) {
    if(!it) {
        SAH_TRACEZ_ERROR(ME, "List element is NULL");
        return;
    }
    event_t* item = amxc_llist_it_get_data(it, event_t, it);
    if(!item) {
        SAH_TRACEZ_ERROR(ME, "List item is NULL");
        return;
    }
    if(item->timer) {
        amxp_timer_delete(&item->timer);
    }
    free(item);
}

void del_event_list(void) {
    amxc_llist_clean(&event_list, delete_event);
}

static void delete_event_from_batch(amxc_llist_it_t* it) {
    if(!it) {
        SAH_TRACEZ_ERROR(ME, "List element is NULL");
        return;
    }
    b_event_t* item = amxc_llist_it_get_data(it, b_event_t, it);
    if(!item) {
        SAH_TRACEZ_ERROR(ME, "List item is NULL");
        return;
    }
    CLEAN_VAR_ID_HTABLE(item->kpi_var);
    free(item);
}

void init_batch_event_list(amxc_llist_t* batch_event_list) {
    amxc_llist_init(batch_event_list);
}

void del_batch_event_list(amxc_llist_t* batch_event_list) {
    amxc_llist_clean(batch_event_list, delete_event_from_batch);
}

void init_periodic_event(uint32_t interval, amxp_timer_cb_t cb, void* priv) {
    SAH_TRACEZ_INFO(ME, "Initiating periodic event");
    event_t* ev = calloc(1, sizeof(event_t));
    amxc_llist_it_init(&ev->it);
    amxp_timer_new(&ev->timer, cb, priv);
    amxp_timer_set_interval(ev->timer, interval * 1000);
    amxp_timer_start(ev->timer, 0);
    amxc_llist_append(&event_list, &ev->it);
}

void send_event(const char* coll_name, const char* event_name, amxc_var_t* event_kpi, char* proto_msg) {
    set_timestamp();
#ifdef CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_LEGACY_DATA_FORMAT
    (void) proto_msg;
    char* msg = format_legacy_event(coll_name, event_name, event_kpi);
    dc_writeMessageData(msg, strlen(msg) + 1, coll_name);
    char* mqtt_msg = mqtt_format_legacy_event(event_name, event_kpi);
    SAH_TRACEZ_INFO(ME, "Size = %d: %s", strlen(mqtt_msg), mqtt_msg);

    dc_sendMessageData(mqtt_msg, strlen(mqtt_msg) + 1, coll_name);
    if(mqtt_msg) {  // free mqtt event buffer
        free(mqtt_msg);
    }
#else
    (void) event_name;
    (void) event_kpi;
    char* msg = proto_msg;
    dc_logEvent(msg, strlen(msg) + 1, coll_name);
#endif
    if(msg) {  // free base64 msg or legacy event
        free(msg);
    }
}

// used for an event that generated multiple events, e.g.: Memory Top10
void send_batch_event(const char* coll_name, const char* event_name, amxc_llist_t* event_lst, char* proto_msg) {
#ifdef CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_LEGACY_DATA_FORMAT
    (void) proto_msg;

    b_event_t* ev = NULL;
    amxc_llist_iterate(llit, event_lst) {
        ev = amxc_llist_it_get_data(llit, b_event_t, it);
        send_event(coll_name, event_name, &ev->kpi_var, NULL);
    }
#else
    (void) event_name;
    (void) event_lst;
    send_event(coll_name, NULL, NULL, proto_msg);
#endif
}
