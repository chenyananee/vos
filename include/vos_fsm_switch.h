/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_FSM_SWITCH_H
#define VOS_FSM_SWITCH_H

#include "vos_types.h"

typedef vos_u32_t (*vos_fsm_switch_handler_t)(void *context, vos_u32_t state, vos_u32_t event);

typedef struct
{
    vos_fsm_switch_handler_t handler;
    void *context;
    vos_u32_t state;
} vos_fsm_switch_t;

/**
 * @brief Initialize switch state machine
 *
 * @param[out]  fsm         FSM instance
 * @param[in]   handler     State handler function
 * @param[in]   context     User context data
 * @param[in]   init_state  Initial state value
 */
void vos_fsm_switch_init(vos_fsm_switch_t *fsm, vos_fsm_switch_handler_t handler,
                         void *context, vos_u32_t init_state);

/**
 * @brief Jump to next state by event
 *
 * @param[out]  fsm         FSM instance
 * @param[in]   event       Event to dispatch
 */
void vos_fsm_switch_jump(vos_fsm_switch_t *fsm, vos_u32_t event);

/**
 * @brief Get current state
 *
 * @param[in]   fsm         FSM instance
 *
 * @return Current state value
 */
vos_u32_t vos_fsm_switch_get_state(vos_fsm_switch_t *fsm);

/**
 * @brief Set current state directly
 *
 * @param[out]  fsm         FSM instance
 * @param[in]   state       New state value
 */
void vos_fsm_switch_set_state(vos_fsm_switch_t *fsm, vos_u32_t state);

#endif /* VOS_FSM_SWITCH_H */
