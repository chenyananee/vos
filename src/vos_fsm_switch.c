/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#include "vos_fsm_switch.h"

void vos_fsm_switch_init(vos_fsm_switch_t *fsm, vos_fsm_switch_handler_t handler,
                         void *context, vos_u32_t init_state)
{
    fsm->handler = handler;
    fsm->context = context;
    fsm->state = init_state;
}

void vos_fsm_switch_jump(vos_fsm_switch_t *fsm, vos_u32_t event)
{
    vos_u32_t next_state;

    if (fsm == VOS_NULL || fsm->handler == VOS_NULL)
    {
        return;
    }

    next_state = fsm->handler(fsm->context, fsm->state, event);
    fsm->state = next_state;
}

vos_u32_t vos_fsm_switch_get_state(vos_fsm_switch_t *fsm)
{
    return fsm->state;
}

void vos_fsm_switch_set_state(vos_fsm_switch_t *fsm, vos_u32_t state)
{
    fsm->state = state;
}
