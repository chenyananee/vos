# vos

轻量级嵌入式裸机任务调度框架，提供协作式时间片调度，降低模块耦合，提高 CPU 利用率。使用时只需包含 `vos.h`。

## 内核介绍

vos 不是 RTOS，无需上下文切换和抢占式调度。通过周期性调用 `vos_kernel_tick` 驱动任务调度，每个任务独立运行在自己的时间片内。

**调度机制：**

- 协作式调度：任务主动让出 CPU，无抢占
- 灵活 tick：`vos_kernel_tick` 支持传入增量 delta，适配任意定时器周期
- 耗时监测：自动记录任务执行时间 `exec_time` 和历史最大值 `max_exec_time`

**时间片补偿：**

- 核心公式：`diff = elapsed - period + compensate`
- 任务延迟执行后，`compensate` 累积偏差
- 下次调度自动提前，确保任务整体频率稳定
- 避免因单次延迟导致周期漂移

**状态机模块：**

- `vos_fsm_switch`：switch/case 嵌套模式，单一 handler 函数
- `vos_fsm_cb`：回调表驱动，每个状态独立 entry/exit/poll 回调
- 两者均使用 `_jump` 后缀进行状态迁移

**日志模块：**

- 支持 DEBUG/INFO/WARN/ERROR 四级日志，自动 ANSI 着色
- 时间戳格式 `秒.毫秒`，通过用户传入的 `get_sec`/`get_ms` 回调获取（传入 `VOS_NULL` 可禁用时间戳）
- 底层单次 write，日志末尾自动换行

## 移植方法

### Makefile 方式

```bash
# 构建静态库
make

# 自定义编译器
make CC=arm-none-eabi-gcc AR=arm-none-eabi-ar

# 清理
make clean

# 安装
make install DESTDIR=/your/path
```

### CMake 方式

```bash
# 构建静态库
cmake -B build
cmake --build build

# 安装
cmake --install build --prefix /usr/local
```

在项目中使用：

```cmake
add_subdirectory(vos)
target_link_libraries(your_app PRIVATE vos)
```

### 手动集成

1. 将 `include/` 和 `src/` 加入工程
2. 设置头文件路径指向 `include/`
3. 如需自定义配置可在项目根目录创建 `vos_cfg.h`：

```c
// vos_cfg.h
#ifndef VOS_CFG_H
#define VOS_CFG_H

// 用户可以在这里添加自定义配置宏

#endif
```

4. 在定时器中断中调用 `vos_kernel_tick`

## 配置详解

框架采用**零配置宏**设计，所有参数通过初始化时的缓冲区大小和回调函数传递。

框架支持可选的 `vos_cfg.h` 文件，用于定义项目特定的配置宏。当前框架本身不依赖任何配置宏，用户可根据需要自定义：

```c
// vos_cfg.h（可选）
#ifndef VOS_CFG_H
#define VOS_CFG_H

// 用户自定义宏示例
// #define MY_PROJECT_CONFIG  1

#endif
```

## 模块列表


| 模块             | 文件                                | 说明               |
| ---------------- | ----------------------------------- | ------------------ |
| `vos_types`      | vos_types.h                         | 基础类型定义       |
| `vos_lib`        | vos_lib.h / vos_lib.c               | 内存操作库         |
| `vos_ringbuf`    | vos_ringbuf.h / vos_ringbuf.c       | 环形缓冲区         |
| `vos_event`      | vos_event.h / vos_event.c           | 消息事件队列       |
| `vos_list`       | vos_list.h / vos_list.c             | 侵入式双向链表     |
| `vos_kernel`     | vos_kernel.h / vos_kernel.c         | 任务调度内核       |
| `vos_fsm_switch` | vos_fsm_switch.h / vos_fsm_switch.c | switch/case 状态机 |
| `vos_fsm_cb`     | vos_fsm_cb.h / vos_fsm_cb.h         | 回调式状态机       |
| `vos_debug`      | vos_debug.h / vos_debug.c           | 日志调试模块       |
| `vos_soft_time`  | vos_soft_time.h / vos_soft_time.c   | 软件定时器         |

**注意：** CLI 模块已从本框架移除，如需 CLI 功能请使用 独立仓库 中的 CLI 库。

## 示例

[example](docs/example.md)

## CLI 模块

CLI 模块已从 vos 框架中移除。如需 CLI 功能，请使用外部库：

- **embed-lib CLI**: https://github.com/chenyananee/elib-cli

该库提供独立的 CLI 实现，可与 vos 框架配合使用。
