/* cflags: -O2 -G8 */
#include "common.h"

/* PAL donor: src/pal/overlays/l00_multiplayer_menu/L00_00713A78.c (3b6f5efe). */
typedef struct {
    u8 pad00[0xA8];
    u8 visible;
} Panel;

typedef struct {
    u8 pad00[0x108];
    Panel *panel;
} Context;

extern s32 func_0045E038(s32);
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32 (*)(void), s32, f32, s32);
extern void func_L00_0070F878(s32);
extern s32 D_003B1738[];

extern Context *D_00220D14;

s32 func_L00_0070FC58(s32 event) {
    s32 result = 1;
    Context *ctx = D_00220D14;
    if (event == 2) {
        Panel *p = ctx->panel;
        Panel *q = NULL;
        if (p) {
            if (p->visible != 1) {
                p = 0;
            }
            q = p;
        }
        if (!q) {
            s32 ok = 0;
            if (D_003B1738[0] != -1) {
                ok = result;
            }
            if (ok) {
                s32 x = func_0045E038(0x340E);
                s32 y = func_0045E038(0x340F);
                func_L00_00719A28(ctx, x, y, 4, func_L00_00719EE8, 0, 0.6f, 0);
                func_L00_0070F878(0);
            }
            result = 2;
        }
    }
    return result;
}
