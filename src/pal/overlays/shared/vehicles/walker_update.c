#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 walker_is_sinking(u8 *, u8 *);
extern void walker_sink_wreck(s32);
extern s32 random_next_int(void);
extern void walker_emit_wreck_effects(s32);
extern void vehicle_emit_wreck_effects(s32, u8 *, s32, void *);
extern void walker_update_body_lean(u8 *, u8 *);
extern u8 D_003AB940[];

/* Per-tick update of a walker: sinks a wreck, fires the legs effect while it is in the state 9
   and then runs the common vehicle step. */
void walker_update(u8 *moby) {
    u8 *pv;
    s32 owner;
    s32 r;

    pv = *(u8 **)(moby + 0xAC);
    owner = *(s32 *)(pv + 0x2E0);
    if (walker_is_sinking(moby, pv) != 0) {
        walker_sink_wreck(*(s32 *)(pv + 0x2F4));
    }
    if (moby[0x67] == 9) {
        if (*(s32 *)(pv + 0x2F4) != 0) {
            r = random_next_int();
            if (r == r / 4 * 4) {
                walker_emit_wreck_effects(*(s32 *)(pv + 0x2F4));
            } else {
                vehicle_emit_wreck_effects(owner, moby, 9, D_003AB940);
            }
        } else {
            vehicle_emit_wreck_effects(owner, moby, 9, D_003AB940);
        }
    }
    walker_update_body_lean(moby, pv);
}
