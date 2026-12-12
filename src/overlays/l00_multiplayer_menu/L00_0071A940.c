/* cflags: -mno-abicalls */
#include "common.h"

typedef struct Type1 Type1;

extern s32 func_0011A9EC(void *a, void *b);
extern void func_L00_0071ACC8(u8 *arg0);
extern s32 func_L00_0071B550(Type1 *arg0, s32 arg1);
extern void func_L00_00753170(s32, s32, s32, s32, s32);
extern void *D_00220D14;
extern s32 D_00171950[];

s32 func_L00_0071A940(u8 *object, s32 arg1) {
    u8 *linked;
    u8 *linked2;
    u8 *vt;
    u8 *entA;
    u8 *vtA;
    u8 *entB;
    u8 *vtB;
    s32 mode;
    s32 result;
    s32 ret;
    s32 marker;

    if (*(u8 *)(object + 0x284) != 0) {
        func_L00_0071ACC8(object);
        *(u8 *)(object + 0x284) = 0;
    }
    func_L00_00753170(1, 0, 0x190, 0, 0x82);
    mode = *(s32 *)(object + 0x230);
    if (mode == 2) {
        linked = *(u8 **)(object + 0x268);
        vt = *(u8 **)(linked + 0x58);
        result = (*(s32 (**)(void *, s32))(vt + 0x18))(linked, arg1);
        linked2 = *(u8 **)(object + 0x268);
        if (*(u8 *)(linked2 + 0x35C) == 0) {
            if (result == 0) goto after_268;
            if (arg1 == 1 || arg1 == mode || arg1 == 3 || arg1 == 4) goto block10;
        }
        func_0011A9EC(object + 0x28C, linked2 + 0x284);
        entA = *(u8 **)(object + 0xB4);
        vtA = *(u8 **)(entA + 0x58);
        (*(void (**)(void *, void *))(vtA + 0xE8))(entA, object + 0x28C);
        func_L00_0071ACC8(object);
block10:
        if (result != 0) return 1;
    }
after_268:
    if (func_L00_0071B550((Type1 *)object, arg1) != 0) return 1;
    if (*(u8 *)(object + 0x360) != 0 && D_00171950[0] != 2) {
        ret = 4;
        marker = 0x2A;
        goto store;
    }
    if ((arg1 == 7 && *(s32 *)(object + 0x230) == 3) || arg1 == 5) {
        ret = 2;
        marker = 0x2A;
    } else {
        goto tail;
    }
store:
    *(s32 *)(object + 0x27C) = ret;
    *(s32 *)((u8 *)D_00220D14 + 0x118) = marker;
    return 1;
tail:
    if ((u32)(arg1 - 6) < 2) {
        linked2 = *(u8 **)(object + 0xB4);
        *(s32 *)(object + 0x27C) = 1;
        vtB = *(u8 **)(linked2 + 0x58);
        func_0011A9EC(*(void **)(object + 0x288),
                      (*(u8 *(**)(void *, void *))(vtB + 0xF4))(linked2, linked2));
        *(s32 *)((u8 *)D_00220D14 + 0x118) = 0x2A;
        return 1;
    }
    return 0;
}
