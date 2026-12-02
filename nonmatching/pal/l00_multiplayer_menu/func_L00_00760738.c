/* cflags: -mno-split-addresses */
/* Not matching yet. SIZE ours 308 / disc 348.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_00760738 nonmatching/pal/l00_multiplayer_menu/func_L00_00760738.c --diff
 */
#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"

typedef struct {
    u8 pad[0x34];
    s32 *f34;
} PalMenuState;

extern u8 *D_0021E070;
extern s32 D_003B1738[];
extern const char *func_0045E850(s32 id);
extern s32 func_0011D920(char *out, const char *format, ...);
extern void func_0015F3C8(s32 id);
extern s32 func_L00_00710148(s32 id);

// Show the slot-specific confirmation and record the accepted selection.
void func_L00_00760738(PalMultiplayerMenu *menu, s32 slot)
{
    char text[0x100];
    void *dialog;
    s32 current = *(((PalMenuState *)D_002234A4)->f34);
    u8 use_primary = 0;

    if (current != -1)
        use_primary = current == D_003B1738[0];
    if (use_primary) {
        s32 id = ((s32 *)(D_0021E070 + 0x174))[slot];
        s32 selected = id == -1 ? D_003B1738[0] : func_L00_00710148(id);
        if (selected != -1) {
            const char *format = func_0045E850(0x3100);
            char (*names)[16] = (char (*)[16])D_0021E070;
            func_0011D920(text, format, names[slot]);
        } else {
            goto alternate;
        }
        dialog = D_00220DD4;
    } else {
alternate: {
        const char *format = func_0045E850(0x3101);
        u8 *base = D_0021E070;
        func_0011D920(text, format, (char *)(base + slot * 0x10));
        dialog = D_00220DD4;
        }
    }
    if (func_L00_0071D890(0.6f, dialog, (s32)func_0045E850(0x3102), (s32)text,
                         3, NULL, 0, 0) == 1) {
        D_0021E070[slot + 0x10E] = 5;
        func_0015F3C8(((s32 *)(D_0021E070 + 0x174))[slot]);
    }
}
