#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));
void beam_weapon_collect_targets(void *, void *, u128);
void beam_weapon_draw(void);
void func_L00_005B0038(void *, void (*)(void), void *);
extern s32 draw_callbacks;
/* Updates the beam's ribbons toward the given position and queues the beam's draw callback for
   this frame. */
void beam_weapon_queue_draw(void *moby, u128 position) {
    void *vars;
    vars = *(void **)((u8 *)moby + 0xAC);
    beam_weapon_collect_targets(moby, (u8 *)vars + 0x60, position);
    func_L00_005B0038(&draw_callbacks, beam_weapon_draw, moby);
}
