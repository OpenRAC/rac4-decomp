#include "common.h"
#include "names/pal/level_00.h"

typedef struct {
    void *x0;
    u8 pad4[0xC - 0x4];
    s32 xC;
} Sess;

typedef struct {
    u8 pad0[0x1D4];
    s32 x1D4;
} State;

extern Sess *D_0021DDF8;
extern s32 D_0021DDFC;
extern s32 D_0021DE00;
extern struct { s32 v; } mp_menu_manager;
extern State D_001719C8;

extern s32 func_L00_005DD0C8(Sess *, s32, s32, s32, s32 *);
extern s32 func_L00_005DCDC0(Sess *, s32);
extern char *func_0045E850(s32);
extern s32 func_L00_0071D890(s32 a0, s32 a1, char *text, s32 a3, void *t0, s32 t1, f32 scale, s32 t2);
extern s32 func_00469D70(Sess *, s32, s32 *);
extern void func_00157888__pal(s32);
extern void func_L00_0075AC70(void);

/* Reads the record into the D_0021DDF8 buffer and unwraps it, showing message dialogs as needed.
   Returns 1 on success; on failure it clears the buffer, shows an error and returns 0. */
s32 func_L00_0075ACB0(void) {
    s32 buf[4];
    s32 h;

    if (func_L00_005DD0C8(D_0021DDF8, D_0021DDFC, D_0021DE00, 0x10000, buf) == 0) {
        if (func_L00_005DCDC0(D_0021DDF8, buf[0]) != 0) {
            h = mp_menu_manager.v;
            func_L00_0071D890(h, 0, func_0045E850(0x3776), 4, func_L00_0075AC70, 0, 0.6f, 0);
            if (D_001719C8.x1D4 != 0) {
                h = mp_menu_manager.v;
                func_L00_0071D890(h, 0, func_0045E850(0x3789), 4, 0, 0, 0.6f, 0);
                D_001719C8.x1D4 = 0;
            }
        }
        if (func_00469D70(D_0021DDF8, 0x10000, buf) == 0) {
            func_00157888__pal(0x50);
            return 1;
        }
    }
    *(s32 *)D_0021DDF8 = 0;
    D_0021DDF8->xC = 0;
    {
        s32 hh = mp_menu_manager.v;
        func_L00_0071D890(hh, 0, func_0045E850(0x3789), 4, 0, 0, 0.6f, 0);
    }
    return 0;
}
