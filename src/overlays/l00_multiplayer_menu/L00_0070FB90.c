#include "common.h"

typedef struct {
    u8 pad[0xA8];
    u8 visible;
} ConfirmationPanel;

typedef struct {
    u8 pad[0x108];
    ConfirmationPanel *panel;
} ConfirmationContext;

extern ConfirmationContext *D_00220D14;
extern s32 D_003B1738[];

s32 func_0045E038(s32);
void func_L00_00719A28(void *, s32, s32, s32, void *, s32, f32, s32);
void func_L00_00719EE8(void);
void func_L00_0070F878(s32);

s32 func_L00_0070FB90(s32 a1) {
    s32 result = 1;
    ConfirmationContext *ctx = D_00220D14;

    if (a1 == 2) {
        ConfirmationPanel *p = ctx->panel;
        ConfirmationPanel *q = NULL;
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
                s32 x = func_0045E038(0x340C);
                s32 y = func_0045E038(0x340D);
                func_L00_00719A28(ctx, x, y, 4, func_L00_00719EE8, 0, 0.6f, 0);
                func_L00_0070F878(0);
            }
            result = 2;
        }
    }
    return result;
}
