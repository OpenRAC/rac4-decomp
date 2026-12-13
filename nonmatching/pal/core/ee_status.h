#ifndef NONMATCHING_PAL_CORE_EE_STATUS_H
#define NONMATCHING_PAL_CORE_EE_STATUS_H

#include "common.h"

/* Kept in nonmatching only. EE 2.9 treats the newer status and sync builtins
 * as external calls. The PAL wrappers read Status directly before the first
 * call. The three single-ID operations also issue sync after that call. */
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);

static __inline__ s32 begin_operation(void) {
    s32 enabled;
    __asm__ volatile ("mfc0 %0, $12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled)
        func_0012D420();
    return enabled;
}

static __inline__ s32 finish_operation(s32 enabled, s32 result) {
    __asm__ volatile ("sync" : : : "memory");
    if (enabled)
        func_0012D470();
    return result;
}

#endif
