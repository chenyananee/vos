/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_TYPES_H
#define VOS_TYPES_H

typedef unsigned char   vos_u8_t;
typedef signed char     vos_s8_t;
typedef unsigned short  vos_u16_t;
typedef signed short    vos_s16_t;
typedef unsigned int    vos_u32_t;
typedef signed int      vos_s32_t;
typedef unsigned long long  vos_u64_t;
typedef signed long long    vos_s64_t;
typedef vos_u32_t       vos_size_t;

typedef enum
{
    VOS_OK  = 0,
    VOS_ERR = -1
} vos_status_t;

typedef enum {
    vos_false = 0,
    vos_true = 1
} vos_bool_t;

#define VOS_NULL        ((void *)0)

#endif /* VOS_TYPES_H */
