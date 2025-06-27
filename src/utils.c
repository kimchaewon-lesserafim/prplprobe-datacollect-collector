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

#include <utils.h>

#define ME "utils"


char g_timestamp[256]; // legacy timestamp format, e.g: YYYY-MM-DDTHH:MM:SS.743+02:00

// From: https://nachtimwald.com/2017/11/18/base64-encode-and-decode-in-c/
const char b64chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static size_t b64_encoded_size(size_t inlen) {
    size_t ret;

    ret = inlen;
    if(inlen % 3 != 0) {
        ret += 3 - (inlen % 3);
    }
    ret /= 3;
    ret *= 4;

    return ret;
}

char* b64_encode(const unsigned char* in, size_t len) {
    char* out;
    size_t elen;
    size_t i;
    size_t j;
    size_t v;

    if((in == NULL) || (len == 0)) {
        return NULL;
    }

    elen = b64_encoded_size(len);
    out = malloc(elen + 1);
    out[elen] = '\0';

    for(i = 0, j = 0; i < len; i += 3, j += 4) {
        v = in[i];
        v = i + 1 < len ? v << 8 | in[i + 1] : v << 8;
        v = i + 2 < len ? v << 8 | in[i + 2] : v << 8;

        out[j] = b64chars[(v >> 18) & 0x3F];
        out[j + 1] = b64chars[(v >> 12) & 0x3F];
        if(i + 1 < len) {
            out[j + 2] = b64chars[(v >> 6) & 0x3F];
        } else {
            out[j + 2] = '=';
        }
        if(i + 2 < len) {
            out[j + 3] = b64chars[v & 0x3F];
        } else {
            out[j + 3] = '=';
        }
    }

    return out;
}

const char* get_timezone(void) {
    time_t rawtime;
    const struct tm* ptm;
    time(&rawtime);
    ptm = localtime(&rawtime);
    SAH_TRACEZ_INFO(ME, "Timezone is: %s", ptm->tm_zone);
    return ptm->tm_zone;
}

char* get_timestamp(void) {
    return g_timestamp;
}

void set_timestamp(void) {
    // get timestamp of event
    struct timeval timeval;
    gettimeofday(&timeval, NULL);

    int ms = (int) (timeval.tv_usec / 1000.0); // Round to nearest milliseconds
    if(ms >= 1000) {                           // Allow for rounding up to nearest second
        ms -= 1000;
        timeval.tv_sec++;
    }
    struct tm* timestamp = localtime(&timeval.tv_sec);

    char time_buf[256];
    char time_zone[128];
    strftime(time_buf, sizeof(time_buf), "%FT%T", timestamp);
    snprintf(&time_buf[strlen(time_buf)], sizeof(time_buf) - strlen(time_buf), ".%03d", ms);

    /* get time zone */
    size_t length = strftime(time_zone, sizeof(time_zone), "%z", timestamp);
    char min_offset[] = { time_zone[length - 2], time_zone[length - 1], '\0' };
    sprintf(time_zone + length - 2, ":%s", min_offset);
    strcat(time_buf, time_zone);
    strcpy(g_timestamp, time_buf); //update timestamp
}

void toLower(char* str) {
    for(size_t i = 0; i < strlen(str); i++) {
        char c = str[i];
        str[i] = tolower(c);
    }
}

const char* getRadioWifiName(const char* frequencyBand) {
    if(!frequencyBand || !*frequencyBand) {
        SAH_TRACE_ERROR("Frequency is NULL");
        return NULL;
    }

    const char* ret;
    if(!strcmp(frequencyBand, "2.4GHz") || !strcmp(frequencyBand, "rad2g0")) {
        ret = "wifi0";
    } else if(!strcmp(frequencyBand, "5GHz") || !strcmp(frequencyBand, "rad5g0")) {
        ret = "wifi1";
    } else if(!strcmp(frequencyBand, "6GHz") || !strcmp(frequencyBand, "rad6g0")) {
        ret = "wifi2";
    } else {
        ret = "Undefined";
    }

    return ret;
}

