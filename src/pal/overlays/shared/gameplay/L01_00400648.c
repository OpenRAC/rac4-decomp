/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad000[0x15A];
    s16 f15A;
    u8 pad15C[3];
    u8 f15F;
    u8 pad160[0x22C - 0x160];
    u8 f22C;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[4];
    s16 fB4;
    u8 padB6[6];
    s16 oclass;
} Moby;

typedef struct {
    u8 pad000[0x301];
    u8 f301;
    u8 pad302[2];
} Slot;

typedef struct {
    u8 unused[0x170];
    u8 *f170;
} Sheets;

typedef struct {
    void (*spawn)(vu0_q *, s32, s32);
} Hook;

extern Slot level_progress[];
extern s32 current_level;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern u8 D_00171BDE[];
extern s32 D_L01_003A4E50[];
extern u8 *D_003367B8[];
extern Sheets D_00298A58;
extern u8 D_L00_00222390[8];

extern void func_00473F30(Moby *, s32, s32);
extern f32 func_00472F10(f32, f32);
extern u8 *func_00493A18(vu0_q *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern void func_00495728(vu0_q *, vu0_q *, s32, f32);
extern s32 func_00540DD8(void);
extern s32 func_L01_00594638(Moby *, s32 *);
extern Hook *func_0046DD08(s32, s32, s32);

/* Gives out what a broken crate holds: bolts and the doubled-bolts timer with its sparks for class 0x1F7, a
   health boost for class 0x1FA, or pickups of the chosen weapon's ammo. */
void func_L01_00400648(Moby *moby) {
    Vars *vars;
    s32 kind;
    u8 *particle;
    f32 size;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 count;
    s32 total;
    Hook *hook;
    s32 bolts;
    s32 busy;
    vu0_q position;
    vu0_q spot;
    vu0_q aim;

    vars = moby->vars;
    kind = vars->f15A == 0;
    if (moby->oclass == 0x1F5 || moby->oclass == 0x200 || moby->oclass == 0x1F7 || moby->oclass == 0x1FA ||
        moby->oclass == 0x1FF) {
        kind = 0;
    }
    if (kind != 0) {
        return;
    }
    if (moby->oclass != 0x1F5 && moby->oclass != 0x200) {
        if (moby->oclass == 0x1F7) {
            if (vars->f22C != 0) {
                Slot *slot = &level_progress[(current_level - 1) % 20];

                slot->f301 |= 1 << vars->f22C;
            }
            bolts = D_L01_003A4E50[current_level];
            if (D_00171BDE[0] + 1 >= 2) {
                bolts *= D_00171BDE[0] + 1;
            }
            func_00473F30(moby, bolts, 0x14);
            *(s16 *)(D_003367B8[0] + 0x41C) = 150;
            if (D_0021EE54 == 0 && D_0021EE58 == 1) {
                *(s16 *)(D_003367B8[1] + 0x41C) = 150;
            }
            position = moby->position;
            position = vu0_add_z(position, vu0_const_x(0x3F000000));
            size = 157500.0f;
            for (i = 0; i < 2; i++) {
                particle = func_00493A18(&position, D_L00_00222390, 0x32, 6, 0x302030,
                                         (s32)func_00472F10(1.0f, -1.0f), size * 6.0f, 1000.0f, 0.0f, 0.0f, 0.0f);
                if (particle) {
                    particle[2] = D_00298A58.f170[1];
                }
            }
            for (j = 0; j < 2; j++) {
                particle = func_00493A18(&position, D_L00_00222390, 0x32, 0x7F, 0x403040,
                                         (s32)func_00472F10(1.0f, -1.0f), size * 5.0f, 1000.0f, 0.0f, 0.0f, 0.0f);
                if (particle) {
                    particle[2] = D_00298A58.f170[0];
                }
            }
            for (k = 0; k < 30; k++) {
                func_00473078(&spot, 1.5f, 2.0f);
                {
                    vu0_q middle = position;
                    spot = vu0_add_xyz(spot, middle);
                    aim = vu0_sub_xyz(middle, spot);
                }
                aim = vu0_resize_at(&aim, 0.40000004f);
                func_00495728(&spot, &aim, 0x25, 5.0f);
            }
        } else if (moby->oclass == 0x1FA) {
            D_003367B8[0][0x2FB8] = 0;
            if (D_0021EE54 == 0 && D_0021EE58 == 1) {
                D_003367B8[1][0x2FB8] = 1;
            }
        } else {
            kind = vars->f15F;
            busy = func_00540DD8();
            if (busy == 0) {
                total = func_L01_00594638(moby, &kind);
                total = total > 0 ? total : 1;
                count = total;
                hook = func_0046DD08(0xAE0, 0, 4);
                if (hook && hook->spawn) {
                    for (n = 0; n < count; n++) {
                        hook->spawn(&moby->position, -1, -1);
                    }
                }
            }
        }
    }
    if (moby->fB4 != 0) {
        moby->fB4 = 0;
    }
}
