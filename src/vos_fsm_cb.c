/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#include "vos_fsm_cb.h"

static vos_fsm_cb_state_t* vos_fsm_cb_find(vos_fsm_cb_t *fsm, vos_u32_t state)
{
    vos_size_t i;

    for (i = 0; i < fsm->count; i++)
    {
        if (fsm->states[i].state == state)
        {
            return &fsm->states[i];
        }
    }

    return VOS_NULL;
}

vos_status_t vos_fsm_cb_init(vos_fsm_cb_t *fsm, vos_fsm_cb_state_t *states,
                             vos_u32_t count, void *context, vos_u32_t init_state)
{
    vos_fsm_cb_state_t *s;

    if (fsm == VOS_NULL || states == VOS_NULL || count == 0)
    {
        return VOS_ERR;
    }

    fsm->states = states;
    fsm->count = count;
    fsm->context = context;
    fsm->current = init_state;

    s = vos_fsm_cb_find(fsm, init_state);
    if (s != VOS_NULL && s->entry != VOS_NULL)
    {
        s->entry(context);
    }

    return VOS_OK;
}

vos_status_t vos_fsm_cb_jump(vos_fsm_cb_t *fsm, vos_u32_t next)
{
    vos_fsm_cb_state_t *old;
    vos_fsm_cb_state_t *new;

    if (fsm == VOS_NULL)
    {
        return VOS_ERR;
    }

    if (next == fsm->current)
    {
        return VOS_OK;
    }

    old = vos_fsm_cb_find(fsm, fsm->current);
    new = vos_fsm_cb_find(fsm, next);

    if (new == VOS_NULL)
    {
        return VOS_ERR;
    }

    if (old != VOS_NULL && old->exit != VOS_NULL)
    {
        old->exit(fsm->context);
    }

    fsm->current = next;

    if (new->entry != VOS_NULL)
    {
        new->entry(fsm->context);
    }

    return VOS_OK;
}

vos_status_t vos_fsm_cb_poll(vos_fsm_cb_t *fsm)
{
    vos_fsm_cb_state_t *s;

    if (fsm == VOS_NULL)
    {
        return VOS_ERR;
    }

    s = vos_fsm_cb_find(fsm, fsm->current);
    if (s == VOS_NULL)
    {
        return VOS_ERR;
    }

    if (s->poll != VOS_NULL)
    {
        s->poll(fsm->context);
    }

    return VOS_OK;
}

vos_u32_t vos_fsm_cb_get_state(vos_fsm_cb_t *fsm)
{
    return fsm->current;
}

void vos_fsm_cb_set_state(vos_fsm_cb_t *fsm, vos_u32_t state)
{
    fsm->current = state;
}
