/*
 * Copyright (c) 2026 ChenYanan
 * SPDX-License-Identifier: MIT
 */

#ifndef VOS_H
#define VOS_H

#include "vos_types.h"

/* 用户可选自定义配置：在项目根目录创建 vos_cfg.h */
#if __has_include("vos_cfg.h")
    #include "vos_cfg.h"
#endif

#include "vos_lib.h"
#include "vos_ringbuf.h"
#include "vos_list.h"
#include "vos_kernel.h"
#include "vos_event.h"
#include "vos_fsm_switch.h"
#include "vos_fsm_cb.h"
#include "vos_debug.h"
#include "vos_soft_time.h"

#endif /* VOS_H */
