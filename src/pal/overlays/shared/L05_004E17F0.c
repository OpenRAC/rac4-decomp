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
extern void func_004E1AE8(s32);
extern void func_L05_004DFC28(void *);
extern void func_L01_0059DF50(void *, u128, void *, void *);
extern u128 D_L05_00222A50;

// Copies arg0+0xF0 to a local, copies state fields, calls func_L05_004DFC28 unless type is 3, starts the state+0x274 handle (mode 3 for type 3, mode 4 when the z moved by over 0.001) or stops it, calls func_L01_0059DF50.
void func_L05_004E17F0(u8 *arg0) {
    Vec4 local;
    u8 *state;
    Entry *entry;

    local.q = *(u128 *)(arg0 + 0xF0);
    state = *(u8 **)(arg0 + 0xAC);
    *(f32 *)(arg0 + 0xF8) = *(f32 *)(state + 0x2C0);
    *(f32 *)(state + 0x260) = *(f32 *)(state + 0x2E0);
    *(f32 *)(state + 0x1B8) = *(f32 *)(state + 0x2E0);
    *(f32 *)(state + 0x238) = *(f32 *)(state + 0x2E0);
    if (arg0[0x20] != 3) {
        func_L05_004DFC28(arg0);
    }
    if (arg0[0x20] == 3) {
        func_004DFF28((s32 *)(state + 0x274), (s32)arg0, 3);
    } else if (fabsf(*(f32 *)(arg0 + 0xF8) - local.f[2]) > 0.001f) {
        func_004DFF28((s32 *)(state + 0x274), (s32)arg0, 4);
    } else {
        entry = func_004546C8(*(s16 *)(state + 0x274));
        if (entry != 0 && arg0 == entry->f1C && entry->f10 != 0) {
            func_004E1AE8(*(s32 *)(state + 0x274));
            *(s32 *)(state + 0x274) = -1;
        }
    }
    func_L01_0059DF50(state + 0x50, D_L05_00222A50, &local, arg0 + 0xF0);
}
