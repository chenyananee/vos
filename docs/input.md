# Prj: vos

## 概述
    vos(virtual operation system)精简尺寸专为嵌入式裸机系统开发提供模拟基于时间片任务调度，降低模块间耦合，提高CPU利用率，结构化编程设计。
使用时只需包含vos.h
## 架构
    vos_kernel: vos的内核功能
    vos_lib: 常用功能的操作库
    vos_event: 消息事件
    vos_list: 链表模块
    vos_debug: 日志模块
## 编码规范
    1.重定义unsigned char为vos_u8_t等，为不同位宽mcu提供支持
    2.类型名采用vos_**_t的风格
    3.宏名全大写
    4.全局变量风格sDataMgr
    5.功能函数vos_fun风格
    6.allman风格缩进，tab = 4 spaces


## readme顺序规范
    1.内核介绍
    2.移植方法
    3.配置详解
    4.模块列表
    5.example链接