#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    char pad0[0x408];
    s16 f408;
    char pad40A[0x266D - 0x40A];
    u8 f266D;
    char pad266E[0x2DF0 - 0x266E];
    void *f2DF0;
    char pad2DF4[0x2F24 - 0x2DF4];
    f32 f2F24;
    char pad2F28[0x31F0 - 0x2F28];
} Type1;

s32 coll_test_sphere(void *, s32, void *, s32, f32);
s32 func_L00_006A92C8(void *);
s32 *func_005CEC98(void *);
void func_L00_006AC8E8(void *, f32);
void *func_00616C98(void *);
void func_L00_006EF5C0(void *, u32, s32, s32);
extern s32 D_002204A0;
extern s32 D_002204A8;
extern void *D_00244DC0[];
extern Type1 D_00347AA0[];
extern u8 D_172160[];
extern s32 *hero_count_ptr;

/* Finds mobys within the pvar radius and, for each hero (or vehicle or bike they ride), passes
   the hero's maximum health to a health routine; also resets vehicles near it and sends them
   event 7. */
void func_L41_0044DDA0(u8 *moby) {
    s32 count;
    s32 i;
    s32 j;
    s32 found;
    s32 *p;
    Type1 *hero;
    Type1 *rider;
    u8 *vehicle;
    Type1 *first_seat;
    Type1 *second_seat;

    count = coll_test_sphere(moby + 0x10, 1, moby, 0, *(f32 *)(*(u8 **)(moby + 0xAC) + 0xC));
    if (count == 0) {
        return;
    }
    for (i = 0; i < count; i++) {
        if (func_L00_006A92C8(D_00244DC0[i]) != 0) {
            p = func_005CEC98(D_00244DC0[i]);
            hero = 0;
            if (p != 0) {
                hero = ((u32)(*p & D_002204A8) >> D_002204A0) == 0 ? (Type1 *)p : 0;
            }
            if (hero != 0 && hero->f266D != 0) {
                hero->f408 = 0;
                func_L00_006AC8E8(hero, hero->f2F24);
            }
            continue;
        }
        if (*(s16 *)((u8 *)D_00244DC0[i] + 0xBC) == 0xE7D) {
            found = 0;
            j = 0;
            rider = D_00347AA0;
            while (j < *hero_count_ptr) {
                if (rider->f2DF0 == D_00244DC0[i]) {
                    rider->f408 = 0;
                    func_L00_006AC8E8(rider, rider->f2F24);
                    found = 1;
                    break;
                }
                j++;
                rider = &D_00347AA0[j];
            }
            if (found) {
                continue;
            }
        }
        vehicle = func_00616C98(D_00244DC0[i]);
        if (vehicle == 0) {
            continue;
        }
        if ((*(u8 **)(vehicle + 0x2B0))[0x67] != 0) {
            continue;
        }
        first_seat = *(Type1 **)(vehicle + 0x2B8);
        if (first_seat == 0 || first_seat->f266D == 0) {
            second_seat = *(Type1 **)(vehicle + 0x2BC);
            if (second_seat == 0 || second_seat->f266D == 0) {
                if (first_seat != 0) {
                    continue;
                }
                if (second_seat != 0) {
                    continue;
                }
                if (D_172160[0x250] == 0) {
                    continue;
                }
            }
        }
        *(s32 *)(vehicle + 0x2E8) = 0;
        func_L00_006EF5C0(vehicle, 0xFFFFFFFF, 7, -1);
    }
}
