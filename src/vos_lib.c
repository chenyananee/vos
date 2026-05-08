/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#include <string.h>
#include "vos_lib.h"

vos_status_t vos_lib_memcpy(void *dst, const void *src, vos_size_t len, vos_size_t max_len)
{
    if (dst == VOS_NULL || src == VOS_NULL)
    {
        return VOS_ERR;
    }

    if (len > max_len)
    {
        return VOS_ERR;
    }

    memcpy(dst, src, len);

    return VOS_OK;
}

vos_status_t vos_lib_memset(void *dst, vos_u8_t val, vos_size_t len, vos_size_t max_len)
{
    if (dst == VOS_NULL)
    {
        return VOS_ERR;
    }

    if (len > max_len)
    {
        return VOS_ERR;
    }

    memset(dst, val, len);

    return VOS_OK;
}

vos_status_t vos_lib_strlen(const char *str, vos_size_t max_len, vos_size_t *len)
{
    if (str == VOS_NULL || len == VOS_NULL)
    {
        return VOS_ERR;
    }

    *len = 0;
    while(str[*len] != '\0' && *len < max_len)
    {
        (*len)++;
    }


    if(*len >= max_len)
    {
        *len = 0;  
        return VOS_ERR;
    }

    return VOS_OK;
}

vos_status_t vos_lib_strcpy(char *dst, const char *src, vos_size_t dst_max_len)
{
    if (dst == VOS_NULL || src == VOS_NULL)
    {
        return VOS_ERR;
    }

    vos_size_t src_len;
    if (vos_lib_strlen(src, dst_max_len - 1, &src_len) == VOS_ERR)
    {
        return VOS_ERR; 
    }

    for (vos_size_t i = 0; i <= src_len && i < dst_max_len; i++)
    {
        dst[i] = src[i];
    }

    return VOS_OK;
}
