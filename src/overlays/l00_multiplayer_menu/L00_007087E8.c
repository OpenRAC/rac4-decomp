/* Kotor: from Dot's near miss E:\Scratch\dot_6lane_save_tests\refill1\007087E8\base.c. D_002209F0 as an array (gcc splits its address, lui hoisted to fp); D_002209E8 weak-defined here so ps2eeas keeps the $gp load. */
#include "common.h"

extern s32 func_L00_00708468(void *, s32);
extern s32 func_L00_00779280(s32, u8, void *, s32);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_0045E038(s32);
extern void func_0011A9EC(void *, s32);
extern void func_L00_007321E0(void *);
extern s32 func_01ED6418(void *);
extern void *D_00220D14;
extern s32 D_002233A4;
/* Keep the retail gp-relative load. The strong definition is in src/overlays/l00_multiplayer_menu/L00_00708EB8.c. */
u8 D_002209E8 __attribute__((weak)) = 1;
extern u16 D_002209F0[];
extern u8 D_00172160[];

typedef struct {
    u16 name;
    u8 pad[0x4E];
} Reply;

s32 func_L00_007087E8(s32 arg0, s32 arg1) {
    s32 buf[4];
    Reply reply;
    void *context;
    s32 menu;
    s32 ret;
    s32 more;
    s32 t;
    s32 r;
    u8 *p;

    context = D_00220D14;
    menu = *(s32 *)((u8 *)D_002233A4 + 0x64);
    ret = func_L00_00708468(buf, arg0);
    if (ret != 0) {
        p = D_00172160;
        do {
            ret = func_L00_00779280(menu, p[0x261], buf, arg1);
            more = 1;
            if (ret != 0) {
                reply.name = D_002209F0[0];
                func_0011A9EC((u8 *)&reply + 0x15, *(s32 *)((u8 *)D_002233A4 + 0x64));
                func_L00_007321E0(&reply);
                func_01ED6418(&reply);
            } else if (D_002209E8 != 0) {
                t = func_0045E038(0x2ED6);
                r = func_L00_00719A28(context, t, func_0045E038(0x130E), 0x18, 0, 0, 0, 0.6f);
                if (r == 8) {
                    more = 0;
                }
            }
        } while (more == 0);
    } else {
        t = func_0045E038(0x2ED6);
        func_L00_00719A28(context, t, func_0045E038(0x11A3), 4, 0, 0, 0, 0.6f);
    }
    return ret;
}
