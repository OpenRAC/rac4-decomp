/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x1B4];
    f32 effect_strength;
};
struct Type1 {
    char _p0[0xAC];
    Type2 *vars;
};

s32 func_L00_005B0038(void *, void *, void *);
extern s32 draw_callbacks_view[];
extern s32 beam_gun_arcs_update;
#define D_0022241C (D_0022241C_[0])

/* Stores the strength at pvars+0x1B4 and queues `beam_gun_arcs_update` to draw the effect. */
void beam_gun_arcs_queue(Type1 *moby, f32 strength) {
    moby->vars->effect_strength = strength;
    func_L00_005B0038(&draw_callbacks, &beam_gun_arcs_update, moby);
}
