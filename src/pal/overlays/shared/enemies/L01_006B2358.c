/* cflags: @divpad */
#include "common.h"
#include "pal/difficulty.h"
#include "names/pal/resident_data.h"

typedef struct Stats {
    f32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
} Stats;

typedef struct Obj {
    u8 pad0[0x2B0];
    void *f2B0;
    u8 pad2B4[0x318 - 0x2B4];
    f32 f318;
    f32 f31C;
    u8 pad320[0x338 - 0x320];
    f32 f338;
} Obj;

extern void *func_00476690(void *);
extern s32 func_0045CB50(void);
extern s32 D_0021E8A4;
extern s32 D_0021EC64;
extern s32 current_level;
extern f32 D_L01_003BACA0[];
extern f32 D_L01_003BAC20[];
extern f32 D_L01_003BDC30[][5];
extern f32 D_L01_003BD588[][9];

/* Stores v divided by float 2 of the difficulty entry and multiplied by the first float of the next entry. */
static inline void func_L01_006B2358_scale(f32 *dst, f32 v)
{
    f32 from = D_L01_003BD588[D_0021DF64][2];
    f32 to = D_L01_003BD588[D_0021DF64][9];

    *dst = v / from * to;
}

/* Clamps a level index to the last table row. */
static inline s32 func_L01_006B2358_row(s32 n)
{
    return n < 10 ? n : 9;
}

/* Sets an object's stats from the given values, scaled by the difficulty tables. */
void func_L01_006B2358(Obj *enemy, f32 health, f32 value_b, f32 value_c)
{
    Stats *damage_vars = func_00476690(enemy->f2B0);

    if (D_0021E8A4 == 1) {
        damage_vars->f4 = (s32)health;
        damage_vars->f0 = health;
        enemy->f318 = value_b;
        enemy->f31C = value_c;
        enemy->f338 = 1.0f;
        return;
    }
    if (damage_vars->f4 >= 2) {
        damage_vars->f0 = (f32)damage_vars->f4;
    } else {
        damage_vars->f0 = health;
        if (func_0045CB50() != 0) {
            damage_vars->f0 *= D_L01_003BACA0[(current_level - 1) % 20];
        }
        damage_vars->f4 = (s32)damage_vars->f0;
    }
    damage_vars->f4 = (s32)((f32)damage_vars->f4 * D_L01_003BDC30[func_L01_006B2358_row(D_0021EC64)][D_0021DF64]);
    if (damage_vars->f8 >= 2) {
        enemy->f318 = (f32)damage_vars->f8;
    } else {
        enemy->f318 = value_b;
        if (func_0045CB50() != 0) {
            enemy->f318 *= D_L01_003BAC20[(current_level - 1) % 20];
        }
    }
    if (damage_vars->f9 >= 2) {
        enemy->f31C = (f32)damage_vars->f9;
    } else {
        enemy->f31C = value_c;
        if (func_0045CB50() != 0) {
            enemy->f318 *= D_L01_003BAC20[(current_level - 1) % 20];
        }
    }
    func_L01_006B2358_scale(&enemy->f318, enemy->f318);
    func_L01_006B2358_scale(&enemy->f31C, enemy->f31C);
    func_L01_006B2358_scale(&enemy->f338, 1.0f);
    if (func_0045CB50() != 0) {
        enemy->f338 *= D_L01_003BAC20[(current_level - 1) % 20];
    }
}
