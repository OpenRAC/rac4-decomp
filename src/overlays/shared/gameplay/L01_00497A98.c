#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2E20];
    f32 f2E20;
} Hero;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xBC - 0x21];
    s16 fBC;
    u8 padBE[0x100 - 0xBE];
} Target;

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Health;

typedef struct {
    u8 pad0[4];
    s32 f4;
    f32 f8;
    f32 fC;
    u8 pad10[4];
    s32 f14;
    u8 pad18[4];
    s32 f1C;
    s16 f20;
    u8 f22;
    u8 pad23[2];
    u8 f25;
    u8 f26;
    u8 f27;
    u8 pad28[3];
    u8 f2B;
    u8 f2C;
    u8 f2D;
    s16 f2E;
    u8 pad30[0x84 - 0x30];
    s32 f84;
    s32 f88;
    u8 pad8C[0x98 - 0x8C];
    u8 f98;
    u8 pad99[7];
    s32 fA0[64];
    s32 f1A0[64];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
} Moby;

extern Target *moby_array;
extern struct {
    s32 v;
} game_frame_count;

extern Hero *local_hero_get(s32);
extern Health *func_00476690(Target *);
extern s32 func_00472818(Target *);

/* Whether a counter of hits has what it waits for: enough hits, in all, within a time, by one player or by different ones, or the
 * end of one target. A hero whose health falls too low clears its record. */
s32 func_L01_00497A98(Moby *moby) {
    Vars *vars = moby->fAC;

    if (vars->f98 != 0) {
        return 0;
    }
    if (vars->f2D != 0 && (local_hero_get(0)->f2E20 < vars->f8 || local_hero_get(1)->f2E20 < vars->fC)) {
        s32 i;

        vars->f4 = 0;
        for (i = 0; i < 64; i++) {
            vars->fA0[i] = -1;
        }
        return 0;
    }
    if (vars->f26 != 0 && vars->f20 == 0) {
        s32 n = 0;
        s32 i;

        for (i = 1; i < 9; i++) {
            n += (vars->f88 >> i) & 1;
        }
        if (n < vars->f26) {
            return 0;
        }
    }
    if (vars->f25 != 0 && vars->f20 == 0) {
        s32 n = 0;
        s32 i;

        for (i = 1; i < 20; i++) {
            n += (vars->f84 >> i) & 1;
        }
        if (n < vars->f25) {
            return 0;
        }
    }
    if (vars->f20 != 0) {
        s32 players, teams, i;

        vars->f4 = 0;
        for (i = 0; i < 64; i++) {
            if (vars->fA0[i] != -1) {
                if ((s32)(vars->f20 * 60.0f) < game_frame_count.v - vars->fA0[i]) {
                    vars->fA0[i] = -1;
                    vars->f1A0[i] = 0;
                } else {
                    vars->f4++;
                }
            }
        }
        players = 0;
        teams = 0;
        if (vars->f25 != 0) {
            s32 j;

            vars->f84 = 0;
            for (j = 0; j < 64; j++) {
                if (vars->f1A0[j] != 0) {
                    players += ((vars->f84 >> vars->f1A0[j]) ^ 1) & 1;
                    vars->f84 |= 1 << vars->f1A0[j];
                }
            }
        } else if (vars->f26 != 0) {
            s32 j;

            vars->f88 = 0;
            for (j = 0; j < 64; j++) {
                if (vars->f1A0[j] != 0) {
                    teams += ((vars->f88 >> vars->f1A0[j]) ^ 1) & 1;
                    vars->f88 |= 1 << vars->f1A0[j];
                }
            }
        }
        if (vars->f4 >= vars->f14 && players >= vars->f25 && teams >= vars->f26) {
            return 1;
        }
    } else if (vars->f2B != 0) {
        s32 i;

        vars->f4 = 0;
        for (i = 0; i < 64; i++) {
            if (vars->fA0[i] != -1) {
                if (game_frame_count.v - vars->fA0[i] >= 16) {
                    vars->fA0[i] = -1;
                } else {
                    vars->f4++;
                }
            }
        }
        if (vars->f4 >= vars->f14) {
            return 1;
        }
    } else if (vars->f27 != 0 && vars->f2C == 0) {
        s32 most = 0;
        s32 i;

        for (i = 0; i < 20; i++) {
            if (most < vars->fA0[i]) {
                most = vars->fA0[i];
            }
        }
        if (most >= vars->f14) {
            return 1;
        }
    } else if (vars->f1C != -1) {
        if (vars->f22 != 0) {
            Health *health = func_00476690(&moby_array[vars->f1C]);

            if (health != 0 && health->f46 != 0 && health->f46 != 0xFF && health->f46 != vars->f22) {
                vars->f98 = 1;
                return 0;
            }
        }
        if (vars->f4 != 0) {
            return 1;
        }
        if (func_00472818(&moby_array[vars->f1C]) != 0) {
            return 1;
        }
        if (moby_array[vars->f1C].fBC == 0x20B5 && moby_array[vars->f1C].f20 == 3) {
            return 1;
        }
    } else if (vars->f2E != 0) {
        if (vars->f4 >= vars->f2E) {
            return 1;
        }
    } else if (vars->f4 >= vars->f14) {
        return 1;
    }
    return 0;
}
