# vos Example

## 目录

- [vos_lib](#vos_lib) - 内存操作库
- [vos_ringbuf](#vos_ringbuf) - 环形缓冲区
- [vos_event](#vos_event) - 消息事件队列
- [vos_list](#vos_list) - 侵入式双向链表
- [vos_kernel](#vos_kernel) - 任务调度内核
- [vos_fsm_switch](#vos_fsm_switch) - switch/case 状态机
- [vos_fsm_cb](#vos_fsm_cb) - 回调式状态机
- [vos_debug](#vos_debug) - 日志调试模块
- [vos_soft_time](#vos_soft_time) - 软件定时器

---

## vos_lib

### vos_lib_memcpy

```c
vos_u8_t src[64] = {0};
vos_u8_t dst[64] = {0};

// 拷贝10字节，最大允许32字节
if (vos_lib_memcpy(dst, src, 10, 32) == VOS_OK)
{
    // success
}
```

### vos_lib_memset

```c
vos_u8_t buf[128];

// 清零128字节，最大允许256字节
if (vos_lib_memset(buf, 0, 128, 256) == VOS_OK)
{
    // success
}
```

## vos_ringbuf

```c
typedef struct
{
    vos_u32_t id;
    vos_u8_t data[8];
} my_msg_t;

vos_u8_t buf[16 * sizeof(my_msg_t)];
vos_ringbuf_t rb;

vos_ringbuf_init(&rb, buf, 16, sizeof(my_msg_t));

// 写入1条消息，最大允许写入8条
my_msg_t tx = {0x01, {0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88}};
vos_ringbuf_write(&rb, &tx, 1, 8);

// 读取1条消息
my_msg_t rx;
vos_ringbuf_read(&rb, &rx, 1, 8);
```

## vos_event

```c
#include "vos.h"

typedef enum
{
    EVT_KEY_PRESS,
    EVT_DATA_READY
} my_event_e;

// 数据大小在初始化时决定
#define EVT_DATA_SIZE 8

vos_u8_t queue_buf[16 * (sizeof(vos_u32_t) + EVT_DATA_SIZE)];
vos_event_t evt;

vos_event_init(&evt, queue_buf, 16, EVT_DATA_SIZE);

// 投递事件（无数据）
vos_event_post(&evt, EVT_KEY_PRESS, VOS_NULL);

// 投递带数据的事件
vos_u32_t val = 123;
vos_event_post(&evt, EVT_DATA_READY, &val);

// 获取事件
void main_loop(void)
{
    vos_u32_t id;
    vos_u8_t data[EVT_DATA_SIZE];

    while (1)
    {
        if (vos_event_get(&evt, &id, data) == VOS_OK)
        {
            switch (id)
            {
                case EVT_KEY_PRESS:
                    break;
                case EVT_DATA_READY:
                    break;
                default:
                    break;
            }
        }
    }
}

// 查询待处理事件数
vos_size_t cnt = vos_event_count(&evt);
```

## vos_list

```c
typedef struct
{
    vos_u8_t id;
    vos_u8_t val;
    vos_list_node_t node;
} my_item_t;

vos_list_t list;
vos_list_init(&list);

my_item_t item1 = {1, 0x11};
my_item_t item2 = {2, 0x22};
my_item_t item3 = {3, 0x33};

// 插入尾部
vos_list_insert_tail(&list, &item1.node);
vos_list_insert_tail(&list, &item2.node);

// 插入头部
vos_list_insert_head(&list, &item3.node);

// 遍历
vos_list_node_t *n;
vos_list_foreach(&list, n)
{
    my_item_t *p = vos_list_entry(n, my_item_t, node);
    // p->id, p->val
}

// 移除
vos_list_remove(&list, &item2.node);

// 获取数量
vos_size_t cnt = vos_list_count(&list);  // cnt = 2
```

## vos_kernel

```c
#include "vos.h"

// 任务函数
void task_led(void)
{
    // LED闪烁
}

void task_uart(void)
{
    // UART处理
}

// 获取系统tick（用户提供）
vos_u32_t sys_get_tick(void)
{
    return systick_count;
}

// 定时器中断（1ms周期）
void TIMER_IRQHandler(void)
{
    // 1ms定时器，每次传入1
    vos_kernel_tick(&s_kernel, 1);
}

// 定时器中断（10ms周期）
void TIMER_IRQHandler(void)
{
    // 10ms定时器，每次传入10
    vos_kernel_tick(&s_kernel, 10);
}

// 主函数
int main(void)
{
    vos_task_t tasks[4];
    vos_kernel_init(&s_kernel, tasks, 4);

    // 注册任务：LED每100ms执行，UART每10ms执行
    vos_kernel_register(&s_kernel, task_led, 100);
    vos_kernel_register(&s_kernel, task_uart, 10);

    while (1)
    {
        vos_kernel_schedule(&s_kernel, sys_get_tick);
    }
}

// 查询任务耗时
void monitor_task(void)
{
    vos_u32_t exec_time;
    vos_u32_t max_exec_time;

    vos_kernel_get_exec_time(&s_kernel, 0, &exec_time, &max_exec_time);
    // exec_time: 上次执行耗时
    // max_exec_time: 历史最大耗时
}
```

## vos_fsm_switch

```c
// 定义状态和事件
typedef enum
{
    STATE_IDLE,
    STATE_RUN,
    STATE_STOP
} my_state_e;

typedef enum
{
    EVT_START,
    EVT_STOP,
    EVT_TICK
} my_event_e;

typedef struct
{
    vos_u32_t count;
} my_ctx_t;

// 状态处理函数（switch/case模式）
vos_u32_t my_handler(void *context, vos_u32_t state, vos_u32_t event)
{
    my_ctx_t *ctx = (my_ctx_t *)context;

    switch (state)
    {
        case STATE_IDLE:
            switch (event)
            {
                case EVT_START:
                    ctx->count = 0;
                    return STATE_RUN;
                default:
                    break;
            }
            break;

        case STATE_RUN:
            switch (event)
            {
                case EVT_TICK:
                    ctx->count++;
                    return STATE_RUN;
                case EVT_STOP:
                    return STATE_STOP;
                default:
                    break;
            }
            break;

        case STATE_STOP:
            switch (event)
            {
                case EVT_START:
                    return STATE_IDLE;
                default:
                    break;
            }
            break;

        default:
            break;
    }

    return state;
}

// 使用
my_ctx_t ctx;
vos_fsm_switch_t fsm;

vos_fsm_switch_init(&fsm, my_handler, &ctx, STATE_IDLE);

vos_fsm_switch_jump(&fsm, EVT_START);  // IDLE -> RUN
vos_fsm_switch_jump(&fsm, EVT_TICK);   // RUN -> RUN, count++
vos_fsm_switch_jump(&fsm, EVT_STOP);   // RUN -> STOP

vos_u32_t cur = vos_fsm_switch_get_state(&fsm);  // STATE_STOP
```

## vos_fsm_cb

```c
// 定义状态
typedef enum
{
    STATE_IDLE,
    STATE_RUN,
    STATE_STOP
} my_state_e;

typedef struct
{
    vos_u32_t count;
} my_ctx_t;

// IDLE状态回调
void idle_entry(void *context)
{
    // 进入IDLE的初始化
}

void idle_exit(void *context)
{
    // 离开IDLE的清理
}

void idle_poll(void *context)
{
    // IDLE状态的周期处理
}

// RUN状态回调
void run_entry(void *context)
{
    my_ctx_t *ctx = (my_ctx_t *)context;
    ctx->count = 0;
}

void run_exit(void *context)
{
    // 离开RUN的清理
}

void run_poll(void *context)
{
    my_ctx_t *ctx = (my_ctx_t *)context;
    ctx->count++;
}

// 状态表：每个状态有entry、exit、poll三个回调
my_ctx_t ctx;
vos_fsm_cb_state_t states[] =
{
    {STATE_IDLE, idle_entry, idle_exit, idle_poll},
    {STATE_RUN,  run_entry,  run_exit,  run_poll},
    {STATE_STOP, VOS_NULL,   VOS_NULL,  VOS_NULL}
};

vos_fsm_cb_t fsm;
vos_fsm_cb_init(&fsm, states, 3, &ctx, STATE_IDLE);

// 状态切换：自动调用exit和entry
vos_fsm_cb_jump(&fsm, STATE_RUN);   // idle_exit -> run_entry
vos_fsm_cb_poll(&fsm);                     // run_poll, count++
vos_fsm_cb_poll(&fsm);                     // run_poll, count++
vos_fsm_cb_jump(&fsm, STATE_STOP);  // run_exit

vos_u32_t cur = vos_fsm_cb_get_state(&fsm);  // STATE_STOP
```

## vos_debug

```c
#include "vos.h"

// 底层写入函数
void my_write(const vos_u8_t *data, vos_s32_t len)
{
    vos_s32_t i;
    for (i = 0; i < len; i++)
    {
        putchar(data[i]);
    }
}

// 时间戳回调（用户提供）
extern vos_u32_t systick_sec;
extern vos_u32_t systick_ms;

vos_u32_t get_sec(void) { return systick_sec; }
vos_u32_t get_ms(void)  { return systick_ms; }

// 用户提供缓冲区（至少32字节）
vos_u8_t dbg_buf[128];
vos_debug_t dbg;

// 初始化：write + get_sec + get_ms + buf
vos_debug_init(&dbg, my_write, get_sec, get_ms, dbg_buf, sizeof(dbg_buf));

// 不带时间戳的初始化
vos_debug_init(&dbg, my_write, VOS_NULL, VOS_NULL, dbg_buf, sizeof(dbg_buf));

// 输出原始数据
vos_u8_t buf[] = {0x01, 0x02, 0x03};
vos_debug_write(&dbg, buf, 3);

// 无等级无tag
VOS_LOG(&dbg, "hello %d", 123);
// 输出: [0] hello 123\r\n

// 带等级和tag，自动着色和换行
VOS_DEBUG(&dbg, "APP", "value = %d", 123);   // [12345]\033[34m[DEBUG]\033[0m[APP] value = 123\r\n
VOS_INFO(&dbg, "APP", "started");             // [12346]\033[32m[INFO]\033[0m[APP] started\r\n
VOS_WARN(&dbg, "APP", "temp = %d", 80);      // [12347]\033[33m[WARN]\033[0m[APP] temp = 80\r\n
VOS_ERROR(&dbg, "APP", "timeout %dms", 1000); // [12348]\033[31m[ERROR]\033[0m[APP] timeout 1000ms\r\n
```

## vos_soft_time

```c
#include "vos.h"

// 定时器回调函数
void my_timer_callback(void *context)
{
    vos_u32_t *counter = (vos_u32_t *)context;
    (*counter)++;
    printf("Timer triggered! Counter: %u\n", *counter);
}

// 定时器管理器和定时器数组
vos_soft_time_t timer_mgr;
vos_timer_t timers[4];
vos_u32_t counter = 0;

// 定时器中断（1ms周期）
void TIMER_IRQHandler(void)
{
    // 1ms定时器，每次传入1
    vos_soft_time_tick(&timer_mgr, 1);
}

// 主函数
int main(void)
{
    vos_s32_t timer_id;

    // 初始化定时器管理器
    vos_soft_time_init(&timer_mgr, timers, 4);

    // 创建周期性定时器，100ms触发一次
    timer_id = vos_timer_create(&timer_mgr, my_timer_callback,
                                &counter, 100, VOS_TIMER_PERIODIC);

    // 启动定时器
    vos_timer_start(&timer_mgr, timer_id);

    // 创建单次定时器，1000ms后触发
    vos_s32_t once_timer = vos_timer_create(&timer_mgr, my_timer_callback,
                                            &counter, 1000, VOS_TIMER_ONCE);
    vos_timer_start(&timer_mgr, once_timer);

    while (1)
    {
        // 主循环
    }
}

// 停止定时器
void stop_timer(void)
{
    vos_timer_stop(&timer_mgr, 0);
}

// 重置定时器
void reset_timer(void)
{
    vos_timer_reset(&timer_mgr, 0);
}

// 删除定时器
void delete_timer(void)
{
    vos_timer_delete(&timer_mgr, 0);
}

// 获取定时器状态
void check_timer_state(void)
{
    vos_timer_state_t state = vos_timer_get_state(&timer_mgr, 0);
    // state: VOS_TIMER_IDLE, VOS_TIMER_RUNNING, VOS_TIMER_STOPPED
}
```
