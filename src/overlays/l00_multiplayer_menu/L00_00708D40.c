#include "common.h"

typedef struct { u8 pad0[0x68]; s32 f68; } Hdl;
typedef struct { u8 pad0[0x14]; s32 f14; u8 pad18[0x34 - 0x18]; Hdl *f34; } Obj;

extern s32 func_0045E038(s32);
extern s32 func_L00_007652B0(Hdl *, s32, s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);
extern void *D_00220D14;
extern Obj *D_002233A4;
extern u8 D_002209E8;

/* Retry the multiplayer call until it succeeds or the player gives up. */
s32 func_L00_00708D40(s32 a, s32 b) {
    void *menu;
    Obj *obj;
    Hdl *hdl;
    s32 ret;
    s32 more;
    s32 t;

    menu = D_00220D14;
    obj = D_002233A4;
    hdl = obj->f34;
    do {
        more = 1;
        ret = func_L00_007652B0(hdl, a, b);
        if (ret == 0 && D_002209E8 != 0) {
            s32 timed_out = -999;

            if (hdl->f68 == timed_out) {
                func_L00_00719A28(menu, 0, func_0045E038(0x12D4), 4, 0, 0, 0, 0.6f);
            } else {
                s32 state = obj->f14;
                obj->f14 = 0;
                if (state == 3) {
                    t = func_0045E038(0x3114);
                    func_L00_00719A28(menu, t, func_0045E038(0x3115), 4, 0, 0, 0, 0.6f);
                } else {
                    t = func_0045E038(0x2ED6);
                    if (func_L00_00719A28(menu, t, func_0045E038(0x12D2), 0x18, 0, 0, 0, 0.6f) == 8)
                        more = 0;
                }
            }
        }
    } while (more == 0);
    return ret;
}
