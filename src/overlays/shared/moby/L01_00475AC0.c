/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[8];
    s32 fC;
    f32 f10[3];
    f32 f1C[3];
} Record;

typedef struct {
    u8 pad0[0x20];
    vu0_q f20;
} Holder;

typedef struct {
    u8 pad0[0x88];
    Holder *f88;
    f32 f8C;
    void *f90;
    f32 f94;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
    u8 padB0[0x20];
    vu0_q fD0;
} Moby;

extern s32 D_00220630;
extern s32 func_00511298(void *);
extern s32 func_L01_00478940(void);

/* Fills the record of a weapon in hand: its direction, its sound and the place of its mark. */
void func_L01_00475AC0(Moby *moby, Record *record) {
    if (record->f3 == 8) {
        Vars *vars = moby->fAC;
        vu0_q dir;
        f32 height;
        vu0_q zw;

        if (vars->f88 != NULL) {
            dir = vars->f88->f20;
        } else {
            dir = vu0_scale_xyz(moby->fD0, vu0_const_x(0xBF800000));
        }
        vec_unpack(record->f1C, dir);
        if (vars->f90 != NULL) {
            record->fC = func_00511298(vars->f90);
            height = func_L01_00478940();
            zw = vu0_load_z(vars->f94);
            vec_unpack(record->f10, vu0_join(vu0_pair_mixed(vars->f8C, height), zw));
        } else {
            record->fC = D_00220630;
        }
    }
}
