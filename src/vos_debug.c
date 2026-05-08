/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#include <stdio.h>
#include <stdarg.h>
#include "vos_lib.h"
#include "vos_debug.h"

static const char* s_level_str[] = {"", "DEBUG", "INFO", "WARN", "ERROR"};
static const char* s_level_color[] = {"", "\033[34m", "\033[32m", "\033[33m", "\033[31m"};
static const char* s_reset = "\033[0m";

vos_status_t vos_debug_init(vos_debug_t *dbg, vos_debug_write_t write,
                            vos_debug_tick_t get_sec, vos_debug_tick_t get_ms,
                            vos_u8_t *buf, vos_s32_t buf_size)
{
    if (dbg == VOS_NULL || write == VOS_NULL || buf == VOS_NULL || buf_size < 1)
    {
        return VOS_ERR;
    }

    dbg->write = write;
    dbg->get_sec = get_sec;
    dbg->get_ms = get_ms;
    dbg->buf = buf;
    dbg->buf_size = buf_size;

    return VOS_OK;
}

void vos_debug_write(vos_debug_t *dbg, const vos_u8_t *data, vos_s32_t len)
{
    if (dbg == VOS_NULL || dbg->write == VOS_NULL || data == VOS_NULL || len <= 0)
    {
        return;
    }

    dbg->write(data, len);
}

void vos_debug_log(vos_debug_t *dbg, vos_log_level_t level, const char *tag, const char *fmt, ...)
{
    va_list args;
    vos_s32_t offset = 0;
    vos_s32_t len;
    vos_s32_t has_color = 0;

    if (dbg == VOS_NULL || dbg->write == VOS_NULL || fmt == VOS_NULL)
    {
        return;
    }


    if (level != VOS_LOG_NONE)
    {
        has_color = 1;
        len = snprintf((char *)dbg->buf + offset, (size_t)(dbg->buf_size - offset),
                       "%s[%s]", s_level_color[level], s_level_str[level]);
        if (len > 0 && (offset + len) < dbg->buf_size)
        {
            offset += len;
        }
    }

    if (dbg->get_sec != VOS_NULL && dbg->get_ms != VOS_NULL)
    {
        len = snprintf((char *)dbg->buf, (size_t)dbg->buf_size, "[%u.%03u]",
                       dbg->get_sec(), dbg->get_ms());
        if (len > 0 && len < dbg->buf_size)
        {
            offset += len;
        }
    }

    if (tag != VOS_NULL)
    {
        len = snprintf((char *)dbg->buf + offset, (size_t)(dbg->buf_size - offset),
                       "[%s]", tag);
        if (len > 0 && (offset + len) < dbg->buf_size)
        {
            offset += len;
        }
    }

    if (offset > 0)
    {
        len = snprintf((char *)dbg->buf + offset, (size_t)(dbg->buf_size - offset), " ");
        if (len > 0 && (offset + len) < dbg->buf_size)
        {
            offset += len;
        }
    }

    va_start(args, fmt);
    len = vsnprintf((char *)dbg->buf + offset, (size_t)(dbg->buf_size - offset), fmt, args);
    va_end(args);

    if (len > 0)
    {
        offset += len;
    }

    if (has_color && (offset + 4) <= dbg->buf_size)
    {
        vos_lib_memcpy(dbg->buf + offset, s_reset, 4, (vos_size_t)(dbg->buf_size - offset));
        offset += 4;
    }

    if ((offset + 2) <= dbg->buf_size)
    {
        dbg->buf[offset++] = '\r';
        dbg->buf[offset++] = '\n';
    }

    if (offset > dbg->buf_size)
    {
        offset = dbg->buf_size;
    }

    if (offset > 0)
    {
        dbg->write(dbg->buf, offset);
    }
}
