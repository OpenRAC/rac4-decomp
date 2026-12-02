/* PAL SCES_532.85 near miss.
 * SIZE 308/312. The slot result uses a conditional move and remains in a saved register.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_007119C8 nonmatching/pal/l00_multiplayer_menu/func_L00_007119C8.c --diff
 */
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/request_761c88.h"

extern s32 func_0011D920(s8 *dst, s8 *format, ...);
extern s32 func_0011D9A8(void *dst, const char *format, ...);
extern const char *func_0045E850(s32 id);
extern void func_L00_007144E0(void);
extern s32 D_003B1738[];
extern char D_L00_00220C20[];

struct Obj {
    char pad[168];
    unsigned char type;
};

struct Context {
    char pad[264];
    struct Obj *obj;
};

struct Context *D_00220DD4 = 0;
s32 D_L00_00220BCC = 0;

/* Show a keyed response, or report whether the active slot is selected. */
s32 func_L00_007119C8(s32 status, PalRequest761C88 *request)
{
    struct Context *ctx;
    struct Obj *obj;
    struct Obj *selected;
    char text[256];
    s32 value;
    s32 result;
    s32 id;
    s32 cur;
    s32 same;

    result = 1;
    func_L00_007144E0();
    ctx = D_00220DD4;
    if (status != 0) {
        obj = ctx->obj;
        selected = 0;
        if (obj != 0) {
            if (obj->type != 1) {
                obj = 0;
            }
            selected = obj;
        }
        if (selected == 0) {
            if (func_0011D9A8(request->text_1b, D_L00_00220C20, &value) == 1 && value == D_L00_00220BCC) {
                func_0011D920((s8 *)text, (s8 *)func_0045E850(0x33F5), request->text_1b + 9);
                func_L00_0071D890(ctx, (s32)func_0045E850(0x33F6), (s32)text, 4, func_L00_0071DD50, 0, 0.6f, 0);
            }
            result = 2;
        } else {
            id = D_003B1738[0];
            if (id == -1) {
                result = 2;
            } else {
                cur = *(s32 *)*(void **)((u8 *)D_002234A4 + 0x34);
                same = 0;
                if (cur != -1) {
                    same = cur == id;
                }
                if (same != 0) {
                    result = 1;
                } else {
                    result = 2;
                }
            }
        }
    }
    return result;
}
