/*  PCSX2 iOS stub: mach/mach.h */
#pragma once
#include <stdint.h>
#include <string.h>
typedef unsigned int mach_port_t;
typedef int kern_return_t;
typedef unsigned int mach_msg_type_number_t;
typedef unsigned int natural_t;
typedef int host_t;
typedef int task_t;
typedef int thread_act_t;
#define KERN_SUCCESS 0
#define MACH_PORT_NULL 0
static inline mach_port_t mach_host_self(void) { return 0; }
static inline task_t mach_task_self(void) { return 0; }
static inline kern_return_t mach_port_deallocate(mach_port_t, mach_port_t) { return KERN_SUCCESS; }
typedef struct { natural_t virtual_size; natural_t resident_size; natural_t resident_size_max; natural_t user_time; natural_t system_time; int policy; int max_priority; int suspend_count; } task_basic_info_data_t;
typedef task_basic_info_data_t* task_basic_info_t;
#define TASK_BASIC_INFO 1
#define TASK_BASIC_INFO_COUNT (sizeof(task_basic_info_data_t)/sizeof(natural_t))
