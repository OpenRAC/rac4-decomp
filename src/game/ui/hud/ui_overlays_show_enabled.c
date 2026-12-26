#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern char ui_overlay_slots_short[];
extern char ui_overlay_handlers[];

/* Runs the callbacks of an entry's enabled slots once, then records the flags. */
void ui_overlays_show_enabled(s32 arg0)
{
    u8 *e;
    u8 *cb;
    s32 i;
    void (*fn)(s32);

    e = ui_overlay_slots_short + arg0 * 16;
    if (e[0] == 0) {
        e[0] = 1;
        cb = ui_overlay_handlers;
        i = 0;
        do {
            if ((*(s32 *)(e + 4) >> i) & 1) {
                fn = *(void (**)(s32))(cb + 4);
                if (fn != NULL) {
                    fn(arg0);
                }
            }
            i++;
            cb += 12;
        } while (i < 11);
        *(s32 *)(e + 0xC) = 0;
        *(s32 *)(e + 8) = *(s32 *)(e + 4);
    }
}
