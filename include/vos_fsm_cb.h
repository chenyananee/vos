/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_FSM_CB_H
#define VOS_FSM_CB_H

#include "vos_types.h"

typedef void (*vos_fsm_cb_action_t)(void *context);

typedef struct
{
    vos_u32_t state;
    vos_fsm_cb_action_t entry;
    vos_fsm_cb_action_t exit;
    vos_fsm_cb_action_t poll;
} vos_fsm_cb_state_t;

typedef struct
{
    vos_fsm_cb_state_t *states;
    void *context;
    vos_u32_t current;
    vos_u32_t count;
} vos_fsm_cb_t;

/**
 * @brief Initialize callback state machine
 *
 * @param[out]  fsm         FSM instance
 * @param[in]   states      State table array
 * @param[in]   count       State count
 * @param[in]   context     User context data
 * @param[in]   init_state  Initial state value
 *
 * @return VOS_OK on success
 */
vos_status_t vos_fsm_cb_init(vos_fsm_cb_t *fsm, vos_fsm_cb_state_t *states,
                             vos_u32_t count, void *context, vos_u32_t init_state);

/**
 * @brief Jump to new state (calls exit and entry callbacks)
 *
 * @param[out]  fsm         FSM instance
 * @param[in]   next        Target state value
 *
 * @return VOS_OK on success, VOS_ERR if state not found
 */
vos_status_t vos_fsm_cb_jump(vos_fsm_cb_t *fsm, vos_u32_t next);

/**
 * @brief Call poll callback of current state
 *
 * @param[out]  fsm         FSM instance
 *
 * @return VOS_OK on success, VOS_ERR if state not found
 */
vos_status_t vos_fsm_cb_poll(vos_fsm_cb_t *fsm);

/**
 * @brief Get current state
 *
 * @param[in]   fsm         FSM instance
 *
 * @return Current state value
 */
vos_u32_t vos_fsm_cb_get_state(vos_fsm_cb_t *fsm);

/**
 * @brief Set current state directly (no callbacks)
 *
 * @param[out]  fsm         FSM instance
 * @param[in]   state       New state value
 */
void vos_fsm_cb_set_state(vos_fsm_cb_t *fsm, vos_u32_t state);

#endif /* VOS_FSM_CB_H */
