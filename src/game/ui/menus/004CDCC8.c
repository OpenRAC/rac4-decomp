#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 ui_list_update(void *);
extern void func_004CDEC8(void);
extern void func_004CDF08(void);
extern void func_004CDFE0(void);
extern void func_004CE130(void);
extern void func_005014B0(s32 a0);
extern s32 gui_context_current(void);
extern unsigned int tip_seen_bits[];
extern u8 tip_menu_screens[];

/* Per-frame update of the current player's tip list: first clears the seen bit set only for a
   replayed tip, then runs the screen state and redraws what the dirty bits 1, 2 and 4 ask for. */
void func_004CDCC8(s32 arg0) {
    s32 index = gui_context_current();
    s32 off = index * 0x280;
    s32 *screen = (s32 *)(tip_menu_screens + off);
    s32 *slot = (s32 *)(off + (tip_menu_screens + 0x27C));
    s32 id = *slot;

    if (id != -1) {
        if (id >= 0)
            tip_seen_bits[(unsigned int)id >> 5] &= ~(1u << (id & 31));
        *slot = -1;
    }
    switch (screen[0]) {
    case 1:
        screen[0] = 0;
        break;
    case 2:
        func_005014B0(arg0);
        break;
    case 0:
        func_004CE130();
        break;
    }
    if (screen[2] & 1)
        func_004CDEC8();
    if (screen[2] & 2)
        func_004CDF08();
    ui_list_update(screen + 0x210 / 4);
    if (screen[2] & 4)
        func_004CDFE0();
}
