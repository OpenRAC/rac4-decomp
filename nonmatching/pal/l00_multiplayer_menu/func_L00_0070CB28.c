/* Not matching yet. SIZE ours 380 / disc 376.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_0070CB28 nonmatching/pal/l00_multiplayer_menu/func_L00_0070CB28.c --diff
 */
#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"

typedef struct {
    u8 pad[0x68];
    s32 f68;
} PalLoginState;

typedef struct {
    u8 pad[0x14];
    s32 f14;
    u8 pad18[0x1C];
    PalLoginState *f34;
} PalLoginContext;

extern u8 D_00220A98;
extern void *D_00220DD4;
extern const char *func_0045E850(s32 id);
extern s32 func_L00_0076A2C0(u8 *state, char *name, char *password);

// Run login and allow retry after the generic failure dialog.
s32 func_L00_0070CB28(char *name, char *password)
{
    PalLoginContext *context = D_002234A4;
    void *dialog = D_00220DD4;
    PalLoginState *state = context->f34;
    register s32 alternate = 3;
    s32 done;
    s32 result;

    do {
        done = 1;
        result = func_L00_0076A2C0((u8 *)state, name, password);
        if (!result && D_00220A98) {
            if (-999 == state->f68) {
                func_L00_0071D890(0.6f, dialog, 0, (s32)func_0045E850(0x12D4), 4, NULL, 0, 0);
            } else {
                s32 reason = context->f14;
                const char *title;
                const char *message;

                context->f14 = 0;
                if (reason == alternate) {
                    title = func_0045E850(0x3114);
                    message = func_0045E850(0x3115);
                    func_L00_0071D890(0.6f, dialog, (s32)title, (s32)message, 4, NULL, 0, 0);
                } else {
                    title = func_0045E850(0x2ED6);
                    message = func_0045E850(0x12D2);
                    if (func_L00_0071D890(0.6f, dialog, (s32)title, (s32)message,
                                         24, NULL, 0, 0) == 8)
                        done = 0;
                }
            }
        }
    } while (!done);

    return result;
}
