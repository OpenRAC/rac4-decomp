/* PAL SCES_532.85 near draft.
 * SIZE ours 308 / disc 316.
 * Uses the mask-state header's canonical D_L00_0021E070 spelling to restore compilation. The
 * previous size verdict remains and the compiler still folds two retail moves. The dialog
 * predicate targets PAL 0x0071DD50. Verify the shared dialog and menu context interfaces
 * before exact adoption.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0075F670 nonmatching/pal/l00_multiplayer_menu/func_L00_0075F670.c --diff
 */
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/mask_state.h"
#include "pal/multiplayer_menu.h"

extern s32 D_003B1738[];
extern const char *func_0045E850(s32 id);
extern void func_L00_007609A0(u8 *obj, s32 arg1);

/* Show a mode dialog unless the state byte at +0x10E is at least 7, then step the object on accept. */
void func_L00_0075F670(u8 *obj) {
    u8 *state;
    struct Context *context;
    u8 *object;
    s32 id;
    s32 neg;
    s32 word;
    s32 match;
    const char *first;
    s32 second;
    s32 accepted;

    state = D_L00_0021E070;
    context = D_00220DD4;
    object = obj;
    if (state != NULL && state[0x10E] >= 7) {
        return;
    }
    id = D_003B1738[0];
    neg = -1;
    if (~id != 0) {
        word = **(s32 **)((u8 *)D_002234A4 + 0x34);
        match = 0;
        if (word != neg) {
            match = word == id;
        }
        if ((match & 0xFF) == 0) {
            first = func_0045E850(0x30FD);
            second = 0x30FE;
            goto show;
        }
    }
    if (object[0x298] != 0) {
        u8 *profile = *(u8 **)((u8 *)D_002234A4 + 0x3C);

        if (profile[0x30] != 0) {
            first = func_0045E850(0x30FF);
            second = 0x3638;
            goto show;
        }
    }
    first = func_0045E850(0x30FF);
    second = 0x1643;
show:
    accepted = func_L00_0071D890(context, (s32)first, (s32)func_0045E850(second), 3, func_L00_0071DD50, 0, 0.6f, 0);
    switch (accepted) {
    case 1:
        func_L00_007609A0(object, 0);
    }
}
