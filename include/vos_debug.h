/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_DEBUG_H
#define VOS_DEBUG_H

#include "vos_types.h"

typedef void (*vos_debug_write_t)(const vos_u8_t *data, vos_s32_t len);
typedef vos_u32_t (*vos_debug_tick_t)(void);

typedef enum
{
    VOS_LOG_NONE,
    VOS_LOG_DEBUG,
    VOS_LOG_INFO,
    VOS_LOG_WARN,
    VOS_LOG_ERROR
} vos_log_level_t;

typedef struct
{
    vos_debug_write_t write;
    vos_debug_tick_t get_sec;
    vos_debug_tick_t get_ms;
    vos_u8_t *buf;
    vos_s32_t buf_size;
} vos_debug_t;

/**
 * @brief Initialize debug module
 *
 * @param[out]  dbg         Debug instance
 * @param[in]   write       Low-level write function
 * @param[in]   get_sec     Get seconds callback, VOS_NULL to skip timestamp
 * @param[in]   get_ms      Get milliseconds callback, VOS_NULL to skip timestamp
 * @param[in]   buf         Work buffer
 * @param[in]   buf_size    Buffer size
 *
 * @return VOS_OK on success
 */
vos_status_t vos_debug_init(vos_debug_t *dbg, vos_debug_write_t write,
                            vos_debug_tick_t get_sec, vos_debug_tick_t get_ms,
                            vos_u8_t *buf, vos_s32_t buf_size);

void vos_debug_write(vos_debug_t *dbg, const vos_u8_t *data, vos_s32_t len);

void vos_debug_log(vos_debug_t *dbg, vos_log_level_t level, const char *tag, const char *fmt, ...);

#define VOS_LOG(dbg, fmt, ...)           vos_debug_log(dbg, VOS_LOG_NONE, VOS_NULL, fmt, ##__VA_ARGS__)
#define VOS_DEBUG(dbg, tag, fmt, ...)    vos_debug_log(dbg, VOS_LOG_DEBUG, tag, fmt, ##__VA_ARGS__)
#define VOS_INFO(dbg, tag, fmt, ...)     vos_debug_log(dbg, VOS_LOG_INFO, tag, fmt, ##__VA_ARGS__)
#define VOS_WARN(dbg, tag, fmt, ...)     vos_debug_log(dbg, VOS_LOG_WARN, tag, fmt, ##__VA_ARGS__)
#define VOS_ERROR(dbg, tag, fmt, ...)    vos_debug_log(dbg, VOS_LOG_ERROR, tag, fmt, ##__VA_ARGS__)

#endif /* VOS_DEBUG_H */
