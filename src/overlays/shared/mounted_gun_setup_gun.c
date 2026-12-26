#include "pal/object_data.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x30];
    void (*func30)(void *, s32);
} Ops;

typedef struct {
    u8 pad0[0x1A];
    s16 unk1A;
    s16 unk1C;
    u8 pad1E[0x3E - 0x1E];
    u8 unk3E;
    u8 pad3F;
    s32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
} Cfg;

typedef struct {
    u8 pad0[0xC];
    u8 *unkC;
    u8 pad10[0x2C - 0x10];
    u8 *unk2C;
    u8 pad30[0x7C - 0x30];
    s16 unk7C;
} Sub;

extern u8 *moby_get_damage_vars(void *);
extern u8 *func_0053CC88(void *);
extern void moby_set_interact_record(void *, s32, s32, s32, s32);

/* Sets up the moby held at pvar 0x1D8: its damage block (health at least 100 by default), its
   targeting settings and, when it has one, its extra record; also copies three color bytes to
   it. */
void mounted_gun_setup_gun(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *damage_vars;
    u8 *other_info;
    Cfg *cfg;
    s32 max_health;
    u8 *extra;
    u8 *mount;

    damage_vars = moby_get_damage_vars(*(void **)(vars + 0x1D8));
    mount = *(u8 **)(vars + 0x1D8);
    if (*(s16 *)(mount + 0xBC) == 0x2722) {
        Sub *p = *(Sub **)(mount + 0xAC);
        p->unkC = (u8 *)p + 0xE0;
        p->unk2C = (u8 *)p + 0x170;
        p->unk7C = 8;
    }
    other_info = (u8 *)(u32)moby_pvar_header_word0c(*(void **)(vars + 0x1D8));
    (*(Ops **)(vars + 0x204))->func30(*(void **)(vars + 0x1D8), 0);
    cfg = (Cfg *)(u32)moby_pvar_header_word0c(*(void **)(vars + 0x1D8));
    cfg->unk40 = 1;
    cfg->unk1C = 3;
    cfg->unk48 = 30.0f;
    cfg->unk1A = 7;
    cfg->unk3E = 20;
    cfg->unk44 = 1.0f;
    cfg->unk4C = 15.0f;
    if (*(s32 *)(vars + 0x1C4) == -1 && *(s32 *)(vars + 0x1C8) == -1 &&
        *(s32 *)(other_info + 0x30) != -1) {
        *(s32 *)(vars + 0x1C4) = *(s32 *)(other_info + 0x30);
        *(s32 *)(vars + 0x1C8) = *(s32 *)(other_info + 0x30);
    } else if (*(s32 *)(vars + 0x1C4) == -1) {
        if (*(s32 *)(vars + 0x1C8) != *(s32 *)(vars + 0x1C4)) {
            *(s32 *)(vars + 0x1C4) = *(s32 *)(vars + 0x1C8);
        }
    } else if (*(s32 *)(vars + 0x1C8) == -1) {
        *(s32 *)(vars + 0x1C8) = *(s32 *)(vars + 0x1C4);
    }
    moby_set_interact_record(*(void **)(vars + 0x1D8), 4, 1, 1, 0);
    extra = func_0053CC88(*(void **)(vars + 0x1D8));
    if (*(s32 *)(vars + 0x54) < 2) {
        *(s32 *)(vars + 0x54) = 100;
    }
    max_health = *(s32 *)(vars + 0x54);
    *(s32 *)(damage_vars + 4) = max_health;
    *(f32 *)(damage_vars + 0) = max_health;
    if (extra != NULL) {
        *(f32 *)(extra + 0x2E8) = *(f32 *)(damage_vars + 0);
        *(f32 *)(extra + 0x2EC) = *(s32 *)(damage_vars + 4);
    }
    damage_vars[8] = vars[0x58];
    damage_vars[9] = vars[0x59];
    damage_vars[10] = vars[0x5A];
    *(s32 *)(vars + 0x1EC) = *(s16 *)(vars + 0x1FA) * 60.0f;
}
