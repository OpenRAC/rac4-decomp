#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x10];
    u128 f10;
} Target004C5600;

typedef struct {
    u8 pad000[0x50];
    u128 f50;
    s32 f60;
    u8 pad064[0x74 - 0x64];
    s32 f74;
    u8 pad078[0xA0 - 0x78];
    Target004C5600 *fA0[1];
    u8 pad0A4[0x348 - 0xA4];
    f32 health;
    u8 pad34C[0x38F - 0x34C];
    u8 f38F;
    u8 pad390[0x48A - 0x390];
    u8 f48A;
    u8 pad48B[0x4B0 - 0x48B];
    s32 f4B0;
    u8 pad4B4[9];
    u8 f4BD;
    u8 pad4BE[0x4E0 - 0x4BE];
    u128 f4E0;
} Data004C5600;

typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Data004C5600 *fAC;
} Obj004C5600;

extern int moby_handle_hit(void *);
extern s32 sound_play_moby(int, int, void *);
extern int func_L01_004C5168(void *);
extern int func_L01_00598028(void *, f32, f32, f32);
extern void func_L00_005F15B8(void *);
extern int func_L01_005A5EB0(void *);
extern int func_00453CE8(s32 *);

/* Per-frame update outside states 8, 9 and 11: plays hit sounds, blows up when health is 0
   (returns 1), and stores the target's position at pvar 0x4E0. */
int func_L01_004C5600(Obj004C5600 *moby)
{
    Data004C5600 *pvars = moby->fAC;
    Target004C5600 *target;

    int hit_status;
    pvars->f48A = 0;
    if (moby->f20 == 11 || moby->f20 == 9 || moby->f20 == 8)
        return 0;
    pvars->f4BD = 0;
    hit_status = moby_handle_hit(moby);
    if (hit_status == 2)
        sound_play_moby(5, 0, moby);
    else if (hit_status >= 2)
        sound_play_moby(0, 0, moby);
    if (pvars->health <= 0.0f) {
        func_L01_004C5168(moby);
        return 1;
    }
    func_L01_00598028(moby, 32.0f, -1.0f, 0.0f);
    func_L00_005F15B8(moby);
    func_L01_005A5EB0(moby);
    if (pvars->f60 != 0) {
        pvars->f4E0 = pvars->f50;
        pvars->f4BD = 1;
    } else if (pvars->f74 >= 0 && (target = pvars->fA0[pvars->f74]) != NULL) {
        pvars->f4E0 = target->f10;
        pvars->f4BD = 1;
    }
    if (pvars->f4B0 >= 0) {
        if (func_00453CE8(&pvars->f4B0) != 0) {
            pvars->f38F = 0;
            pvars->f4B0 = -1;
        }
    }
    return 0;
}
