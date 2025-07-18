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

#include <stdio.h>
#include <ctype.h>
#include <sys/time.h>
#include <string.h>
#include <debug/sahtrace.h>

// for amxc_var_get_const_jstring_t()
#include <amxc/amxc_variant_type.h>
#include <yajl/yajl_gen.h>
#include <amxj/amxj_variant.h>

#include "dc_event.h"
#include "event_legacy.h"
#include "utils.h"
#include "deviceinfo.h"

#define ME "legacy"


static char* to_uppercase(const char* str) {
    char* str_cp = strdup(str);
    char* ptr = str_cp;
    while(*ptr) {
        *ptr = toupper((unsigned char) *ptr);
        ptr++;
    }
    return str_cp;
}

char* format_legacy_event(const char* coll_name, const char* event_name, amxc_var_t* event_kpi) {
    amxc_string_t new_event;
    amxc_string_init(&new_event, 0);

    // append timestamp
    amxc_string_setf(&new_event, "%s", get_timestamp());
    char* buf = to_uppercase(coll_name);
    amxc_string_appendf(&new_event, ", %s", buf);
    amxc_string_appendf(&new_event, ", Type = %s", event_name);

    amxc_htable_t* htable = amxc_var_get_amxc_htable_t(event_kpi);
    size_t htable_size = amxc_htable_size(htable);
    SAH_TRACEZ_INFO(ME, "htable size = %zu", htable_size);
    amxc_htable_for_each(it, htable) {
        const char* key = amxc_htable_it_get_key(it);
        amxc_string_appendf(&new_event, ", %s =", key);

        amxc_var_t* var_data_ptr = amxc_htable_it_get_data(it, amxc_var_t, hit);
        amxc_var_t var_data;
        amxc_var_init(&var_data);
        amxc_var_set_type(&var_data, AMXC_VAR_ID_CSTRING);
        amxc_var_convert(&var_data, var_data_ptr, AMXC_VAR_ID_CSTRING);
        char* data_buf = amxc_var_get_cstring_t(&var_data);
        SAH_TRACEZ_INFO(ME, "key: %s, value: %s", key, data_buf);
        amxc_string_appendf(&new_event, " %s", data_buf);
        free(data_buf);
        amxc_var_clean(&var_data);
    }

    free(buf);
    amxc_htable_delete(&htable, variant_htable_it_free);
    char* ev_buf = amxc_string_take_buffer(&new_event);
    SAH_TRACEZ_INFO(ME, "Event: %s", ev_buf);
    amxc_string_clean(&new_event);
    return ev_buf; // free message buffer
}

char* mqtt_format_legacy_event(const char* event_name, amxc_var_t* event_kpi) {
    // add Type to KPIs var
    amxc_var_add_key(cstring_t, event_kpi, "timestamp", get_timestamp());
    amxc_var_add_key(cstring_t, event_kpi, "Type", event_name);

    INIT_VAR_ID_HTABLE(mqtt_event);
    INIT_VAR_ID_HTABLE(header);
    INIT_VAR_ID_HTABLE(source);
    INIT_VAR_ID_HTABLE(devinfo);

    amxc_var_add_key(uint16_t, &header, "version", 1);
    amxc_var_add_key(uint16_t, &header, "priority", 1);
    amxc_var_add_key(cstring_t, &header, "tags", "");                     //TODO
    amxc_var_add_key(bool, &header, "configuration_wifi_enable", false);  //TODO
    amxc_var_add_key(int64_t, &header, "configuration_wifi_id", -1);      //TODO
    amxc_var_add_key(uint64_t, &header, "configuration_wifi_version", 1); //TODO

    amxc_var_add_key(cstring_t, &devinfo, "cpe_type", get_deviceinfo()->cpe_type);
    amxc_var_add_key(cstring_t, &devinfo, "serial_number", get_deviceinfo()->serial_number);
    amxc_var_add_key(cstring_t, &devinfo, "mac_address", get_deviceinfo()->mac_address);
    amxc_var_add_key(cstring_t, &devinfo, "firmware", get_deviceinfo()->firmware);
    amxc_var_add_key(cstring_t, &devinfo, "ip", get_deviceinfo()->ip_address);
    amxc_var_add_key(cstring_t, &devinfo, "device_type", get_deviceinfo()->device_type);
    amxc_var_add_key(cstring_t, &devinfo, "timezone", ""); //TODO

    amxc_htable_t* devinfo_ht = amxc_var_get_amxc_htable_t(&devinfo);
    amxc_var_add_key(amxc_htable_t, &source, "deviceinfo", devinfo_ht);
    amxc_htable_t* header_ht = amxc_var_get_amxc_htable_t(&header);
    amxc_var_add_key(amxc_htable_t, &mqtt_event, "header", header_ht);
    amxc_htable_t* source_ht = amxc_var_get_amxc_htable_t(&source);
    amxc_var_add_key(amxc_htable_t, &mqtt_event, "source", source_ht);
    amxc_htable_t* event_kpi_ht = amxc_var_get_amxc_htable_t(event_kpi);
    amxc_var_add_key(amxc_htable_t, &mqtt_event, "data", event_kpi_ht);

    amxc_var_t var;
    amxc_var_init(&var);

    amxc_var_convert(&var, &mqtt_event, AMXC_VAR_ID_JSON);
    char* mqtt_json = strdup(amxc_var_constcast(jstring_t, &var));
    SAH_TRACEZ_INFO(ME, "MQTT Event: %s", mqtt_json);

    amxc_htable_delete(&devinfo_ht, variant_htable_it_free);
    amxc_htable_delete(&header_ht, variant_htable_it_free);
    amxc_htable_delete(&source_ht, variant_htable_it_free);
    amxc_htable_delete(&event_kpi_ht, variant_htable_it_free);
    CLEAN_VAR_ID_HTABLE(devinfo);
    CLEAN_VAR_ID_HTABLE(source);
    CLEAN_VAR_ID_HTABLE(header);
    CLEAN_VAR_ID_HTABLE(mqtt_event);
    amxc_var_clean(&var);

    return mqtt_json; // free message buffer
}
