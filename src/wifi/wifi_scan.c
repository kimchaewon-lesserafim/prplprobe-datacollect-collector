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

#include <wifi.h>
#include <debug/sahtrace_macros.h>
#include "dc_event.h"

#define ME "wifi"

uint32_t scanCountWifi0 = 0;
uint32_t scanCountWifi1 = 0;
uint32_t scanCountWifi2 = 0;

#ifndef CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_LEGACY_DATA_FORMAT
static char* set_Scan_protobuf_msg(amxc_var_t* data) {

    SAH_TRACEZ_INFO(ME, "Sending wifi Scan data");
    // ---------------- format data
    // KPI to recover
    Kpi__Wifi__V1__WifiScan kpi = KPI__WIFI__V1__WIFI_SCAN__INIT;

    // add KPI to protobuf data type
    kpi.interface = (char*) GET_CHAR(data, "SCAN");
    kpi.ssid = (char*) GET_CHAR(data, "SSID");
    kpi.bssid = (char*) GET_CHAR(data, "BSSID");
    kpi.signalnoiseratio = GET_INT32(data, "SignalNoiseRatio");
    kpi.noise = GET_INT32(data, "Noise");
    kpi.signalstrength = GET_INT32(data, "SignalStrength");
    kpi.channel = GET_UINT32(data, "Channel");
    kpi.bandwidth = GET_UINT32(data, "Bandwidth");

    // ---------------- encapsulate and send ----------------
    const char* kpi_name = "Wifi";
    const char* kpi_type = "Scan";
    char kpi_url[100];
    snprintf(kpi_url, sizeof(kpi_url), "%s%s", TYPE_URL, kpi_type);

    SAH_TRACEZ_INFO(ME, "kpi ssid = %s", kpi.ssid);
    // Init the event
    Prplprobe__Internal__V1__Event e_probe = PRPLPROBE__INTERNAL__V1__EVENT__INIT;
    init_event(&e_probe, kpi_name, kpi_type);

    // Macro to set data to any type of event
    set_event_data(kpi__wifi__v1__wifi_scan, e_probe, kpi, kpi_url);

    // ---------------- send ----------------

    // Cloud event
    Io__Cloudevents__V1__CloudEventBatch ce_batch = IO__CLOUDEVENTS__V1__CLOUD_EVENT_BATCH__INIT;
    init_ce_batch(&ce_batch, 1);

    // Add event to ce_batch
    add_event_to_batch(&ce_batch, e_probe);

    // generate and send the event (base64 encoded serialized protobuf message)
    char* b64_msg = gen_message(&ce_batch);

    // free all resources
    del_ce_batch(&ce_batch);
    del_event(&e_probe);

    return b64_msg;
}
#endif
void wifiScanCallBack (const amxb_bus_ctx_t* bus_ctx, amxb_request_t* req, UNUSED int status,
                       UNUSED void* priv) {

    const char* call_status = GETP_CHAR(req->result, "0.Status");
    if((call_status == NULL) || strcmp("Complete", call_status)) {
        SAH_TRACEZ_ERROR(ME, "Failed to Complete WiFi NeighboringWiFiDiagnostic, Status = %s", call_status);
        amxc_var_dump((const amxc_var_t*) &req, STDOUT_FILENO);
        goto exit;
    }

    amxc_var_for_each(it_var, amxc_var_get_path(req->result, "0.Result", AMXC_VAR_FLAG_DEFAULT)) {

        amxc_var_t scan;
        amxc_var_init(&scan);
        amxc_var_set_type(&scan, AMXC_VAR_ID_HTABLE);
        uint32_t bandwidthValue = 0;

        const char* operatingChannelBwd = GETP_CHAR(it_var, "OperatingChannelBandwidth");

        if(strcmp(operatingChannelBwd, "20MHz")) {
            bandwidthValue = 20;
        } else if(strcmp(operatingChannelBwd, "40MHz")) {
            bandwidthValue = 40;
        } else if(strcmp(operatingChannelBwd, "80MHz")) {
            bandwidthValue = 80;
        } else if(strcmp(operatingChannelBwd, "160MHz")) {
            bandwidthValue = 160;
        } else if(strcmp(operatingChannelBwd, "320MHz")) {
            bandwidthValue = 320;
        } else if(strcmp(operatingChannelBwd, "10MHz")) {
            bandwidthValue = 10;
        } else if(strcmp(operatingChannelBwd, "5MHz")) {
            bandwidthValue = 5;
        } else if(strcmp(operatingChannelBwd, "2MHz")) {
            bandwidthValue = 2;
        }

        amxc_var_add_key(uint32_t, &scan, "Bandwidth", bandwidthValue);
        amxc_var_add_key(cstring_t, &scan, "BSSID", GETP_CHAR(it_var, "BSSID"));
        amxc_var_add_key(uint32_t, &scan, "Channel", GETP_UINT32(it_var, "Channel"));
        amxc_var_add_key(cstring_t, &scan, "SCAN", getRadioWifiName(GETP_CHAR(it_var, "OperatingFrequencyBand")));
        amxc_var_add_key(int32_t, &scan, "Noise", GETP_INT32(it_var, "Noise"));
        amxc_var_add_key(int32_t, &scan, "SignalNoiseRatio", GETP_INT32(it_var, "SignalStrength") - GETP_UINT64(it_var, "Noise"));
        amxc_var_add_key(int32_t, &scan, "SignalStrength", GETP_INT32(it_var, "SignalStrength"));
        amxc_var_add_key(cstring_t, &scan, "SSID", GETP_CHAR(it_var, "SSID"));


        //fetch the ssid scan count for the scan count KPI
        if(strncmp(getRadioWifiName(GETP_CHAR(it_var, "OperatingFrequencyBand")), "wifi0", 5)) {
            scanCountWifi0++;
        } else if(strncmp(getRadioWifiName(GETP_CHAR(it_var, "OperatingFrequencyBand")), "wifi1", 5)) {
            scanCountWifi1++;
        } else {
            scanCountWifi2++;
        }
        // Format and send Event
        char* b64_msg = NULL;
#ifndef CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_LEGACY_DATA_FORMAT
        b64_msg = set_Scan_protobuf_msg(&scan);
#endif
        send_event("WIFI", "Scan", &scan, b64_msg);

        amxc_var_clean(&scan);
    }
    amxb_close_request(&req);

    //Process the scan count
    amxc_var_t ret_instances;
    amxc_var_init(&ret_instances);
    int retval = 0;
    retval = amxb_call((amxb_bus_ctx_t* const) bus_ctx, "WiFi.Radio.", "_get_instances", NULL, &ret_instances, 5);
    if(retval != amxd_status_ok) {
        SAH_TRACEZ_ERROR(ME, "Failed to WiFi.Radio. Return status = %d", retval);
    }

    amxc_var_for_each(it_var, amxc_var_get_path(&ret_instances, "0", AMXC_VAR_FLAG_DEFAULT)) {
        const char* radio_key = amxc_var_key(it_var);
        char path[128] = {0};
        int retVal = 0;
        amxc_var_t ret;
        amxc_var_init(&ret);

        snprintf(path, sizeof(path), "%sOperatingFrequencyBand", radio_key);
        retVal = amxb_get((amxb_bus_ctx_t* const) bus_ctx, path, 0, &ret, 5);

        if(retVal != amxd_status_ok) {
            SAH_TRACEZ_ERROR(ME, "Failed to get %s , Return status = %d", path, retVal);
        }

        amxc_var_t scan_count;
        amxc_var_init(&scan_count);
        amxc_var_set_type(&scan_count, AMXC_VAR_ID_HTABLE);

        amxc_var_add_key(cstring_t, &scan_count, "SCAN", getRadioWifiName(GETP_CHAR(&ret, "0.0.OperatingFrequencyBand")));
        if(!strncmp(getRadioWifiName(GETP_CHAR(&ret, "0.0.OperatingFrequencyBand")), "wifi0", 5)) {
            amxc_var_add_key(uint32_t, &scan_count, "SSIDCount", scanCountWifi0);
        } else if(!strncmp(getRadioWifiName(GETP_CHAR(&ret, "0.0.OperatingFrequencyBand")), "wifi1", 5)) {
            amxc_var_add_key(uint32_t, &scan_count, "SSIDCount", scanCountWifi1);
        } else {
            amxc_var_add_key(uint32_t, &scan_count, "SSIDCount", scanCountWifi2);
        }
        char* b64_msg = NULL;
#ifndef CONFIG_SAH_DATACOLLECT_COLLECTOR_USE_LEGACY_DATA_FORMAT
        b64_msg = set_ScanCount_protobuf_msg(&scan_count);
#endif
        send_event("WIFI", "ScanCount", &scan_count, b64_msg);
        amxc_var_clean(&scan_count);
        amxc_var_clean(&ret);

    }

    amxc_var_clean(&ret_instances);

exit:
    amxb_close_request(&req);
    return;
}

void wifi_Scan(amxp_timer_t* timer UNUSED, void* priv UNUSED) {
    amxb_bus_ctx_t* bus_ctx = get_bus_ctx();
    amxb_request_t* request = NULL;
    if(!bus_ctx) {
        SAH_TRACEZ_ERROR(ME, "Cannot retrieve bus ctx");
        return;
    }

    //async call for NeighboringWiFiDiagnostic
    request = amxb_async_call(bus_ctx, "WiFi.", "NeighboringWiFiDiagnostic", NULL, wifiScanCallBack, NULL);
    when_null_trace(request, stop, ERROR, "Failed to call Device.NeighboringWiFiDiagnostic()");


stop:
    return;
}
