/* PAL SCES_532.85 near miss.
 * BYTES 36/420 (13 words differ). The availability check and error-buffer setup differ. The two shifted call
 * targets have been verified.
 * Prompts for a reply, ignores cancellation or empty input, and sends to an available peer or shows a
 * localized error. The only differing block is between +0x104 and +0x13C. The positional audit reports two
 * displaced JALs. Comparing calls in order verifies both destinations, native L00 00756598 and the 005CB210
 * overlay copy of func_0045E850.
 * Run python3 tools/check_func.py --version pal func_L00_007566F0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_007566F0.c --diff.
 */
#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/request_761c88.h"

extern s32 func_0011D920(s8 *, s8 *, ...);
extern s32 func_0011AB04(const char *);
extern const char *func_0045E850(s32);
extern u8 *func_L00_0077BAC0(u8 *, s32);
extern void func_L00_00756598(s32, char *);
extern s8 D_L00_00221468[];
extern char D_L00_00221430[];

/* Prompt for a reply and submit it when the selected contact is available. */
s32 func_L00_007566F0(s32 active, void *argument, s32 unused)
{
    char prompt[0x100];
    char reply[0x180];
    char notice[0x100];
    PalRequest761C88 *request = argument;
    u8 *session = *(u8 **)((u8 *)D_002234A4 + 0x5C);
    struct Context *context = D_00220DD4;
    s32 result = 0;

    if (active) {
        s8 *format = D_L00_00221468;
        char *name = request->text_0c;
        const char *caption;
        f32 duration;

        func_0011D920((s8 *)prompt, format, name, request->text_1b);
        duration = 0.6f;
        caption = func_0045E850(0xFE0);
        if (func_L00_0071D890(context, (s32)caption, (s32)prompt, 0xC0, NULL, 0, duration, 0) == 0x40) {
            reply[0] = 0;
            caption = func_0045E850(0xFE1);
            if (func_L00_0071D9E8(context, caption, reply, 0, 0x2F, 0, 0, NULL, 1) != 2 &&
                func_0011AB04(reply) != 0) {
                u8 *peer = func_L00_0077BAC0(session, request->word_08);
                s32 available = 0;

                if (peer != NULL) {
                    u32 value = *(u32 *)(peer + 0x40);
                    available = !!value;
                }
                if ((u8)available) {
                    func_L00_00756598(request->word_08, reply);
                } else {
                    caption = func_0045E850(0x3414);
                    func_0011D920((s8 *)notice, (s8 *)caption, name);
                    func_L00_0071D890(context, (s32)D_L00_00221430, (s32)notice, 4, NULL, 0, duration, 0);
                }
            }
        }
        result = 2;
    }
    return result;
}
