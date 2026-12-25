#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 f0; u8 hide_pending; u8 pad2[2]; s32 requested; s32 shown; s32 hidden; } OverlaySlot;
typedef struct { s32 f0; void (*show)(s32); void (*hide)(s32); } OverlayHandlers;

extern void func_00497FE8(s32 arg0, s32 arg1);
extern s32 func_0049A068(s32 index);
extern s32 func_0049A3A8(s32 index);
extern s32 func_0049A3E0(s32 index);
extern void func_0049A810(s32 context);
extern void func_0049B148(s32 arg0, s32 arg1);
extern void func_005014B0(s32 a0);
extern s32 gui_context_current(void);
extern s32 func_00505C08(s32 arg0);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern OverlayHandlers D_003D8DE0[];
extern s32 ui_snap_frames;
extern OverlaySlot D_00306D20[];

/* Per-frame update of the current context's overlays: enters UI mode 2 when the player asks to
   pause, handles a pending hide-all, then runs the show or hide handler of each of 11 overlays
   whose requested bit changed. */
void func_0049A438(s32 arg0)
{
    s32 context = gui_context_current();
    OverlaySlot *slot = &D_00306D20[context];
    s32 changed;
    s32 i;
    OverlayHandlers *overlay;

    if (context == 0 && ui_snap_frames > 0) {
        ui_snap_frames--;
    }
    if (func_0049A3A8(context) && func_0049A3E0(context)) {
        if (is_online_game == 1) {
            func_0049B148(context, 1);
            func_00497FE8(context, 2);
        } else if (is_online_game != 0 || D_0021EDD8 != 1 || func_0049A3A8(context == 0)) {
            func_0049B148(0, 1);
            func_00497FE8(0, 2);
        }
    }
    if (slot->hide_pending) {
        func_0049A810(context);
        func_00505C08(func_0049A068(context));
        func_005014B0(arg0);
        slot->hide_pending = 0;
        return;
    }
    if ((slot->shown & ~slot->hidden) == slot->requested) {
        return;
    }
    changed = slot->shown ^ slot->requested;
    overlay = D_003D8DE0;
    for (i = 0; i < 11; i++, overlay++) {
        s32 bit = 1 << i;
        if (changed & bit) {
            if (slot->requested & bit) {
                slot->shown |= bit;
                if (overlay->show) {
                    overlay->show(context);
                }
            } else if (!(slot->hidden & bit)) {
                slot->hidden |= bit;
                if (overlay->hide) {
                    overlay->hide(context);
                }
            }
        }
    }
}
