#include "common.h"

typedef int s128 __attribute__((mode(TI)));
extern void func_L00_0058DFA0(s32 index, s32 copy_to_alt, f32 value, f32 rate);
extern void func_L00_0058DFF8(s32 index, f32 value, f32 rate);
extern void func_L00_0058E0B0(s32 index, f32 value);
extern void func_L00_0058E2F8(s32 index, s32 mode);
extern s32 func_L00_005F1208(s128 a, s32 b);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void *D_3660F8[];

/* Walks the ten-slot object table and applies the state block's rate, angle and mode to each live entry. */
void func_L01_003CC510(u8 *object) {
    u8 *state;
    void **slot;
    void *cur;
    s32 i;
    s32 flag;
    s32 mode;

    state = *(u8 **)(object + 0xAC);
    switch (object[0x20]) {
    case 0:
        object[0x30] = 0xFF;
        func_L01_00591BD8(object, 1, -1);
        /* fallthrough */
    case 1:
        cur = D_3660F8[0];
        slot = &D_3660F8[0];
        for (i = 0; i < 10; i++) {
            if (cur != NULL) {
                flag = *(s32 *)state;
                if (flag != -1 && func_L00_005F1208(*(s128 *)((u8 *)cur + 0xA0), flag) != 0) {
                    func_L00_0058DFA0(*(s32 *)((u8 *)cur + 0x2F10), 0, *(f32 *)(state + 4), 0.003f);
                    func_L00_0058E0B0(*(s32 *)((u8 *)cur + 0x2F10), *(f32 *)(state + 8) * 0.017453292f);
                    func_L00_0058DFF8(*(s32 *)((u8 *)cur + 0x2F10), 2.0f, 0.003f);
                    mode = *(s32 *)(state + 0xC);
                    if (mode == -1) {
                    } else if (mode == 1) {
                        func_L00_0058E2F8(*(s32 *)((u8 *)cur + 0x2F10), -1);
                    } else if (mode == 2) {
                        func_L00_0058E2F8(*(s32 *)((u8 *)cur + 0x2F10), 1);
                    } else if (mode == 3) {
                        func_L00_0058E2F8(*(s32 *)((u8 *)cur + 0x2F10), 2);
                    }
                }
            }
            slot++;
            cur = *slot;
        }
        return;
    }
}
