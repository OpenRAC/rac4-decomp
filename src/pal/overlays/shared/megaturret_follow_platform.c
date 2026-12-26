#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x70];
    s32 f70;
} Type2;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0xAC - 0x20];
    Type2 *fAC;
    u8 padB0[0xF0 - 0xB0];
    u8 fF0[0x10];
} Type1;

extern s32 current_level;
extern s32 D_00242458[];
extern void platform_move_pose(Type1 *, s32, u128, u8 *, u128 *, u8 *);
extern f32 collision_ground_height(u128, s32, s32, f32, f32);

/* Calls `platform_move_pose` on the object; in mode 7 calls `collision_ground_height` on its quad at 0x10, then clears fAC->f70 if D_00242458[0] is 0. */
void megaturret_follow_platform(Type1 *self) {
    Type2 *s1 = self->fAC;

    platform_move_pose(self, s1->f70, self->f10, self->fF0, &self->f10, self->fF0);
    if (current_level == 7) {
        collision_ground_height(self->f10, 0, 0, 0.5f, 32.0f);
        if (D_00242458[0] == 0) {
            s1->f70 = 0;
        }
    }
}
