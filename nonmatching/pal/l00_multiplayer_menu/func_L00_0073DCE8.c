/* Not matching yet. BYTES 44/396 (16 words differ).
 * Differing instruction offsets include 0xBC, 0xC4, 0x118, 0x11C and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_0073DCE8 nonmatching/pal/l00_multiplayer_menu/func_L00_0073DCE8.c --diff
 */
/* Interface research: the canonical func_L00_0071BB90 third parameter is s32.
 * Correcting the owner names and that signed reason gives SIZE 392/396 with
 * SN defaults. The -fno-schedule-insns2 diagnostic gives BYTES 27/396 only
 * with an incompatible unsigned reason declaration; it is not an ABI fix.
 */
#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"

typedef struct PalMenuItem PalMenuItem;
typedef struct {
    u8 pad[0x80];
    void (*f80)(PalMenuItem *item, s32 count, const char **labels);
    u8 pad84[0x1C];
    void (*fA0)(PalMenuItem *item, s32 enabled);
} PalMenuItemFunctions;

struct PalMenuItem {
    u8 pad[0x58];
    PalMenuItemFunctions *functions;
};

struct Type1 {
    u8 pad[0xB4];
    PalMenuItem *item;
    u8 padB8[0x188];
    s32 f240;
    u8 pad244[0x1C];
    u8 f260;
    u8 pad261[3];
    s32 f264;
    s32 f268;
    u8 f26C;
    u8 pad26D[3];
    s32 f270;
    u8 pad274[0x5C4];
    u8 f838;
    u8 pad839[0x5CB];
    u8 fE04;
};

typedef struct {
    const char *entries[4];
} PalMenuLabels;

extern void func_L00_0071F960(PalMultiplayerMenu *menu);
extern void func_L00_0071F9F8(PalMultiplayerMenu *menu, s32 a, u32 b);
extern void func_L00_0073E958(PalMultiplayerMenu *menu);
extern s32 func_00506000(s32 handle, s32 visible);
extern void func_L00_0071F230(PalMultiplayerMenu *menu);
extern s32 func_L00_007697C0(s32 identifier);
extern const char *func_0045E850(s32 id);
extern s32 func_L00_0076CA60(void *state, s32 a);

// Set up the menu state, visibility, and list of labels for the selected mode.
void func_L00_0073DCE8(PalMultiplayerMenu *menu)
{
    PalMenuItem *item;

    func_L00_0071F960(menu);
    func_L00_0071F9F8(menu, 0x16, 0xFFFFffffU);
    if (menu->f26C != 0)
        menu->f268 = 1;
    else
        menu->f268 = 4;
    func_L00_0073E958(menu);
    func_00506000(menu->f240 | 0x23, 0);
    func_00506000(menu->f240 | 0x21, 0);
    func_00506000(menu->f240 | 0x19, 0);
    func_00506000(menu->f240 | 0x18, 0);
    func_L00_0071F230(menu);
    func_L00_007697C0(0xBA);
    menu->item->functions->fA0(menu->item, 1);
    if (menu->f26C) {
        const char *label = func_0045E850(0xFCD);
        menu->item->functions->f80(menu->item, 1, &label);
    } else {
        PalMenuLabels copy;
        PalMenuLabels labels;

        labels.entries[0] = func_0045E850(0xFC1);
        labels.entries[1] = func_0045E850(0xFCD);
        labels.entries[2] = func_0045E850(0x10ED);
        labels.entries[3] = func_0045E850(0xFD0);
        item = menu->item;
        copy = labels;
        item->functions->f80(item, 4, copy.entries);
    }
    func_L00_0076CA60(*(void **)((u8 *)D_002234A4 + 0x3C), 0);
    menu->f270 = -1;
    menu->fE04 = 1;
    menu->f264 = -1;
    menu->f838 = 1;
    menu->f260 = 1;
}
