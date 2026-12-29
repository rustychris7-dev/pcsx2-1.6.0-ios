#pragma once
#include <stdint.h>
static inline uint64_t mach_absolute_time(void){ return 0; }
typedef struct { uint32_t numer; uint32_t denom; } mach_timebase_info_data_t;
static inline int mach_timebase_info(mach_timebase_info_data_t* t){ if(t){t->numer=1;t->denom=1;} return 0; }
