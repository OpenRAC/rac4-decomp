#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern u8 random_next_int(void);
extern s32 walker_is_sinking(const u8 *object, const u8 *owner);
extern void walker_update_body_lean(void *arg0, void *arg1);
extern void walker_emit_wreck_effects(u8 *arg0);
extern void walker_sink_wreck(void *arg0);
extern s32 vehicle_emit_wreck_effects(s32 a0, void *a1, s32 a2, void *a3);
extern u8 D_003AB940[];

/* Per-tick update of a walker: sinks a wreck, fires the legs effect while it is in the state 9
   and then runs the common vehicle step. */
void walker_update(u8 *moby) {
    u8 *vars;
    s32 vehicle;
    s32 v;

    vars = *(u8 **)(moby + 0xAC);
    vehicle = *(s32 *)(vars + 0x2E0);
    if (walker_is_sinking(moby, vars)) {
        walker_sink_wreck(*(void **)(vars + 0x2F4));
    }
    if (moby[0x67] == 9) {
        if (*(u8 **)(vars + 0x2F4) != 0) {
            v = random_next_int();
            if (v == v / 4 * 4) {
                walker_emit_wreck_effects(*(u8 **)(vars + 0x2F4));
            } else {
                vehicle_emit_wreck_effects(vehicle, moby, 9, D_003AB940);
            }
        } else {
            vehicle_emit_wreck_effects(vehicle, moby, 9, D_003AB940);
        }
    }
    walker_update_body_lean(moby, vars);
}
