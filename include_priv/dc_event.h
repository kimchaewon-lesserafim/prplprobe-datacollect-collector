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

#ifndef _DC_EVENT_H
#define _DC_EVENT_H

#ifdef __cplusplus
extern "C"
{
#endif

#include <unistd.h>
#include <amxc/amxc.h>
#include <amxp/amxp.h>

typedef struct {
    amxp_timer_t* timer;
    amxc_llist_it_t it;
} event_t;

/* Used for batch events */
typedef struct {
    amxc_var_t kpi_var;
    amxc_llist_it_t it;
} b_event_t;

void init_event_list(void);
void del_event_list(void);

void init_batch_event_list(amxc_llist_t* batch_event_list);
void del_batch_event_list(amxc_llist_t* batch_event_list);
#define INIT_APPEND_EVENT(batch_ev_lst, ev) \
    ev = (b_event_t*) calloc(1, sizeof(b_event_t)); \
    amxc_var_init(&ev->kpi_var); \
    amxc_var_set_type(&ev->kpi_var, AMXC_VAR_ID_HTABLE); \
    amxc_llist_it_init(&ev->it); \
    amxc_llist_append(batch_ev_lst, &ev->it); \

void init_periodic_event(uint32_t interval, amxp_timer_cb_t cb, void* priv);

void send_event(const char* coll_name, const char* event_name, amxc_var_t* event_kpi, char* protobuf_msg);
void send_batch_event(const char* coll_name, const char* event_name, amxc_llist_t* event_lst, char* proto_msg);

#ifdef __cplusplus
}
#endif

#endif  /* _DC_EVENT_H */
