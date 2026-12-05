/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 30/204 (22 words differ). The screen and menu-state pointers exchange saved registers, as in the
 * other selection routine.
 * Uses typed screen fields and the shared menu global declaration. In mode 3 it refreshes the selected ID. It
 * sends a changed nonnegative ID when profile requests are enabled. The global and both call relocations
 * match, with pointer-returning declarations for the two request methods.
 * Run python3 tools/check_func.py --version pal func_L00_007294C0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_007294C0.c --diff.
 */
#include "common.h"

#include "pal/global_002234A4.h"

typedef struct SelectionList SelectionList;
typedef struct {
    u8 pad0[0xA8];
    s32 (*get_selected)(SelectionList *);
} SelectionMethods;

struct SelectionList {
    u8 pad0[0x58];
    const SelectionMethods *methods;
};

typedef struct {
    u8 pad0[0xBC];
    SelectionList *list;
    u8 padC0[0x170];
    s32 mode;
    u8 pad234[0x38];
    s32 ids[130];
    s32 previous_id;
    s32 selected_id;
} SelectionScreen;

typedef struct {
    u8 pad0[0x3D8];
    u8 block_requests;
} Profile;

typedef struct {
    u8 pad0[0x3C];
    Profile *profile;
    u8 pad40[0x1C];
    u8 *service;
} MenuState;

extern u8 *func_L00_0077BD18(u8 *service, s32 id);
extern u8 *func_L00_0077BAC0(u8 *service, s32 id);

void func_L00_007294C0(SelectionScreen *screen)
{
    const MenuState *state = D_002234A4;
    u8 *service = state->service;
    s32 id;

    if (screen->mode == 3 && screen->list->methods->get_selected(screen->list) >= 0) {
        s32 index = screen->list->methods->get_selected(screen->list);
        s32 *ids = screen->ids;
        screen->selected_id = ids[index];
    }
    if (!state->profile->block_requests &&
        (id = screen->selected_id) >= 0 && id != screen->previous_id) {
        func_L00_0077BD18(service, id);
        func_L00_0077BAC0(service, screen->selected_id);
        screen->previous_id = screen->selected_id;
    }
}
