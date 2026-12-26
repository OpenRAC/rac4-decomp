#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 math_atan2_pal(f32, f32);
extern u8 *moby_spawn_pal(s32 arg0, s32 arg1);
extern void moby_damage_sphere(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void *moby_get_damage_vars(void *);
extern void charge_projectile_compute_path_lengths(void *);

/* Spawns projectile object 0x1D26 (probably) for an owner: copies the position and velocity,
   points it along the velocity and stores its tuning values. A fourth value, if not zero,
   replaces the one read from the owner's record. */
void *charge_projectile_spawn(void *owner, vu0_q *velocity, vu0_q *position, s32 arg3, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3)
{
    u8 *shot;
    u8 *vars;
    void *p;
    f32 f20;
    f32 f70;
    u8 b30;

    shot = moby_spawn_pal(0x1D26, 0x40);
    if (shot != 0) {
        b30 = *(u8 *)((u8 *)owner + 0x30);
        *(void **)(shot + 0xB8) = owner;
        *(u8 *)(shot + 0x30) = b30;
        f70 = *(f32 *)(shot + 0x70) * 0.5f;
        *(u16 *)(shot + 0x32) = *(u16 *)((u8 *)owner + 0x32);
        *(u8 *)(shot + 0x31) = 1;
        *(u8 *)(shot + 0x20) = 0;
        vars = *(u8 **)(shot + 0xAC);
        *(u64 *)(shot + 0x38) = *(u64 *)((u8 *)owner + 0x38);
        *(f32 *)(shot + 0x70) = f70;
        f20 = 2.0f;
        *(vu0_q *)(shot + 0x10) = *position;
        *(vu0_q *)(vars + 0x30) = *velocity;
        *(f32 *)(shot + 0xF8) = math_atan2_pal(vec_x(*velocity), vec_y(*velocity));
        *(vu0_q *)vars = *(vu0_q *)(shot + 0x10);
        *(u8 *)(shot + 0x20) = 3;
        *(s32 *)(vars + 0x18) = 0x11;
        if (*(void **)(shot + 0xB8) != 0) {
            p = moby_get_damage_vars(*(void **)(shot + 0xB8));
            if (p != 0)
                f20 = (f32)*(u8 *)((u8 *)p + 0xA);
        }
        if (fparg3 != 0.0f) {
            f20 = fparg3;
            *(f32 *)(vars + 0x10) = f20;
        }
        moby_damage_sphere(*(void **)(shot + 0xB8), *(vu0_q *)(shot + 0x10), 1, 0, 2.0f, f20, 1.0f, 1, 0);
        *(f32 *)(vars + 0x1C) = fparg0;
        *(f32 *)(vars + 0x24) = fparg1;
        *(f32 *)(vars + 0x28) = fparg2;
        *(s32 *)(vars + 0x2C) = arg3;
        if (arg3 != 0)
            charge_projectile_compute_path_lengths(shot);
    }
    return shot;
}
