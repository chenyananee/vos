/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_SOFT_TIME_H
#define VOS_SOFT_TIME_H

#include "vos_types.h"

typedef void (*vos_timer_cb_t)(void *ctx);

typedef enum
{
    VOS_TIMER_IDLE = 0,
    VOS_TIMER_RUNNING,
    VOS_TIMER_STOPPED
} vos_timer_state_t;

typedef enum
{
    VOS_TIMER_ONCE = 0,
    VOS_TIMER_PERIODIC
} vos_timer_mode_t;

typedef struct
{
    vos_timer_cb_t callback;
    void *context;
    vos_u32_t timeout;
    vos_u32_t elapsed;
    vos_timer_mode_t mode;
    vos_timer_state_t state;
} vos_timer_t;

typedef struct
{
    vos_timer_t *timers;
    vos_size_t max_timers;
    vos_size_t timer_count;
} vos_soft_time_t;

/**
 * @brief Initialize software timer manager
 *
 * @param[out]  mgr         Timer manager instance
 * @param[in]   timers      Timer array buffer
 * @param[in]   max_timers  Maximum timer count
 *
 * @return VOS_OK on success
 */
vos_status_t vos_soft_time_init(vos_soft_time_t *mgr, vos_timer_t *timers, vos_size_t max_timers);

/**
 * @brief Create a timer
 *
 * @param[out]  mgr         Timer manager instance
 * @param[in]   callback    Callback function
 * @param[in]   context     User context for callback
 * @param[in]   timeout     Timeout in ticks
 * @param[in]   mode        Timer mode (once or periodic)
 *
 * @return Timer index on success, VOS_ERR on failure
 */
vos_s32_t vos_timer_create(vos_soft_time_t *mgr, vos_timer_cb_t callback,
                           void *context, vos_u32_t timeout, vos_timer_mode_t mode);

/**
 * @brief Start a timer
 *
 * @param[out]  mgr         Timer manager instance
 * @param[in]   index       Timer index
 *
 * @return VOS_OK on success
 */
vos_status_t vos_timer_start(vos_soft_time_t *mgr, vos_size_t index);

/**
 * @brief Stop a timer
 *
 * @param[out]  mgr         Timer manager instance
 * @param[in]   index       Timer index
 *
 * @return VOS_OK on success
 */
vos_status_t vos_timer_stop(vos_soft_time_t *mgr, vos_size_t index);

/**
 * @brief Reset a timer (restart from zero)
 *
 * @param[out]  mgr         Timer manager instance
 * @param[in]   index       Timer index
 *
 * @return VOS_OK on success
 */
vos_status_t vos_timer_reset(vos_soft_time_t *mgr, vos_size_t index);

/**
 * @brief Delete a timer
 *
 * @param[out]  mgr         Timer manager instance
 * @param[in]   index       Timer index
 *
 * @return VOS_OK on success
 */
vos_status_t vos_timer_delete(vos_soft_time_t *mgr, vos_size_t index);

/**
 * @brief Tick handler for software timers
 *
 * @param[out]  mgr         Timer manager instance
 * @param[in]   delta       Ticks elapsed since last call
 */
void vos_soft_time_tick(vos_soft_time_t *mgr, vos_u32_t delta);

/**
 * @brief Get timer state
 *
 * @param[in]   mgr         Timer manager instance
 * @param[in]   index       Timer index
 *
 * @return Timer state
 */
vos_timer_state_t vos_timer_get_state(vos_soft_time_t *mgr, vos_size_t index);

#endif /* VOS_SOFT_TIME_H */