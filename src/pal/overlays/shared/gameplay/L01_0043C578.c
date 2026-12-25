#include "common.h"
#include "names/pal/level_01.h"

extern u8 *hero_pointers[];
extern s32 moby_array;

extern void func_L01_0043C910(u8 *);
extern void func_L01_0043CB10(u8 *);
extern s32 func_L01_005A89F8(void *);
extern s32 func_L01_005A89C0(const u8 *);
extern s32 func_00425BF0(u8 *);
extern void func_00474368(void *, s32, s32);

static inline s32 first_time(u8 *moby) {
    s32 first;
    u8 flags = moby[0xBE];
    if ((flags ^ 1) & 1) {
        first = 1;
        moby[0xBE] = flags | 1;
    } else {
        first = 0;
    }
    return first;
}

void func_L01_0043C578(u8 *moby) {
    u8 *vars;
    u8 *xb0;
    u8 *q;
    f32 f;
    s32 j;

    if (moby[0x20] == 0) {
        func_L01_0043C910(moby);
    }
    vars = *(u8 **)(moby + 0xAC);
    switch (moby[0x20]) {
    case 1:
        if (first_time(moby)) {
            func_L01_005A89F8(moby);
            moby[0x30] = 0;
            *(s32 *)(*(u8 **)(vars + 0x6C) + 0x18) = 1;
        }
        if (func_00425BF0(moby) != 0) {
            func_00474368(moby, 2, -1);
            if (*(u8 **)(*(u8 **)(vars + 0x70) + 0xB8) != NULL && *(s16 *)(*(u8 **)(*(u8 **)(vars + 0x70) + 0xB8) + 0xBC) == 0x23F7) {
                for (j = 0, q = hero_pointers[0]; j < 10; q = hero_pointers[++j]) {
                    if (q != NULL && *(u8 **)(q + 0x2EF0) == *(u8 **)(*(u8 **)(vars + 0x70) + 0xB8)) {
                        *(u8 **)(vars + 0xB0) = q;
                    }
                }
            }
        }
        break;
    case 2:
        if (first_time(moby)) {
            func_L01_005A89C0(moby);
            *(s32 *)(*(u8 **)(vars + 0x6C) + 0x18) = 1;
        }
        if (*(u8 **)(vars + 0xB0) != NULL) {
            *(s16 *)(*(u8 **)(vars + 0xB0) + 0x3AA) = 2;
        }
        if (func_00425BF0(moby) == 0) {
            func_00474368(moby, 4, -1);
        } else {
            *(f32 *)(vars + 0x78) += 0.036000002f;
            if (*(f32 *)(vars + 0x78) >= 1.0f) {
                *(f32 *)(vars + 0x78) = 1.0f;
                func_00474368(moby, 3, -1);
            }
        }
        func_L01_0043CB10(moby);
        break;
    case 3:
        if (first_time(moby)) {
            func_L01_005A89C0(moby);
            *(s32 *)(*(u8 **)(vars + 0x6C) + 0x18) = 0;
        }
        if (*(u8 **)(vars + 0xB0) != NULL) {
            *(s16 *)(*(u8 **)(vars + 0xB0) + 0x3AA) = 2;
        }
        if (func_00425BF0(moby) == 0) {
            func_00474368(moby, 4, -1);
            if (*(u8 **)(vars + 0xB0) != NULL) {
                *(s32 *)(*(u8 **)(vars + 0xB0) + 0x1EA4) = moby_array + (*(s32 *)(vars + 0x68) << 8);
                xb0 = *(u8 **)(vars + 0xB0);
                (*(void (**)(u8 *, s32, s32, s32, s32))(*(u8 **)(xb0 + 0x14) + 0x3C))(xb0, 0x23, 1, 0, 1);
            }
        }
        func_L01_0043CB10(moby);
        break;
    case 4:
        if (first_time(moby)) {
            func_L01_005A89C0(moby);
            *(s32 *)(*(u8 **)(vars + 0x6C) + 0x18) = 1;
        }
        if (*(u8 **)(vars + 0xB0) != NULL) {
            *(s16 *)(*(u8 **)(vars + 0xB0) + 0x3AA) = 2;
        }
        if (func_00425BF0(moby) != 0) {
            func_00474368(moby, 2, -1);
        } else {
            if (*(u8 **)(vars + 0xB0) != NULL) {
                if (*(s32 *)(*(u8 **)(vars + 0xB0) + 0x25CC) == 0x23) {
                    goto done4;
                }
                if (*(s32 *)(*(u8 **)(vars + 0xB0) + 0x25CC) == 0x24) {
                    goto done4;
                }
            }
            *(f32 *)(vars + 0x78) -= 0.036000002f;
            if (*(f32 *)(vars + 0x78) <= 0.0f) {
                *(f32 *)(vars + 0x78) = 0.0f;
                func_00474368(moby, 1, -1);
                *(u8 **)(vars + 0xB0) = NULL;
            }
        }
    done4:
        func_L01_0043CB10(moby);
        break;
    }
}
