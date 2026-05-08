/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#include <string.h>
#include "vos_ringbuf.h"

vos_status_t vos_ringbuf_init(vos_ringbuf_t *rb, vos_u8_t *buf, vos_size_t size, vos_size_t cell_size)
{
    if (rb == VOS_NULL || buf == VOS_NULL || size == 0 || cell_size == 0)
    {
        return VOS_ERR;
    }

    rb->buf = buf;
    rb->size = size;
    rb->cell_size = cell_size;
    rb->head = 0;
    rb->tail = 0;

    return VOS_OK;
}

static vos_size_t vos_ringbuf_used(vos_ringbuf_t *rb)
{
    if (rb->head >= rb->tail)
    {
        return rb->head - rb->tail;
    }

    return rb->size - (rb->tail - rb->head);
}

static vos_size_t vos_ringbuf_free(vos_ringbuf_t *rb)
{
    return rb->size - 1 - vos_ringbuf_used(rb);
}

vos_status_t vos_ringbuf_write(vos_ringbuf_t *rb, const void *data, vos_size_t len, vos_size_t max_len)
{
    vos_size_t i;
    const vos_u8_t *src;

    if (rb == VOS_NULL || data == VOS_NULL)
    {
        return VOS_ERR;
    }

    if (len > max_len)
    {
        return VOS_ERR;
    }

    if (len > vos_ringbuf_free(rb))
    {
        return VOS_ERR;
    }

    src = (const vos_u8_t *)data;

    for (i = 0; i < len; i++)
    {
        memcpy(&rb->buf[rb->head * rb->cell_size], &src[i * rb->cell_size], rb->cell_size);
        rb->head = (rb->head + 1) % rb->size;
    }

    return VOS_OK;
}

vos_status_t vos_ringbuf_read(vos_ringbuf_t *rb, void *data, vos_size_t len, vos_size_t max_len)
{
    vos_size_t i;
    vos_u8_t *dst;

    if (rb == VOS_NULL || data == VOS_NULL)
    {
        return VOS_ERR;
    }

    if (len > max_len)
    {
        return VOS_ERR;
    }

    if (len > vos_ringbuf_used(rb))
    {
        return VOS_ERR;
    }

    dst = (vos_u8_t *)data;

    for (i = 0; i < len; i++)
    {
        memcpy(&dst[i * rb->cell_size], &rb->buf[rb->tail * rb->cell_size], rb->cell_size);
        rb->tail = (rb->tail + 1) % rb->size;
    }

    return VOS_OK;
}
