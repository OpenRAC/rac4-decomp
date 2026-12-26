#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
extern void pads_rumble_update(void);
extern void pad_reprocess_report_mp(u8 *entry);
extern void pad_update_all_ntsc(void);
extern void level_frame_update(void);
extern s32 D_L00_0021E7B0;
extern u8 *D_L00_00343E78[];

/* Ends a frame's draw: when a global flag is set it makes one call, otherwise it makes a call
   for the object at +0x2F00 of each of ten records; then it makes a last draw call and updates
   rumble. */
void split_screen_frame_end(void) {
    s32 i;
    u8 **p;
    u8 *e;
    if (D_L00_0021E7B0 != 0) {
        pad_update_all_ntsc();
    } else {
        p = D_L00_00343E78;
        e = *p;
        for (i = 0; i < 10; i++) {
            if (e != 0) {
                e = *(u8 **)(e + 0x2F00);
                if (e != 0) {
                    pad_reprocess_report_mp(e);
                }
            }
            e = *++p;
        }
    }
    level_frame_update();
    pads_rumble_update();
}
