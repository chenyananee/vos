/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#include "vos_event.h"
#include "vos_lib.h"

vos_status_t vos_event_init(vos_event_t *evt, vos_u8_t *buf,
                            vos_size_t capacity, vos_size_t data_size)
{
    if (evt == VOS_NULL || buf == VOS_NULL || capacity == 0)
    {
        return VOS_ERR;
    }

    evt->buf = buf;
    evt->capacity = capacity;
    evt->data_size = data_size;
    evt->stride = sizeof(vos_u32_t) + data_size;
    evt->head = 0;
    evt->tail = 0;

    return VOS_OK;
}

vos_status_t vos_event_post(vos_event_t *evt, vos_u32_t id, const void *data)
{
    vos_size_t next;
    vos_u8_t *slot;

    if (evt == VOS_NULL)
    {
        return VOS_ERR;
    }

    next = (evt->head + 1) % evt->capacity;

    if (next == evt->tail)
    {
        return VOS_ERR;
    }

    slot = evt->buf + evt->head * evt->stride;
    *(vos_u32_t *)slot = id;

    if (data != VOS_NULL && evt->data_size > 0)
    {
        vos_lib_memcpy(slot + sizeof(vos_u32_t), data, evt->data_size, evt->data_size);
    }

    evt->head = next;

    return VOS_OK;
}

vos_status_t vos_event_get(vos_event_t *evt, vos_u32_t *id, void *data)
{
    vos_u8_t *slot;

    if (evt == VOS_NULL || id == VOS_NULL)
    {
        return VOS_ERR;
    }

    if (evt->tail == evt->head)
    {
        return VOS_ERR;
    }

    slot = evt->buf + evt->tail * evt->stride;
    *id = *(vos_u32_t *)slot;

    if (data != VOS_NULL && evt->data_size > 0)
    {
        vos_lib_memcpy(data, slot + sizeof(vos_u32_t), evt->data_size, evt->data_size);
    }

    evt->tail = (evt->tail + 1) % evt->capacity;

    return VOS_OK;
}

vos_size_t vos_event_count(vos_event_t *evt)
{
    if (evt == VOS_NULL)
    {
        return 0;
    }

    if (evt->head >= evt->tail)
    {
        return evt->head - evt->tail;
    }

    return evt->capacity - (evt->tail - evt->head);
}
