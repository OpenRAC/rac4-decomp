#include "common.h"

typedef struct {
    u8 pad0[0x60];
    s32 unk60[4];
    u8 pad70[0x91 - 0x70];
    u8 unk91;
    u8 pad92[0x96 - 0x92];
    u8 unk96;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *unkAC;
} Type1;

extern s32 func_0045D7B0(s16 id, s16 a, s16 b, s32 c, f32 x, f32 y, f32 z, f32 w);
extern s32 func_0045D950(s16 a, s16 b, s32 c);
extern s32 func_L01_00572AD8(s16 arg0, s16 arg1, s32 arg2, s32 arg3);
extern s32 func_0045E0A0(s16 id);
extern void func_L01_0056FC88(s16 a, s32 b);

s32 func_L01_003D0EC8(Type1 *obj, s32 id, s32 arg2) {
    Type2 *vars;
    s32 started;
    s32 ok;
    s32 i;

    if (id == -1) {
        return 0;
    }
    vars = obj->unkAC;
    started = 0;
    ok = 0;
    switch (vars->unk91) {
        case 0:
            if (func_0045D7B0(id, arg2, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f)) {
                ok = 1;
            }
            started = 1;
            break;
        case 1:
            func_0045D950(id, arg2, 2);
            if (func_0045E0A0(id)) {
                ok = 1;
            }
            started = 1;
            break;
        case 2:
            func_L01_00572AD8(id, arg2, 1, 2);
            if (func_0045E0A0(id)) {
                ok = 1;
            }
            started = 1;
            break;
    }
    if (ok) {
        vars->unk96++;
        for (i = 0; i < 4; i++) {
            if (vars->unk60[i] != -1) {
                func_L01_0056FC88(vars->unk60[i], 0);
            }
        }
    }
    return started;
}
