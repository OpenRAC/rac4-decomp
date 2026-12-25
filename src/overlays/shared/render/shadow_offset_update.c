/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x2EF0];
    void *f2EF0;
} Player;

extern f32 shadow_offset[];
extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 math_atan2(f32, f32);
extern void func_L00_005E3688(void *, vu0_q *);
extern Player *func_L00_006A9190(s32);

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

/* Points the flat shadow offset along the direction of the first player's part, or straight down without one. */
void shadow_offset_update(void) {
    vu0_q direction;
    f32 angle;
    Player *player = func_L00_006A9190(0);

    if (player != 0 && player->f2EF0 != 0) {
        func_L00_005E3688(player->f2EF0, &direction);
    } else {
        direction = copy_xyz(direction, vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0xBF7D70A4, 0)));
    }
    angle = math_atan2(((f32 *)&direction)[0], ((f32 *)&direction)[1]);
    shadow_offset[0] = math_cos(angle) * 0.14f;
    shadow_offset[1] = math_sin(angle) * 0.14f;
    shadow_offset[2] = -0.99f;
}
