#include "common.h"
#include "names/level_00.h"

extern s32 mp_session;
extern void func_007751C8(void *arg0);
extern s32 func_L00_00774F80(s32 arg0);
extern void func_L00_00775200(s32 *arg0, u8 *arg1);
extern s32 func_L00_0076CD18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void func_L00_007754D0(s32 arg0, s32 arg1, s32 arg2, void *arg3);

/* Formats the entry's path and starts writing it; on success sets flag 0x80 on the entry and
   returns 1. */
s32 func_L00_00775440(void *entry) {
    u8 path[0x80];
    s32 service;
    s32 started;

    started = 0;
    service = *(s32 *)((u8 *)mp_session + 0x40);
    func_L00_00775200((s32 *)entry, path);
    if ((u32)func_L00_0076CD18(service, (s32)path, *(s32 *)((u8 *)entry + 0x14), func_L00_00774F80(*(s32 *)((u8 *)entry + 0x14)), (s32)func_L00_007754D0, (s32)entry) != 0xFFFFFFFF) {
        started = 1;
        func_007751C8(entry);
    }
    return started;
}
