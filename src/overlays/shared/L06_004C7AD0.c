#include "common.h"
#include "pal/moby_hit_lookup.h"
extern PalMobyHitRecord D_0023EDC0[];
extern u8 *func_00474DD0(u8 *moby, s32 mask, s32 preserve);

typedef struct Part {
    u8 pad00[0x70];
    f32 f70;
} Part;

typedef struct Source {
    u8 pad00[0xBC];
    s16 fBC;
} Source;

typedef struct Hit {
    u8 pad00[0x20];
    Source *f20;
} Hit;

typedef struct Vars {
    u8 pad00[0xE0];
    Part *fE0[3];
    u8 fEC;
    u8 fED;
    u8 fEE;
    u8 padEF[9];
    s16 fF8;
} Vars;

typedef struct Moby {
    u8 pad00[0x2C];
    u8 f2C;
    u8 pad2D[0x43];
    f32 f70;
    u8 pad74[0x38];
    Vars *fAC;
} Moby;

extern void func_00482888(s32, s32, s32);
extern s32 func_L00_0061FCC0(void);
extern void func_L06_004C83E8(void *, s32, s32);
extern s32 func_004E1F90(s32, s32, void *);
extern void func_00476F88(u8 *object, s32 kind, s32 color, void *tint);
extern void func_004771B0(u8 *, s32);

// Clears the moby's hit slot; on a positive func_00482888 result, steps fEE up to the hitter's
// limit (scaling +0x70 by 0.97), then calls func_004E1F90 and returns 1 at fEE >= 6, else tints
// and refreshes the three parts and returns 0.
s32 func_L06_004C7AD0(Moby *moby) {
    Vars *vars = moby->fAC;
    Hit *hit;
    f32 out[4];
    Source *src;
    s32 n;
    s32 i;

    if (moby->f2C == 0xFF || (&D_0023EDC0[0] + moby->f2C)->moby != (u8 *)moby) {
        hit = NULL;
    } else {
        hit = (Hit *)func_00474DD0((u8 *)moby, 0x0FFFFFFF, 0);
    }
    moby->f2C = 0xFF;
    func_00482888((s32)moby, (s32)out, (s32)hit);
    if (0.0f < out[0]) {
        src = hit->f20;
        n = 0;
        if (src != NULL) {
            if (src->fBC == 0x2052 || src->fBC == 0x210D) {
                n = 6;
            } else if (src->fBC == 0x2038) {
                n = vars->fEE + 1;
            }
        }
        while (vars->fEE < n) {
            vars->fE0[vars->fF8]->f70 *= 0.97f;
            moby->f70 *= 0.97f;
            if (vars->fEC == 0) {
                func_L06_004C83E8((void *)func_L00_0061FCC0(), vars->fF8, vars->fEE);
            }
            vars->fEE++;
        }
        if (vars->fEE >= 6) {
            if (vars->fEC == 1) {
                func_004E1F90(4, 0, moby);
            } else if (vars->fEC == 2) {
                func_004E1F90(2, 0, moby);
            } else if (vars->fED == 0) {
                func_004E1F90(3, 0, moby);
            } else if (vars->fED == 1) {
                func_004E1F90(1, 0, moby);
            } else if (vars->fED == 2) {
                func_004E1F90(0, 0, moby);
            }
            return 1;
        }
        for (n = 0; n < 3; n++) {
            if (vars->fE0[n] != NULL) {
                func_00476F88((u8 *)vars->fE0[n], 1, 0x80, NULL);
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (vars->fE0[i] != NULL) {
            func_004771B0((u8 *)vars->fE0[i], 0);
        }
    }
    return 0;
}
