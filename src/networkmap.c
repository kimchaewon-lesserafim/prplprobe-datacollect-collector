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

#include <networkmap.h>
#include "dc_event.h"
#define ME "networkmap"

/* define */
#define STAT_SIZE 500

const char* parameters[] = {
    "Key",
    "Name",
    "Tags",
    "SSID",
    "BSSID",
    "OperatingFrequencyBand",
    "OperatingStandards",
    "Channel",
    "DeviceType",
    "IPAddress",
    "IPAddressSource",
    "SignalStrength",
    "SignalNoiseRatio",
    "MaxBitRateSupported",
    "CurrentBitRate",
    "Manufacturer",
    "DeviceCategory",
    "AveragePhyRx",
    "AveragePhyTx",
    "Version",
    "PhysAddress",
    "Active",
    "Alternative",
    "LastChanged",
    "SSWMode",
    "SSWStatus",
    NULL
};

#ifndef CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_LEGACY_DATA_FORMAT
static void update_tags(Kpi__Networkmap__V1__NetworkmapNode* kpi, const char* str) {

    size_t size = 0;
    amxc_llist_t words;
    amxc_string_t param_str;
    amxc_string_init(&param_str, 0);

    amxc_string_setf(&param_str, "%s", str);

    if(0 != amxc_llist_init(&words)) {
        SAH_TRACEZ_ERROR(ME, "amxc_llist_init failure");
    }

    if(AMXC_STRING_SPLIT_OK != amxc_string_split_to_llist(&param_str, &words, ',')) {
        SAH_TRACEZ_ERROR(ME, "amxc_string_split_to_llist failure");
    }

    size = amxc_llist_size(&words);
    kpi->n_tags = size;
    if(kpi->n_tags > 0) {
        kpi->tags = malloc(sizeof(char*) * kpi->n_tags);

        int j = 0;
        amxc_llist_for_each(itw, (&words)) {
            amxc_string_t* tags_name = amxc_string_from_llist_it(itw);
            kpi->tags[j] = strdup(amxc_string_get(tags_name, 0));
            j++;
        }
    } else {
        kpi->tags = NULL;
    }

    amxc_string_clean(&param_str);
    amxc_llist_clean(&words, amxc_string_list_it_free);
}

static void update_children(Kpi__Networkmap__V1__NetworkmapNode* kpi, const char* str) {

    size_t size = 0;
    amxc_llist_t words;
    amxc_string_t param_str;
    amxc_string_init(&param_str, 0);

    amxc_string_setf(&param_str, "%s", str);

    if(0 != amxc_llist_init(&words)) {
        SAH_TRACEZ_ERROR(ME, "amxc_llist_init failure");
    }

    if(AMXC_STRING_SPLIT_OK != amxc_string_split_to_llist(&param_str, &words, ',')) {
        SAH_TRACEZ_ERROR(ME, "amxc_string_split_to_llist failure");
    }

    size = amxc_llist_size(&words);

    kpi->n_children = size;
    if(kpi->n_children > 0) {
        kpi->children = malloc(sizeof(char*) * kpi->n_children);

        int j = 0;
        amxc_llist_for_each(itw, (&words)) {
            amxc_string_t* children_name = amxc_string_from_llist_it(itw);
            kpi->children[j] = strdup(amxc_string_get(children_name, 0));
            j++;
        }
    } else {
        kpi->children = NULL;
    }

    amxc_string_clean(&param_str);
    amxc_llist_clean(&words, amxc_string_list_it_free);
}

static void update_alternative(Kpi__Networkmap__V1__NetworkmapNode* kpi, const char* str) {

    size_t size = 0;
    amxc_llist_t words;
    amxc_string_t param_str;
    amxc_string_init(&param_str, 0);

    amxc_string_setf(&param_str, "%s", str);

    if(0 != amxc_llist_init(&words)) {
        SAH_TRACEZ_ERROR(ME, "amxc_llist_init failure");
    }

    if(AMXC_STRING_SPLIT_OK != amxc_string_split_to_llist(&param_str, &words, ',')) {
        SAH_TRACEZ_ERROR(ME, "amxc_string_split_to_llist failure");
    }

    size = amxc_llist_size(&words);
    kpi->n_alternative = size;
    if(kpi->n_alternative > 0) {
        kpi->alternative = malloc(sizeof(char*) * kpi->n_alternative);

        int j = 0;
        amxc_llist_for_each(itw, (&words)) {
            amxc_string_t* alternative_name = amxc_string_from_llist_it(itw);
            kpi->alternative[j] = strdup(amxc_string_get(alternative_name, 0));
            j++;
        }
    } else {
        kpi->alternative = NULL;
    }

    amxc_string_clean(&param_str);
    amxc_llist_clean(&words, amxc_string_list_it_free);
}

static void free_kpi_otherinfo(Kpi__Networkmap__V1__NetworkmapNode* kpi) {
    if(kpi->otherinfo != NULL) {
        for(size_t i = 0; i < kpi->n_otherinfo; i++) {
            Kpi__Networkmap__V1__NetworkmapNode__OtherinfoEntry* entry = kpi->otherinfo[i];
            if(entry != NULL) {
                free(entry->key);    // strdup'd string
                free(entry->value);  // strdup'd string
                free(entry);         // the entry itself
            }
        }
        free(kpi->otherinfo);        // the array of pointers
        kpi->otherinfo = NULL;
        kpi->n_otherinfo = 0;
    }
}

static Kpi__Networkmap__V1__NetworkmapNode__OtherinfoEntry* create_entry(const char* key, const char* value) {
    Kpi__Networkmap__V1__NetworkmapNode__OtherinfoEntry* entry = malloc(sizeof(Kpi__Networkmap__V1__NetworkmapNode__OtherinfoEntry));
    kpi__networkmap__v1__networkmap_node__otherinfo_entry__init(entry);
    entry->key = strdup(key);
    entry->value = strdup(value);
    return entry;
}

static void update_kpi_otherinfo(Kpi__Networkmap__V1__NetworkmapNode* kpi, amxc_var_t* data) {

    size_t size = 0;
    for(int i = 0; parameters[i] != NULL; i++) {
        if((strcmp("Key", parameters[i]) != 0) && (strcmp("Name", parameters[i]) != 0) && (strcmp("Active", parameters[i]) != 0)
           && (strcmp("Alternative", parameters[i]) != 0) && (strcmp("Children", parameters[i]) != 0) && (strcmp("Tags", parameters[i]) != 0)) {

            const char* val = GET_CHAR(data, parameters[i]);
            if((val != NULL) && (val[0] != '\0')) {
                size++;
            }
        }
    }
    kpi->n_otherinfo = size;
    if(kpi->n_otherinfo > 0) {
        kpi->otherinfo = malloc(sizeof(Kpi__Networkmap__V1__NetworkmapNode__OtherinfoEntry*) * kpi->n_otherinfo);
    } else {
        kpi->otherinfo = NULL;
    }

    if(kpi->otherinfo != NULL) {
        size = 0;
        for(int i = 0; parameters[i] != NULL; i++) {
            if((strcmp("Key", parameters[i]) != 0) && (strcmp("Name", parameters[i]) != 0) && (strcmp("Active", parameters[i]) != 0)
               && (strcmp("Alternative", parameters[i]) != 0) && (strcmp("Children", parameters[i]) != 0) && (strcmp("Tags", parameters[i]) != 0)) {

                const char* key = parameters[i];
                const char* value = GET_CHAR(data, key);
                if((value != NULL) && (value[0] != '\0')) {
                    kpi->otherinfo[size++] = create_entry(key, value);
                }
            }
        }
    }
}

static void kpi_deallocation(Kpi__Networkmap__V1__NetworkmapNode* kpi) {

    // Free each tag string and the tags array
    size_t i;
    for(i = 0; i < kpi->n_tags; i++) {
        free(kpi->tags[i]);
    }
    free(kpi->tags);
    kpi->n_tags = 0;

    // Free each children string and the children array
    for(i = 0; i < kpi->n_children; i++) {
        free(kpi->children[i]);
    }
    free(kpi->children);
    kpi->n_children = 0;

    // Free each tag alternative and the alternative array
    for(i = 0; i < kpi->n_alternative; i++) {
        free(kpi->alternative[i]);
    }
    free(kpi->alternative);
    kpi->n_alternative = 0;

}

static char* send_Networkmap(amxc_var_t* data) {
    SAH_TRACEZ_INFO(ME, "Sending network map data");
    // ---------------- format data ----------------
    // KPI to recover
    Kpi__Networkmap__V1__NetworkmapNode kpi = KPI__NETWORKMAP__V1__NETWORKMAP_NODE__INIT;
    char* b64_msg = NULL;


    kpi.key = (char*) GET_CHAR(data, "Key");
    kpi.name = (char*) GET_CHAR(data, "Name");
    if((kpi.key == NULL) || (kpi.name == NULL)) {
        goto exit;
    }

    // Fetch and save the tags to repeated string
    const char* str = (char*) GET_CHAR(data, "Tags");
    if(str != NULL) {
        update_tags(&kpi, str);
    }

    // Fetch and save the children names to repeated string
    str = (char*) GET_CHAR(data, "Children");
    if(str != NULL) {
        update_children(&kpi, str);
    }

    // Fetch and save the Alternative to repeated string
    str = (char*) GET_CHAR(data, "Alternative");
    if(str != NULL) {
        update_alternative(&kpi, str);
    }

    // Fetch the otherinfos
    update_kpi_otherinfo(&kpi, data);

    kpi.active = GET_BOOL(data, "Active");

    const char* kpi_name = "Networkmap";
    const char* kpi_type = "Node";

    // Init the event
    Prplprobe__Internal__V1__Event e_probe = PRPLPROBE__INTERNAL__V1__EVENT__INIT;
    init_event(&e_probe, kpi_name, kpi_type);

    // Macro to set data to any type of event
    set_event_data(kpi__networkmap__v1__networkmap_node, e_probe, kpi, TYPE_URL_NETWORKMAP);

    // ---------------- send ----------------

    // Cloud event
    Io__Cloudevents__V1__CloudEventBatch ce_batch = IO__CLOUDEVENTS__V1__CLOUD_EVENT_BATCH__INIT;
    init_ce_batch(&ce_batch, 1);

    // Add event to ce_batch
    add_event_to_batch(&ce_batch, e_probe);

    // generate and send the event (base64 encoded serialized protobuf message)
    b64_msg = gen_message(&ce_batch);

    kpi_deallocation(&kpi);
    free_kpi_otherinfo(&kpi);

    // free all resources
    del_ce_batch(&ce_batch);
    del_event(&e_probe);

exit:;
    return b64_msg;
}
#endif

// receives a string separated by spaces: e.g.: "Tag1 Tag2 Tag3" -> [Tag1,Tag2,Tag3]
static char* convert_string_to_list_legacy_format(char* data_buf) {
    amxc_llist_t ll_words;
    amxc_llist_init(&ll_words);
    amxc_string_t param_str;
    amxc_string_init(&param_str, 0);
    amxc_string_setf(&param_str, "%s", data_buf);
    amxc_string_split_to_llist(&param_str, &ll_words, ' ');

    size_t ll_words_size = amxc_llist_size(&ll_words);

    amxc_string_t val_str;
    amxc_string_init(&val_str, 0);
    amxc_string_setf(&val_str, "%s", "[");
    int i = 1;
    amxc_llist_for_each(itw, (&ll_words)) {
        amxc_string_t* it_str = amxc_string_from_llist_it(itw);
        const char* str_ptr = amxc_string_get(it_str, 0);
        if(i == (int) ll_words_size) {
            amxc_string_appendf(&val_str, "%s", str_ptr);
        } else {
            amxc_string_appendf(&val_str, "%s,", str_ptr);
        }
        i++;
    }
    amxc_string_appendf(&val_str, "%s", "]");
    //char* buf = strdup(amxc_string_get(&val_str, 0));
    char* buf = amxc_string_take_buffer(&val_str);
    amxc_string_clean(&val_str);
    amxc_llist_clean(&ll_words, amxc_string_list_it_free);
    amxc_string_clean(&param_str);
    return buf;
}


static void processParameter(amxc_var_t* parameter, amxc_var_t* networkMap) {
    const char* key = amxc_var_key(parameter);

    for(int i = 0; parameters[i] != NULL; i++) {
        if(key && !strcmp(key, parameters[i])) {
            switch(amxc_var_type_of(parameter)) {
            case AMXC_VAR_ID_CSTRING: {
                char* value = amxc_var_get_cstring_t(parameter);
                if((value != NULL) && (value[0] != '\0')) {
                    if(!strcmp(key, "Tags") || !strcmp(key, "Alternative")) {
                        char* converted_val_buf = convert_string_to_list_legacy_format(value);
                        amxc_var_add_key(cstring_t, networkMap, parameters[i], converted_val_buf);
                        free(converted_val_buf);
                    } else {
                        amxc_var_add_key(cstring_t, networkMap, parameters[i], value);
                    }
                }
                free((char*) value);
                break;
            }
            case AMXC_VAR_ID_UINT32: {
                uint32_t value_ui32 = amxc_var_get_uint32_t(parameter);
                char buffer[12];
                snprintf(buffer, sizeof(buffer), "%u", value_ui32);
                amxc_var_add_key(cstring_t, networkMap, parameters[i], buffer);
                break;
            }
            case AMXC_VAR_ID_UINT64: {
                uint64_t value_ui64 = amxc_var_get_uint64_t(parameter);
                char buffer[21];
                snprintf(buffer, sizeof(buffer), "%llu", (unsigned long long) value_ui64);
                amxc_var_add_key(cstring_t, networkMap, parameters[i], buffer);
                break;
            }
            case AMXC_VAR_ID_INT64: {
                int64_t value_i64 = amxc_var_get_int64_t(parameter);
                amxc_var_add_key(bool, networkMap, parameters[i], value_i64);
                break;
            }
            case AMXC_VAR_ID_INT32: {
                int32_t value_i32 = amxc_var_get_int32_t(parameter);
                char buffer[12];
                snprintf(buffer, sizeof(buffer), "%d", value_i32);
                amxc_var_add_key(cstring_t, networkMap, parameters[i], buffer);
                break;
            }
            default:
                break;
            }
            return;
        }
    }
}

static void getDeviceParameters(amxc_var_t* deviceParameter, amxc_var_t* networkMap) {
    amxc_var_t* paramList = NULL;

    // Determine if we're working with a list or a single item
    if(amxc_var_type_of(deviceParameter) == AMXC_VAR_ID_LIST) {
        paramList = amxc_var_get_path(deviceParameter, "0", AMXC_VAR_FLAG_DEFAULT);
    } else {
        amxc_var_new(&paramList);
        amxc_var_copy(paramList, deviceParameter);
    }

    if(paramList) {
        amxc_var_for_each(it_var_get, paramList) {
            processParameter(it_var_get, networkMap);
        }

        if(amxc_var_type_of(deviceParameter) != AMXC_VAR_ID_LIST) {
            amxc_var_delete(&paramList);
        }
    }
}

static void getChildrenNames(amxc_var_t* children, amxc_var_t* networkMap) {

    char childrenList[STAT_SIZE + 1] = {0}; // Initialize buffer for names

    amxc_var_t* child = NULL;
    amxc_var_new(&child);
    amxc_var_copy(child, children);

    // Determine correct path based on type
    const char* childPath = (amxc_var_type_of(children) == AMXC_VAR_ID_LIST) ? "0.Children" : "Children";

    amxc_var_for_each(childList, amxc_var_get_path(child, childPath, AMXC_VAR_FLAG_DEFAULT)) {
        const char* alias = GET_CHAR(childList, "Alias");
        if(alias) {
            strncat(childrenList, alias, sizeof(childrenList) - strlen(childrenList) - 1);
            strncat(childrenList, " ", sizeof(childrenList) - strlen(childrenList) - 1);
        }
    }

    // Add childrenList to networkMap only if it's not empty
    if(childrenList[0] != '\0') {
        char* converted_val_buf = convert_string_to_list_legacy_format(childrenList);
        amxc_var_add_key(cstring_t, networkMap, "Children", converted_val_buf);
        free(converted_val_buf);
    }

    amxc_var_delete(&child);

}

static void get_deviceData(amxc_var_t* deviceData, amxc_var_t* networkMap) {

    // Extract device parameters and store them in networkMap
    getDeviceParameters(deviceData, networkMap);

    // Retrieve and store children names in networkMap
    getChildrenNames(deviceData, networkMap);

    // Send the generated network map data
    char* b64_msg = NULL;
#ifndef CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_LEGACY_DATA_FORMAT
    b64_msg = send_Networkmap(networkMap);
#endif
    send_event("Networkmap", "Node", networkMap, b64_msg);

    // Clean up networkMap to free allocated memory
    amxc_var_clean(networkMap);

    // Reinitialize networkMap
    amxc_var_init(networkMap);
    amxc_var_set_type(networkMap, AMXC_VAR_ID_HTABLE);

}

static void getChildData(amxc_var_t* childData, amxc_var_t* networkMap) {

    amxc_var_t* sub_child = NULL;
    amxc_var_new(&sub_child);
    amxc_var_copy(sub_child, childData);

    amxc_var_for_each(sub_childData, amxc_var_get_path(sub_child, "Children", AMXC_VAR_FLAG_DEFAULT)) {
        get_deviceData(sub_childData, networkMap);

        amxc_var_t* nested = amxc_var_get_path(sub_childData, "Children", AMXC_VAR_FLAG_DEFAULT);
        if(nested != NULL) {
get_child:
            get_deviceData(nested, networkMap);

            nested = amxc_var_get_path(nested, "0.Children", AMXC_VAR_FLAG_DEFAULT);
            if(nested != NULL) {
                goto get_child;
            }
            getChildData(nested, networkMap);
        }

    }
    amxc_var_delete(&sub_child);
}

static void browseTopology(amxc_var_t* data) {

    amxc_var_t networkMap;
    amxc_var_init(&networkMap);
    amxc_var_set_type(&networkMap, AMXC_VAR_ID_HTABLE);

    get_deviceData(data, &networkMap);

    amxc_var_for_each(children, amxc_var_get_path(data, "0.Children", AMXC_VAR_FLAG_DEFAULT)) {

        get_deviceData(children, &networkMap);

        getChildData(children, &networkMap);
    }

    char* b64_msg = NULL;
#ifndef CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_LEGACY_DATA_FORMAT
    b64_msg = send_Networkmap(&networkMap);
#endif
    send_event("Networkmap", "Node", &networkMap, b64_msg);

    amxc_var_clean(&networkMap);
}

// Trigger at boot and event
void networkmap_Topology_event_cb(amxp_timer_t* timer UNUSED, void* priv UNUSED) {
    amxb_bus_ctx_t* bus_ctx = get_bus_ctx();
    if(!bus_ctx) {
        SAH_TRACEZ_ERROR(ME, "Cannot retrieve bus ctx");
        return;
    }

    int retval = 0;

    amxc_var_t ret_instances;
    amxc_var_init(&ret_instances);
    retval = amxb_call(bus_ctx, "Devices.Device.1.", "topology", NULL, &ret_instances, 20);
    if(retval != amxd_status_ok) {
        SAH_TRACEZ_ERROR(ME, "Failed to get %s , Return status = %d", "Devices.Device.", retval);
    }

    browseTopology(&ret_instances);

    amxc_var_clean(&ret_instances);

}
