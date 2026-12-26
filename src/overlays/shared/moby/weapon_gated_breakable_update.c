#include "pal/moby_hit_lookup.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
extern PalMobyHitRecord hit_records[];

typedef int u128 __attribute__((mode(TI)));

extern void moby_set_state(void *object, u8 state, s32 type);
extern void moby_delete(u8 *moby);
extern void moby_break_into_pieces(u8 *moby, s32 a1, u128 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7,
                          f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7,
                          s32 s0, s32 s1, s32 s2, s32 s3);

/* Sets state 1 when byte 0x20 is zero; if `moby_damage_get` finds a hit of type 0x2052 for the moby, calls `moby_break_into_pieces` and `moby_delete` on the moby. */
void weapon_gated_breakable_update(u8 *moby)
{
    u8 *hit;

    if (moby[0x20] == 0) {
        moby_set_state(moby, 1, -1);
    }
    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = moby_damage_get(moby, 0x0FFFFFFF, 0);
    }
    if (hit != NULL && *(u16 *)(hit + 0x2A) == 0x2052) {
        moby_break_into_pieces(moby, -1, 0, 0xFF, 0xB4, 0, 0, 0x23,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                      0, 3, 0, 0);
        moby_delete(moby);
    }
}
