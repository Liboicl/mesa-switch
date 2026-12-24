#pragma once

#include <stdint.h>
#include <stdio.h>
#include "util/os_time.h"

#ifdef __SWITCH__

#define ICO_WSI_TIME(label, expression) ({                         \
    uint64_t ico_start = os_time_get_nano();                       \
    __auto_type ico_result = (expression);                         \
    uint64_t ico_end = os_time_get_nano();                         \
    uint64_t ico_elapsed = ico_end - ico_start;                    \
    static _Thread_local uint64_t ico_last;                        \
    if (ico_elapsed >= 5000000ULL &&                              \
        (!ico_last || ico_end - ico_last >= 1000000000ULL)) {      \
        ico_last = ico_end;                                       \
        fprintf(stderr, "MESA_WSI %s %llu us\n",                   \
                (label),                                         \
                (unsigned long long)(ico_elapsed / 1000));        \
    }                                                            \
    ico_result;                                                   \
})

#else

#define ICO_WSI_TIME(label, expression) (expression)

#endif
