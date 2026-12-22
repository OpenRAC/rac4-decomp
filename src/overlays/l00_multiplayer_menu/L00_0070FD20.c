/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u8 pad[0xA8];
    u8 visible;
} ConfirmationPanel;

typedef struct {
    u8 pad[0x108];
    ConfirmationPanel *panel;
} ConfirmationContext;

typedef s32 (*DialogPredicate)(void);

extern ConfirmationContext *D_00220D14;
extern s32 D_003B1738[];
extern char D_00220BA0[];
extern s32 D_00220B18;
s32 D_00220B20 __attribute__((weak)) = 0;
s32 D_00220B24 __attribute__((weak)) = 0;
u8 D_00220B28 __attribute__((weak)) = 0;
extern char D_002233B8;

extern void func_L00_007106C0(void);
extern s32 func_0011D9A8(void *, const char *, ...);
extern char *func_0011A9EC(char *, const void *);
extern s32 func_00161128(void);
extern s32 func_L00_0070BBE0(s32, s32, char *, s32);
extern s32 func_0045E038(s32);
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_00719A28(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
extern s32 func_L00_0070F878(s32);

/* Handle the request only when the menu has no visible confirmation. */
s32 func_L00_0070FD20(s32 event, u8 *request)
{
    s32 result = 1;
    ConfirmationContext *ctx = D_00220D14;

    func_L00_007106C0();
    if (event == 2) {
        ConfirmationPanel *p = ctx->panel;
        ConfirmationPanel *q = NULL;
        if (p) {
            if (p->visible != 1)
                p = NULL;
            q = p;
        }
        if (!q) {
            s32 ok = 0;
            if (D_003B1738[0] != -1)
                ok = result;
            if (ok) {
                if (func_0011D9A8(request + 0x1B, D_00220BA0, &D_00220B20, &D_00220B24) == event) {
                    s32 status;
                    char *text = &D_002233B8;
                    D_00220B28 = 0;
                    D_002233B8 = 0;
                    if (request[0x2C] == ':') {
                        D_00220B28 = result;
                        func_0011A9EC(text, request + 0x2D);
                    }
                    if (~func_00161128())
                        status = 1;
                    else
                        status = func_L00_0070BBE0(D_00220B20, D_00220B24, text, 0);
                    if (status != 0) {
                        D_00220B18 = 2;
                    } else {
                        s32 title = func_0045E038(0x33F0);
                        s32 message = func_0045E038(0x3401);
                        func_L00_00719A28(ctx, title, message, 4, func_L00_00719EE8, 0, 0.6f, 0);
                        func_L00_0070F878(1);
                    }
                }
            }
            result = 2;
        }
    }
    return result;
}
