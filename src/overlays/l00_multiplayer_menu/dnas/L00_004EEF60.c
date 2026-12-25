/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004B3160 (src/levels/39_multiplayer_menu/L39_004B3100.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
} S_004B3160;
extern void libc_memset(void *, s32, s32);
extern s32 func_001269A0(void *);
extern s32 start_thread_clean_context(s32, s32);
extern void func_001269B0(s32);

/* Creates a thread from the entry point, stack and priority, then starts it with `arg`. Returns
   the thread id, or the error after deleting the thread when it cannot start. */
s32 func_L00_004EEF60(s32 entry, s32 stack, s32 stack_size, s32 priority, s32 arg, s32 a5) {
    S_004B3160 params;
    s32 thread_id, result;
    libc_memset(&params, 0, 0x30);
    params.f4 = entry;
    params.f8 = stack;
    params.fC = stack_size;
    params.f10 = 0;
    params.f14 = priority;
    params.f20 = a5;
    thread_id = func_001269A0(&params);
    if (thread_id <= 0) {
        return thread_id;
    }
    result = start_thread_clean_context(thread_id, arg);
    if (result < 0) {
        func_001269B0(thread_id);
        return result;
    }
    return thread_id;
}
