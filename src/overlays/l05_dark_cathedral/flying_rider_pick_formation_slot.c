#include "common.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

extern s32 rand_below(s32);
extern f32 lerp_float(f32, f32, f32);

typedef struct {
    f32 yaw_fraction;
    f32 pitch_fraction;
    f32 distance_fraction;
} FormationSlot;

typedef struct {
    u8 *mobs[16];
    s32 count;
} MobList;

extern FormationSlot flying_rider_formation_slots[];

/* Gives the rider a formation slot from 0 to 3 that no other rider of its encounter holds (a
   random one if all are taken), then sets its distance, yaw and pitch offsets from that slot's
   table entry. */
void flying_rider_pick_formation_slot(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 pad[12];
    s32 free_slots;
    s32 free_count;
    u8 *encounter;
    MobList *members;
    s32 count;
    u8 **list;
    s32 pick;
    s32 i;
    s32 j;
    FormationSlot *slot;

    (void)pad;

    if (*(u8 *)(vars + 0x47E) == 0xFF) {
        free_slots = 0xF;
        free_count = 4;
        encounter = *(u8 **)(vars + 0x3C0);
        if (encounter != 0) {
            members = (MobList *)(encounter + 0xD0);
            for (i = 0; i < members->count; i++) {
                u8 *other = members->mobs[i];
                if (other != 0 && other != (u8 *)moby && *(s16 *)(other + 0xBC) == 0x2123) {
                    if (*(u8 *)(*(u8 **)(other + 0xAC) + 0x47E) != 0xFF) {
                        s32 s = *(u8 *)(*(u8 **)(other + 0xAC) + 0x47E);
                        if ((free_slots >> s) & 1) {
                            free_count--;
                            free_slots &= ~(1 << s);
                        }
                    }
                }
            }
        }

        if (free_count != 0) {
            pick = rand_below(free_count);
            for (j = 0; j < 4; j++) {
                if ((free_slots >> j) & 1) {
                    pick--;
                    if (pick < 0) {
                        *(u8 *)(vars + 0x47E) = (u8)j;
                        break;
                    }
                }
            }
        } else {
            *(u8 *)(vars + 0x47E) = (u8)rand_below(4);
        }
    }

    slot = &flying_rider_formation_slots[*(u8 *)(vars + 0x47E)];
    *(f32 *)(vars + 0x454) = lerp_float(12.0f, 15.0f, slot->distance_fraction);
    *(f32 *)(vars + 0x458) = lerp_float(-0.5235987901687622f, 0.5235987901687622f, slot->yaw_fraction);
    *(f32 *)(vars + 0x45C) = lerp_float(0.03490658476948738f, 0.1745329201221466f, slot->pitch_fraction);
}
