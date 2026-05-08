cmake_minimum_required(VERSION 3.10)

project(vos VERSION 1.0.0 LANGUAGES C)

set(VOS_SOURCES
    src/vos_lib.c
    src/vos_ringbuf.c
    src/vos_event.c
    src/vos_list.c
    src/vos_kernel.c
    src/vos_fsm_switch.c
    src/vos_fsm_cb.c
    src/vos_debug.c
    src/vos_soft_time.c
)

add_library(vos STATIC ${VOS_SOURCES})

target_include_directories(vos PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_compile_options(vos PRIVATE -Wall -Wextra -Werror)

install(TARGETS vos
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

install(DIRECTORY include/
    DESTINATION include/vos
    FILES_MATCHING PATTERN "*.h"
)
