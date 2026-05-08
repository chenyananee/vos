/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#include "vos_soft_time.h"

vos_status_t vos_soft_time_init(vos_soft_time_t *mgr, vos_timer_t *timers, vos_size_t max_timers)
{
    vos_size_t i;

    if (mgr == VOS_NULL || timers == VOS_NULL || max_timers == 0)
    {
        return VOS_ERR;
    }

    mgr->timers = timers;
    mgr->max_timers = max_timers;
    mgr->timer_count = 0;

    for (i = 0; i < max_timers; i++)
    {
        mgr->timers[i].callback = VOS_NULL;
        mgr->timers[i].context = VOS_NULL;
        mgr->timers[i].timeout = 0;
        mgr->timers[i].elapsed = 0;
        mgr->timers[i].mode = VOS_TIMER_ONCE;
        mgr->timers[i].state = VOS_TIMER_IDLE;
    }

    return VOS_OK;
}

vos_s32_t vos_timer_create(vos_soft_time_t *mgr, vos_timer_cb_t callback,
                           void *context, vos_u32_t timeout, vos_timer_mode_t mode)
{
    vos_size_t index;

    if (mgr == VOS_NULL || callback == VOS_NULL || timeout == 0)
    {
        return VOS_ERR;
    }

    if (mgr->timer_count >= mgr->max_timers)
    {
        return VOS_ERR;
    }

    index = mgr->timer_count;

    mgr->timers[index].callback = callback;
    mgr->timers[index].context = context;
    mgr->timers[index].timeout = timeout;
    mgr->timers[index].elapsed = 0;
    mgr->timers[index].mode = mode;
    mgr->timers[index].state = VOS_TIMER_STOPPED;

    mgr->timer_count++;

    return (vos_s32_t)index;
}

vos_status_t vos_timer_start(vos_soft_time_t *mgr, vos_size_t index)
{
    if (mgr == VOS_NULL || index >= mgr->timer_count)
    {
        return VOS_ERR;
    }

    if (mgr->timers[index].state == VOS_TIMER_IDLE)
    {
        return VOS_ERR;
    }

    mgr->timers[index].state = VOS_TIMER_RUNNING;
    mgr->timers[index].elapsed = 0;

    return VOS_OK;
}

vos_status_t vos_timer_stop(vos_soft_time_t *mgr, vos_size_t index)
{
    if (mgr == VOS_NULL || index >= mgr->timer_count)
    {
        return VOS_ERR;
    }

    if (mgr->timers[index].state == VOS_TIMER_IDLE)
    {
        return VOS_ERR;
    }

    mgr->timers[index].state = VOS_TIMER_STOPPED;

    return VOS_OK;
}

vos_status_t vos_timer_reset(vos_soft_time_t *mgr, vos_size_t index)
{
    if (mgr == VOS_NULL || index >= mgr->timer_count)
    {
        return VOS_ERR;
    }

    if (mgr->timers[index].state == VOS_TIMER_IDLE)
    {
        return VOS_ERR;
    }

    mgr->timers[index].elapsed = 0;

    return VOS_OK;
}

vos_status_t vos_timer_delete(vos_soft_time_t *mgr, vos_size_t index)
{
    if (mgr == VOS_NULL || index >= mgr->timer_count)
    {
        return VOS_ERR;
    }

    if (mgr->timers[index].state == VOS_TIMER_IDLE)
    {
        return VOS_ERR;
    }

    /* Compact array by moving last timer to deleted slot */
    if (index < mgr->timer_count - 1)
    {
        mgr->timers[index] = mgr->timers[mgr->timer_count - 1];
    }

    mgr->timers[mgr->timer_count - 1].callback = VOS_NULL;
    mgr->timers[mgr->timer_count - 1].context = VOS_NULL;
    mgr->timers[mgr->timer_count - 1].timeout = 0;
    mgr->timers[mgr->timer_count - 1].elapsed = 0;
    mgr->timers[mgr->timer_count - 1].mode = VOS_TIMER_ONCE;
    mgr->timers[mgr->timer_count - 1].state = VOS_TIMER_IDLE;

    mgr->timer_count--;

    return VOS_OK;
}

void vos_soft_time_tick(vos_soft_time_t *mgr, vos_u32_t delta)
{
    vos_size_t i;
    vos_u32_t new_elapsed;

    if (mgr == VOS_NULL || delta == 0)
    {
        return;
    }

    for (i = 0; i < mgr->timer_count; i++)
    {
        if (mgr->timers[i].state != VOS_TIMER_RUNNING)
        {
            continue;
        }

        new_elapsed = mgr->timers[i].elapsed + delta;

        if (new_elapsed < mgr->timers[i].elapsed)
        {
            new_elapsed = mgr->timers[i].timeout;
        }

        mgr->timers[i].elapsed = new_elapsed;

        if (mgr->timers[i].elapsed >= mgr->timers[i].timeout)
        {
            if (mgr->timers[i].callback != VOS_NULL)
            {
                mgr->timers[i].callback(mgr->timers[i].context);
            }

            if (mgr->timers[i].mode == VOS_TIMER_ONCE)
            {
                mgr->timers[i].state = VOS_TIMER_STOPPED;
            }
            else
            {
                mgr->timers[i].elapsed = 0;
            }
        }
    }
}

vos_timer_state_t vos_timer_get_state(vos_soft_time_t *mgr, vos_size_t index)
{
    if (mgr == VOS_NULL || index >= mgr->timer_count)
    {
        return VOS_TIMER_IDLE;
    }

    return mgr->timers[index].state;
}