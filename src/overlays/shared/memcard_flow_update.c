#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
extern u8 *first_player_pad;
extern u8 input_idle_timeout_reached;
extern u8 D_0021DD2C;
s32 input_idle_timeout_countdown = 0;
u8 memcard_flow_finish_pending = 0;

extern void disc_read_update(f32 fparg0);
extern s32 func_005D6FC8(void);
extern void gui_manager_update_sources_level(void);
extern void func_L00_0061E1C0(s32 arg0);
extern s32 func_L00_0061F220(s32 arg0);
extern s32 func_L00_0061F240(s32 arg0);
extern void func_L00_0061F928(s32 arg0);
extern void func_L00_00626838(s32 arg0);
extern u8 func_L00_006268E8(s32 arg0);
extern void func_L00_0066B1A8(void);

/* Per-frame update: updates the GUI for each player, counts down 1800 frames since the last
   button press (`input_idle_timeout_reached` is set when it runs out) and, once func_005D6FC8 has returned 3,
   waits for player 0 to settle before closing the open slots and setting D_0021DD2C. */
void memcard_flow_update(void) {
    s32 i;
    s32 value;
    s32 slot;

    i = 0;
    gui_manager_update_sources_level();
    if (*hero_count_ptr > 0) {
        do {
            func_L00_0061E1C0(i);
            i++;
        } while (i < *hero_count_ptr);
    }
    func_L00_0061E1C0(4);
    func_L00_0066B1A8();
    disc_read_update(0.0f);
    if (*(s32 *)(first_player_pad + 0x1A0) != 0) {
        input_idle_timeout_countdown = 0x708;
    }
    if (--input_idle_timeout_countdown <= 0) {
        input_idle_timeout_countdown = 0;
        input_idle_timeout_reached = 1;
    } else {
        input_idle_timeout_reached = 0;
    }
    if (func_005D6FC8() == 3) {
        memcard_flow_finish_pending = 1;
    }
    if (memcard_flow_finish_pending != 0) {
        value = func_L00_0061F220(0);
        if (value == func_L00_0061F240(0)) {
            func_L00_0061F928(0);
            for (slot = 0; slot < 5; slot++) {
                if (func_L00_006268E8(slot) != 0) {
                    func_L00_00626838(slot);
                }
            }
            memcard_flow_finish_pending = 0;
            D_0021DD2C = 1;
        }
    }
}
