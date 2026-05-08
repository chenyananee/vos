/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_EVENT_H
#define VOS_EVENT_H

#include "vos_types.h"

typedef struct
{
    vos_u8_t *buf;
    vos_size_t capacity;
    vos_size_t data_size;
    vos_size_t stride;
    vos_size_t head;
    vos_size_t tail;
} vos_event_t;

/**
 * @brief Initialize event queue
 *
 * @param[out]  evt         Event instance
 * @param[in]   buf         Queue buffer (capacity * (4 + data_size) bytes)
 * @param[in]   capacity    Maximum event count
 * @param[in]   data_size   Data size per event in bytes
 *
 * @return VOS_OK on success
 */
vos_status_t vos_event_init(vos_event_t *evt, vos_u8_t *buf,
                            vos_size_t capacity, vos_size_t data_size);

/**
 * @brief Post event to queue
 *
 * @param[out]  evt         Event instance
 * @param[in]   id          Event ID
 * @param[in]   data        Optional data to copy, VOS_NULL if none
 *
 * @return VOS_OK on success, VOS_ERR if queue full
 */
vos_status_t vos_event_post(vos_event_t *evt, vos_u32_t id, const void *data);

/**
 * @brief Get event from queue
 *
 * @param[out]  evt         Event instance
 * @param[out]  id          Output event ID
 * @param[out]  data        Output data buffer, VOS_NULL if not needed
 *
 * @return VOS_OK on success, VOS_ERR if queue empty
 */
vos_status_t vos_event_get(vos_event_t *evt, vos_u32_t *id, void *data);

/**
 * @brief Get pending event count
 *
 * @param[in]   evt         Event instance
 *
 * @return Number of pending events
 */
vos_size_t vos_event_count(vos_event_t *evt);

#endif /* VOS_EVENT_H */
