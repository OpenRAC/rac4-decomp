#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 D_0021E730;
extern u8 *hero_by_player[];
extern void pad_update_all(void);
extern void pad_reprocess_report_mp(u8 *);
extern void level_frame_update(void);
extern void pads_rumble_update(void);

/* Ends a frame's draw: when a global flag is set it makes one call, otherwise it makes a call
   for the object at +0x2F00 of each of ten records; then it makes a last draw call and updates
   rumble. */
void split_screen_frame_end(void) {
    if (D_0021E730 != 0) {
        pad_update_all();
    } else {
        u8 **slot = hero_by_player;
        u8 *record = hero_by_player[0];
        s32 i;

        for (i = 9; i >= 0; i--) {
            if (record != 0) {
                record = *(u8 **)(record + 0x2F00);
                if (record != 0) {
                    pad_reprocess_report_mp(record);
                }
            }
            record = *++slot;
        }
    }
    level_frame_update();
    pads_rumble_update();
}
