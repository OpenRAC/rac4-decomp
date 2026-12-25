#include "common.h"
#include "names/pal/resident_data.h"

extern u8 *match_rules;
extern s32 D_00221A10;
extern s32 D_0022261C;

extern void func_0046C6B0(u8 *);
extern s32 func_L41_004454E8(u8 *, u8 *);
extern void func_004E2EF0(s32, s32, u8 *);
extern void func_00474368(u8 *, s32, s32);
extern void func_0045E168(s32, s32, s32);
extern void func_L41_00446000(u8 *);
extern void func_L00_005CABB0(s32, s32, s32, s32);
extern void func_L41_00445990(u8 *);
extern void func_00449A28(void *, void (*)(), u8 *);
extern void func_L41_00446020();
extern void func_L00_005C07A8(u8 *, s32, s32);

static inline s32 once(u8 *moby) {
    if ((moby[0xBE] ^ 1) & 1) {
        moby[0xBE] |= 1;
        return 1;
    }
    return 0;
}

static inline void tail(u8 *moby, u8 *vars) {
    func_00449A28(&D_0022261C, func_L41_00446020, moby);
    func_L00_005C07A8(moby, 0x12, *(s16 *)(vars + 0x7C) == 10 ? -1 : *(s16 *)(vars + 0x7C));
}

void func_L41_00445270(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (moby[0x20] == 0) {
        if (match_rules[0x13] == 0) {
            D_00221A10 = 0;
            func_0046C6B0(moby);
            return;
        }
        if (func_L41_004454E8(moby, vars) == 0) {
            return;
        }
    }
    *(s16 *)(vars + 0x7C) = 10;
    switch (moby[0x20]) {
    case 1:
        break;
    case 2:
        if (once(moby)) {
            func_004E2EF0(2, 0, moby);
        }
        *(f32 *)(vars + 0x64) += 0.010000001f;
        if (1.0f <= *(f32 *)(vars + 0x64)) {
            *(f32 *)(vars + 0x64) = 1.0f;
            func_00474368(moby, 4, -1);
        }
        tail(moby, vars);
        break;
    case 3:
        if (once(moby)) {
            if (match_rules[0x2C] != 0) {
                func_0045E168(0x2F6C, 0x64D, 2);
            }
            func_004E2EF0(3, 0, moby);
        }
        *(f32 *)(vars + 0x64) -= 0.007f;
        if (*(f32 *)(vars + 0x64) <= 0.0f) {
            *(f32 *)(vars + 0x64) = 0.0f;
            func_00474368(moby, 1, -1);
            func_L41_00446000(moby);
            if (match_rules[0x2C] != 0) {
                func_L00_005CABB0(0x29AF, 0x326, 0x1F4, 2);
            }
        } else {
            func_L41_00445990(moby);
        }
        if (moby[0x20] == 1) {
            break;
        }
        tail(moby, vars);
        break;
    case 4:
        func_L41_00445990(moby);
        tail(moby, vars);
        break;
    }
}
