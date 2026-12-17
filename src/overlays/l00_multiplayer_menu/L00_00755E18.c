#include "common.h"

typedef struct {
    void *x0;
    u8 pad4[0xC - 0x4];
    s32 xC;
} Sess;

typedef struct {
    u8 pad0[0x1D4];
    s32 x1D4;
} State;

extern Sess *D_0021DD70;
extern s32 D_0021DD74;
extern s32 D_0021DD78;
extern struct { s32 v; } D_00220D14;
extern State D_00171948;

extern s32 func_L00_005DA7C8(Sess *, s32, s32, s32, s32 *);
extern s32 func_L00_005DA4C0(Sess *, s32);
extern char *func_0045E038(s32);
extern s32 func_L00_00719A28(s32 a0, s32 a1, char *text, s32 a3, void *t0, s32 t1, f32 scale, s32 t2);
extern s32 func_004694B8(Sess *, s32, s32 *);
extern s32 func_00157888(s32);
extern void func_L00_00755DD8(void);

s32 func_L00_00755E18(void) {
    s32 buf[4];
    s32 h;

    if (func_L00_005DA7C8(D_0021DD70, D_0021DD74, D_0021DD78, 0x10000, buf) == 0) {
        if (func_L00_005DA4C0(D_0021DD70, buf[0]) != 0) {
            h = D_00220D14.v;
            func_L00_00719A28(h, 0, func_0045E038(0x3776), 4, func_L00_00755DD8, 0, 0.6f, 0);
            if (D_00171948.x1D4 != 0) {
                h = D_00220D14.v;
                func_L00_00719A28(h, 0, func_0045E038(0x38AC), 4, 0, 0, 0.6f, 0);
                D_00171948.x1D4 = 0;
            }
        }
        if (func_004694B8(D_0021DD70, 0x10000, buf) == 0) {
            func_00157888(0x50);
            return 1;
        }
    }
    *(s32 *)D_0021DD70 = 0;
    D_0021DD70->xC = 0;
    {
        s32 hh = D_00220D14.v;
        func_L00_00719A28(hh, 0, func_0045E038(0x38AC), 4, 0, 0, 0.6f, 0);
    }
    return 0;
}
