/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_KERNEL_H
#define VOS_KERNEL_H

#include "vos_types.h"

typedef void (*vos_task_func_t)(void);

typedef enum
{
    VOS_TASK_IDLE = 0,
    VOS_TASK_READY,
    VOS_TASK_RUNNING
} vos_task_state_t;

typedef struct
{
    vos_task_func_t func;
    vos_u32_t period;
    vos_u32_t elapsed;
    vos_u32_t exec_time;
    vos_u32_t max_exec_time;
    vos_s32_t compensate;
    vos_task_state_t state;
} vos_task_t;

typedef struct
{
    vos_task_t *tasks;
    vos_size_t max_tasks;
    vos_size_t task_count;
} vos_kernel_t;

/**
 * @brief Initialize kernel
 *
 * @param[out]  kernel      Kernel instance
 * @param[in]   tasks       Task array buffer
 * @param[in]   max_tasks   Maximum task count
 *
 * @return VOS_OK on success
 */
vos_status_t vos_kernel_init(vos_kernel_t *kernel, vos_task_t *tasks, vos_size_t max_tasks);

/**
 * @brief Register a task
 *
 * @param[out]  kernel      Kernel instance
 * @param[in]   func        Task function
 * @param[in]   period      Time slice period in ticks
 *
 * @return VOS_OK on success, VOS_ERR if full
 */
vos_status_t vos_kernel_register(vos_kernel_t *kernel, vos_task_func_t func, vos_u32_t period);

/**
 * @brief Tick handler, call from timer ISR
 *
 * @param[out]  kernel      Kernel instance
 * @param[in]   delta       Ticks elapsed since last call
 */
void vos_kernel_tick(vos_kernel_t *kernel, vos_u32_t delta);

/**
 * @brief Scheduler, call in main loop
 *
 * @param[out]  kernel      Kernel instance
 * @param[in]   get_tick    Function to get current tick (for time measurement)
 *
 * @return VOS_OK if task executed, VOS_ERR if no task ready
 */
vos_status_t vos_kernel_schedule(vos_kernel_t *kernel, vos_u32_t (*get_tick)(void));

/**
 * @brief Get task execution time
 *
 * @param[in]   kernel      Kernel instance
 * @param[in]   index       Task index
 * @param[out]  exec_time   Last execution time
 * @param[out]  max_exec_time Maximum execution time
 *
 * @return VOS_OK on success
 */
vos_status_t vos_kernel_get_exec_time(vos_kernel_t *kernel, vos_size_t index,
                                      vos_u32_t *exec_time, vos_u32_t *max_exec_time);

#endif /* VOS_KERNEL_H */
