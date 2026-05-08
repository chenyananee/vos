/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#include "vos_kernel.h"

vos_status_t vos_kernel_init(vos_kernel_t *kernel, vos_task_t *tasks, vos_size_t max_tasks)
{
    vos_size_t i;

    if (kernel == VOS_NULL || tasks == VOS_NULL || max_tasks == 0)
    {
        return VOS_ERR;
    }

    kernel->tasks = tasks;
    kernel->max_tasks = max_tasks;
    kernel->task_count = 0;

    for (i = 0; i < max_tasks; i++)
    {
        kernel->tasks[i].func = VOS_NULL;
        kernel->tasks[i].period = 0;
        kernel->tasks[i].elapsed = 0;
        kernel->tasks[i].exec_time = 0;
        kernel->tasks[i].max_exec_time = 0;
        kernel->tasks[i].compensate = 0;
        kernel->tasks[i].state = VOS_TASK_IDLE;
    }

    return VOS_OK;
}

vos_status_t vos_kernel_register(vos_kernel_t *kernel, vos_task_func_t func, vos_u32_t period)
{
    if (kernel == VOS_NULL || func == VOS_NULL || period == 0)
    {
        return VOS_ERR;
    }

    if (kernel->task_count >= kernel->max_tasks)
    {
        return VOS_ERR;
    }

    kernel->tasks[kernel->task_count].func = func;
    kernel->tasks[kernel->task_count].period = period;
    kernel->tasks[kernel->task_count].elapsed = 0;
    kernel->tasks[kernel->task_count].exec_time = 0;
    kernel->tasks[kernel->task_count].max_exec_time = 0;
    kernel->tasks[kernel->task_count].compensate = 0;
    kernel->tasks[kernel->task_count].state = VOS_TASK_READY;

    kernel->task_count++;

    return VOS_OK;
}

void vos_kernel_tick(vos_kernel_t *kernel, vos_u32_t delta)
{
    vos_size_t i;
    vos_u32_t new_elapsed;

    if (kernel == VOS_NULL || delta == 0)
    {
        return;
    }

    for (i = 0; i < kernel->task_count; i++)
    {
        if (kernel->tasks[i].state != VOS_TASK_IDLE)
        {
            new_elapsed = kernel->tasks[i].elapsed + delta;

            if (new_elapsed < kernel->tasks[i].elapsed)
            {
                kernel->tasks[i].elapsed = kernel->tasks[i].period;
            }
            else
            {
                kernel->tasks[i].elapsed = new_elapsed;
            }
        }
    }
}

vos_status_t vos_kernel_schedule(vos_kernel_t *kernel, vos_u32_t (*get_tick)(void))
{
    vos_size_t i;
    vos_u32_t start_tick;
    vos_u32_t end_tick;
    vos_s32_t diff;

    if (kernel == VOS_NULL)
    {
        return VOS_ERR;
    }

    for (i = 0; i < kernel->task_count; i++)
    {
        if (kernel->tasks[i].state != VOS_TASK_READY)
        {
            continue;
        }

        diff = (vos_s32_t)kernel->tasks[i].elapsed - (vos_s32_t)kernel->tasks[i].period
               + kernel->tasks[i].compensate;

        if (diff < 0)
        {
            continue;
        }

        if (get_tick != VOS_NULL)
        {
            start_tick = get_tick();
        }

        kernel->tasks[i].state = VOS_TASK_RUNNING;
        kernel->tasks[i].func();
        kernel->tasks[i].state = VOS_TASK_READY;
        kernel->tasks[i].elapsed = 0;

        if (diff > (vos_s32_t)kernel->tasks[i].period)
        {
            kernel->tasks[i].compensate = (vos_s32_t)kernel->tasks[i].period;
        }
        else if (diff < -(vos_s32_t)kernel->tasks[i].period)
        {
            kernel->tasks[i].compensate = -(vos_s32_t)kernel->tasks[i].period;
        }
        else
        {
            kernel->tasks[i].compensate = diff;
        }

        if (get_tick != VOS_NULL)
        {
            end_tick = get_tick();
            kernel->tasks[i].exec_time = end_tick - start_tick;

            if (kernel->tasks[i].exec_time > kernel->tasks[i].max_exec_time)
            {
                kernel->tasks[i].max_exec_time = kernel->tasks[i].exec_time;
            }
        }

        return VOS_OK;
    }

    return VOS_ERR;
}

vos_status_t vos_kernel_get_exec_time(vos_kernel_t *kernel, vos_size_t index,
                                      vos_u32_t *exec_time, vos_u32_t *max_exec_time)
{
    if (kernel == VOS_NULL || index >= kernel->task_count)
    {
        return VOS_ERR;
    }

    if (exec_time != VOS_NULL)
    {
        *exec_time = kernel->tasks[index].exec_time;
    }

    if (max_exec_time != VOS_NULL)
    {
        *max_exec_time = kernel->tasks[index].max_exec_time;
    }

    return VOS_OK;
}
