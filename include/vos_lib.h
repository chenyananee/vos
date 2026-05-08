/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_LIB_H
#define VOS_LIB_H

#include "vos_types.h"

/**
 * @brief Memory copy with maximum length limit
 *
 * @param[out]  dst         Destination buffer
 * @param[in]   src         Source buffer
 * @param[in]   len         Number of bytes to copy
 * @param[in]   max_len     Maximum allowed copy length
 *
 * @return VOS_OK on success, VOS_ERR if len exceeds max_len
 */
vos_status_t vos_lib_memcpy(void *dst, const void *src, vos_size_t len, vos_size_t max_len);

/**
 * @brief Memory set with maximum length limit
 *
 * @param[out]  dst         Destination buffer
 * @param[in]   val         Value to set
 * @param[in]   len         Number of bytes to set
 * @param[in]   max_len     Maximum allowed length
 *
 * @return VOS_OK on success, VOS_ERR if len exceeds max_len
 */
vos_status_t vos_lib_memset(void *dst, vos_u8_t val, vos_size_t len, vos_size_t max_len);

/**
 * @brief Calculate string length with maximum length limit
 *
 * @param[in]   str         String to calculate length for
 * @param[in]   max_len     Maximum allowed string length
 * @param[out]  len         Calculated length
 *
 * @return VOS_OK on success, VOS_ERR if str is NULL or exceeds max_len
 */
vos_status_t vos_lib_strlen(const char *str, vos_size_t max_len, vos_size_t *len);

/**
 * @brief Safe string copy with maximum length limit
 *
 * @param[out]  dst         Destination buffer
 * @param[in]   src         Source buffer
 * @param[in]   dst_max_len Size of destination buffer
 *
 * @return VOS_OK on success, VOS_ERR if dst/src is NULL or src is longer than dst_max_len-1
 */
vos_status_t vos_lib_strcpy(char *dst, const char *src, vos_size_t dst_max_len);

#endif /* VOS_LIB_H */
