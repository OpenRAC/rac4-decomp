/* cflags: -mno-split-addresses */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef union {
    u128 q;
    f32 f[4];
} Vec4;

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0xB];
    void *f1C;
} Entry;

extern f32 fabsf(f32);
extern void *func_004546C8(s16);
extern void func_004DFF28(s32 *, s32, s32);
extern s32 func_004E1978(s32, s16);
extern void func_004E1AE8(s32);
extern void func_L01_004D8D58(void);
extern void func_L01_0059DF50(void *, u128, void *, void *);
extern u128 D_00222C50;

// Sets state+0x240 from the z of arg0+0xF0, copies state fields, starts or stops the state+0x264 handle, calls func_L01_0059DF50.
void func_L01_004D8F88(u8 *arg0) {
    Vec4 local;
    u8 *state;
    Entry *entry;

    local.q = *(u128 *)(arg0 + 0xF0);
    state = *(u8 **)(arg0 + 0xAC);
    *(f32 *)(state + 0x240) = local.f[2] - *(f32 *)(state + 0x2B0);
    *(f32 *)(arg0 + 0xF8) = *(f32 *)(state + 0x2B0);
    *(f32 *)(state + 0x250) = *(f32 *)(state + 0x2D0);
    *(f32 *)(state + 0x1A8) = *(f32 *)(state + 0x2D0);
    *(f32 *)(state + 0x228) = *(f32 *)(state + 0x2D0);
    if (arg0[0x20] != 2) {
        func_L01_004D8D58();
    }
    if (fabsf(*(f32 *)(state + 0x240)) > 0.0f || fabsf(*(f32 *)(state + 0x244)) > 0.0f) {
        if (*(s32 *)(state + 0x264) == -1 || func_004E1978((s32)arg0, *(s16 *)(state + 0x264)) == 0) {
            *(s32 *)(state + 0x264) = -1;
            func_004DFF28((s32 *)(state + 0x264), (s32)arg0, 4);
        }
    } else {
        entry = func_004546C8(*(s16 *)(state + 0x264));
        if (entry != 0 && arg0 == entry->f1C && entry->f10 != 0) {
            func_004E1AE8(*(s32 *)(state + 0x264));
            *(s32 *)(state + 0x264) = -1;
        }
    }
    func_L01_0059DF50(state + 0x50, D_00222C50, &local, arg0 + 0xF0);
}
