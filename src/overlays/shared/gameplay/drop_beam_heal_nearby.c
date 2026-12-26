#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    char pad0[0x408];
    s16 f408;
    char pad40A[0x266D - 0x40A];
    u8 is_local;
    char pad266E[0x2DF0 - 0x266E];
    void *vehicle;
    char pad2DF4[0x2F24 - 0x2DF4];
    f32 max_health;
    char pad2F28[0x31F0 - 0x2F28];
} Hero;

s32 coll_test_sphere(void *, s32, void *, s32, f32);
s32 func_L00_006A92C8(void *);
s32 *func_005CEC98(void *);
void func_L00_006AC8E8(void *, f32);
void *func_00616C98(void *);
void func_L00_006EF5C0(void *, u32, s32, s32);
extern s32 guber_uid_type_shift_l41;
extern s32 guber_uid_type_mask_l41;
extern void *coll_sphere_hits[];
extern Hero local_heroes[];
extern u8 online_session_state_short[];
extern s32 *hero_count_ptr;

/* Finds mobys within the pvar radius and, for each hero (or vehicle or bike they ride), passes
   the hero's maximum health to a health routine; also resets vehicles near it and sends them
   event 7. */
void drop_beam_heal_nearby(u8 *moby) {
    s32 count;
    s32 i;
    s32 j;
    s32 found;
    s32 *p;
    Hero *hero;
    Hero *rider;
    u8 *vehicle;
    Hero *first_seat;
    Hero *second_seat;

    count = coll_test_sphere(moby + 0x10, 1, moby, 0, *(f32 *)(*(u8 **)(moby + 0xAC) + 0xC));
    if (count == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        if (func_L00_006A92C8(coll_sphere_hits[i]) != 0) {
            p = func_005CEC98(coll_sphere_hits[i]);
            hero = 0;
            if (p != 0) {
                hero = ((u32)(*p & guber_uid_type_mask_l41) >> guber_uid_type_shift_l41) == 0 ? (Hero *)p : 0;
            }
            if (hero != 0 && hero->is_local != 0) {
                hero->f408 = 0;
                func_L00_006AC8E8(hero, hero->max_health);
            }
            continue;
        }
        if (*(s16 *)((u8 *)coll_sphere_hits[i] + 0xBC) == 0xE7D) {
            found = 0;
            j = 0;
            rider = local_heroes;
            while (j < *hero_count_ptr) {
                if (rider->vehicle == coll_sphere_hits[i]) {
                    rider->f408 = 0;
                    func_L00_006AC8E8(rider, rider->max_health);
                    found = 1;
                    break;
                }
                j++;
                rider = &local_heroes[j];
            }
            if (found) {
                continue;
            }
        }
        vehicle = func_00616C98(coll_sphere_hits[i]);
        if (vehicle == 0) {
            continue;
        }
        if ((*(u8 **)(vehicle + 0x2B0))[0x67] != 0) {
            continue;
        }
        first_seat = *(Hero **)(vehicle + 0x2B8);
        if (first_seat == 0 || first_seat->is_local == 0) {
            second_seat = *(Hero **)(vehicle + 0x2BC);
            if (second_seat == 0 || second_seat->is_local == 0) {
                if (first_seat != 0) {
                    continue;
                }
                if (second_seat != 0) {
                    continue;
                }
                if (online_session_state_short[0x250] == 0) {
                    continue;
                }
            }
        }
        *(s32 *)(vehicle + 0x2E8) = 0;
        func_L00_006EF5C0(vehicle, 0xFFFFFFFF, 7, -1);
    }
}
