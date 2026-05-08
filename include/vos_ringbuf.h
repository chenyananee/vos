/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_RINGBUF_H
#define VOS_RINGBUF_H

#include "vos_types.h"

typedef struct
{
    vos_u8_t *buf;
    vos_size_t size;
    vos_size_t cell_size;
    vos_size_t head;
    vos_size_t tail;
} vos_ringbuf_t;

/**
 * @brief Initialize ring buffer
 *
 * @param[out]  rb          Ring buffer instance
 * @param[in]   buf         Buffer memory
 * @param[in]   size        Buffer capacity in cells
 * @param[in]   cell_size   Size of each cell in bytes
 *
 * @return VOS_OK on success
 */
vos_status_t vos_ringbuf_init(vos_ringbuf_t *rb, vos_u8_t *buf, vos_size_t size, vos_size_t cell_size);

/**
 * @brief Write data to ring buffer
 *
 * @param[out]  rb          Ring buffer instance
 * @param[in]   data        Data to write
 * @param[in]   len         Number of cells to write
 * @param[in]   max_len     Maximum allowed cells to write
 *
 * @return VOS_OK on success, VOS_ERR if len exceeds max_len or buffer full
 */
vos_status_t vos_ringbuf_write(vos_ringbuf_t *rb, const void *data, vos_size_t len, vos_size_t max_len);

/**
 * @brief Read data from ring buffer
 *
 * @param[out]  rb          Ring buffer instance
 * @param[out]  data        Buffer to store read data
 * @param[in]   len         Number of cells to read
 * @param[in]   max_len     Maximum allowed cells to read
 *
 * @return VOS_OK on success, VOS_ERR if len exceeds max_len or insufficient data
 */
vos_status_t vos_ringbuf_read(vos_ringbuf_t *rb, void *data, vos_size_t len, vos_size_t max_len);

#endif /* VOS_RINGBUF_H */
