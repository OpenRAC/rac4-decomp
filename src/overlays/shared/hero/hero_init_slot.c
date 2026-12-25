#include "common.h"

#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x2C];
    void (*f2C)(void *, s32, void *, void *, s32);
} Vtbl_4B5A10;

typedef struct {
    u8 pad0[0x551];
    u8 f551;
    u8 pad552[0x1A];
    void *f56C;
    void *f570;
    u8 pad574[0x4C];
} S_5C0;

typedef struct {
    u8 pad0[0x470];
} S_470;

typedef struct {
    u8 pad0[0x31F0];
} Player;

typedef struct {
    s32 a[3][4];
    s32 b[3][4];
    s32 c[3][4];
} S_171D50;

typedef struct {
    u8 pad0[0xA8];
    u8 fA8[16];
} S_171D38;

typedef struct {
    u8 pad0[0x10];
    s16 f10;
} S_171B40;

extern s32 func_0015C6E8(s32 arg0);
extern void func_0015FA68(s32, void *, void *, u8, s32, s32, s32, void *, f32);
extern void func_L00_006AC5B8(void *);
extern s32 func_L00_006CB868(void *, s32);
extern void func_L00_006D1630(void *, u8);
extern void *func_L00_006EBB80(void *arg0);
extern void func_L00_006F72D0();

extern s32 is_multiplayer;
extern s32 D_0021E6B8;
s32 D_00220690[2] = { 0 };
extern S_470 mp_players[];
extern u8 *hero_by_player[];
extern Player hero_list[];
extern Vtbl_4B5A10 hero_vtable[];
extern u8 D_004CEDF0[];
extern s32 D_1711D0[];
extern S_171B40 D_171B40[];
extern S_171D38 D_171D38[];
extern S_171D50 D_171D50[];
extern s32 D_171E00[3][10];
extern s32 D_171E78[3][10];
extern s32 D_171EF0[3][10];
extern S_5C0 D_1EE600[];

/* Sets up the hero record of one player slot. */
static __inline__ void init_player(u8 *s0, s32 arg0) {
    S_5C0 *a1;
    s32 i;
    s32 val;
    f32 fval;
    s32 idx4;
    vu0_q v;

    func_L00_006EBB80(s0);
    s0[0x2FEA] = arg0;
    *(Vtbl_4B5A10 **)(s0 + 0x14) = hero_vtable;
    (*(Vtbl_4B5A10 **)(s0 + 0x14))->f2C(s0, 0, s0 + 0xA0, s0 + 0xB0, arg0);

    s0[0x2FEA] = arg0;
    *(s32 *)(s0 + 0x2F10) = arg0;
    *(S_470 **)(s0 + 0x2EFC) = &mp_players[arg0];
    idx4 = arg0 * 4;
    a1 = &D_1EE600[idx4];
    *(S_5C0 **)(s0 + 0x2F00) = a1;

    if (is_multiplayer == 0 && D_0021E6B8 == 1 && arg0 == 1 && a1->f551 != 0) {
        *(S_5C0 **)(s0 + 0x2F00) = &D_1EE600[1];
    }

    *(void **)(s0 + 0x2EEC) = D_004CEDF0;
    (*(S_5C0 **)(s0 + 0x2F00))->f56C = (void *)func_L00_006F72D0;
    (*(S_5C0 **)(s0 + 0x2F00))->f570 = s0 + 0x2FEC;

    v = *(vu0_q *)(s0 + 0xA0);
    *(f32 *)(s0 + 0x2F04) = vec_x(v);
    *(f32 *)(s0 + 0x2F08) = vec_y(v);
    *(f32 *)(s0 + 0x2F0C) = vec_z(v);
    func_0015FA68(*(s32 *)(s0 + 0x2F10), s0 + 0xA0, s0 + 0xB0, s0[0x2EE4],
                  *(s32 *)(s0 + 0x2F14), *(s32 *)(s0 + 0x2318), idx4,
                  s0 + 0x2F28, *(f32 *)(s0 + 0x2E20));

    *(s32 *)(*(u8 **)(*(u8 **)(s0 + 0x2F28) + 4) + 0x38) = arg0;
    *(s32 *)(s0 + 0x0) = arg0;

    for (i = 0; i < 3; i++) {
        D_171E00[i][s0[0x2FEA]] = D_171D50->a[i][s0[0x2FEA]];
        D_171E78[i][s0[0x2FEA]] = D_171D50->b[i][s0[0x2FEA]];
        D_171EF0[i][s0[0x2FEA]] = D_171D50->c[i][s0[0x2FEA]];
    }

    if (D_171D38->fA8[s0[0x2FEA]] != D_1711D0[s0[0x2FEA]]) {
        D_171D38->fA8[s0[0x2FEA]] = D_1711D0[s0[0x2FEA]];
        func_L00_006D1630(s0, D_171D38->fA8[s0[0x2FEA]]);
        *(s32 *)(s0 + 0x1AE0) = 0;
    }

    *(s32 *)(s0 + 0x0) = func_0015C6E8(0);
    val = D_171B40->f10;
    if (val == 0) {
        val = 0x32;
    }
    fval = (f32)val;
    *(f32 *)(s0 + 0x2E20) = fval;
    *(f32 *)(s0 + 0x2F24) = fval;
    *(void **)(*(u8 **)(*(u8 **)(s0 + 0x2EF0) + 0xAC) + 0xE0) = s0;
    func_L00_006AC5B8(s0);

    if (is_multiplayer == 0 && D_0021E6B8 == 1 && arg0 == 1) {
        *(s16 *)(*(u8 **)(s0 + 0x2EF0) + 0x74) = arg0;
        *(s32 *)(s0 + 0x2F14) = 0;
        *(u16 *)(*(u8 **)(s0 + 0x2EF0) + 0x36) |= 0x8000;
        *(u16 *)(*(u8 **)(s0 + 0x2EF0) + 0x36) &= 0x87FF;
        func_L00_006CB868(s0, 3);
    }

    if (D_00220690[arg0] != 0) {
        func_L00_006CB868(s0, D_00220690[arg0]);
    }
    hero_by_player[arg0] = s0;
}

/* Initializes the hero in slot arg0: links its camera, pad and tables, sets position and health,
   copies the saved tables and registers it in the hero list. */
/* Initializes the player slot at `hero_list`[player], links its sub-structs, copies tables, and registers it in `hero_by_player`. */
void hero_init_slot(s32 player) {
    init_player((u8 *)&hero_list[player], player);
}
