#include "common.h"
#include "names/core.h"

extern void func_00158C60(s32, s32, void *, s32, s64);

typedef struct {
    s32 f0;
    s32 f1;
    s32 f2;
    s32 f3;
    s32 f4;
    s32 f5;
    s32 f6;
} Struct_7f;

/* Queues sound command 0x4C with seven words, passing on the completion callback and its
   argument. */
void snd_queue_command_4c(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6, s32 callback, s64 callback_arg) {
    Struct_7f payload;
    payload.f0 = p0;
    payload.f1 = p1;
    payload.f2 = p2;
    payload.f3 = p3;
    payload.f4 = p4;
    payload.f5 = p5;
    payload.f6 = p6;
    func_00158C60(0x4C, 0x1C, &payload, callback, callback_arg);
}
