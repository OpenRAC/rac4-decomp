#include "common.h"

typedef struct {
    u8 pad0[0x70];
    s32 f70;
    s32 f74;
    u8 pad78[4];
    s32 f7C;
    u8 pad80[8];
    s16 f88;
    u8 pad8A[4];
    s16 f8E;
    u8 pad90[0x10];
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s16 fCC;
    s16 fCE;
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    u8 padE0[0x150];
} State;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    s32 f10;
} Pool;

typedef struct {
    u8 pad0[0x34];
    u16 f34;
} Obj;

typedef struct {
    u8 pad0[8];
    Obj *f8;
} Holder;

typedef struct {
    s32 f0;
    s16 f4;
    u8 pad6[10];
} Playback;

typedef struct Player Player;
typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
} PlayerTable;

struct Player {
    u8 pad0[0x14];
    PlayerTable *f14;
    u8 pad18[0x2662 - 0x18];
    u8 f2662;
    u8 pad2663[0x2EF0 - 0x2663];
    s32 f2EF0;
};

extern s32 func_00138D70(s32);
extern void func_001634A8(s32 repeat);
extern void func_004494E8(s32, s32);
extern void func_00453608(void *, s32, s32);
extern void func_00453808(void *, const void *, u32);
extern void func_0045C8E8(void *q);
extern void func_0045DE88(void);
extern s32 func_00463AC0(s32, s32);
extern void func_00463B78(void);
extern void func_00463CB8(s32, s32);
extern s32 func_00463D70(s32);
extern void func_00463E08(void);
extern void func_00489458(s32);
extern s32 func_00489C28(s32 a0);
extern s32 func_00489FA0(void *manager, s32 wait, s32 timeout, void *callback, void *user);
extern u32 func_0048A170(s32 a0, s32 a1, s32 a2, u32 a3, s32 a4);
extern s32 func_0048A230(s32 unused0, s32 id, s32 *out);
extern s32 func_0048A290(s32 unused0, s32 id);
extern s32 func_0048A368(void *unused, s64 handle, f32 value);
extern void func_0048A498(s32 arg0, f32 dt);
extern s32 func_004E0858(void);
extern s32 func_004E2AF8(s32 arg0);
extern void func_004E49D0(void);
extern void func_004E55C0(s32 enabled);
extern void func_004E7638(void);
extern void func_00523780(Player *hero);

extern unsigned int D_00171C08[];
extern u8 D_00171D38[];
extern s32 D_00171FC8[];
extern s32 *D_0021DDA4;
extern s32 D_0021DDB4, D_0021DE10;
extern f32 D_0021DE04;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern f32 D_0021EE04;
extern s32 D_0021EE08;
extern f32 D_0021EE0C;
extern Playback D_206948[];
extern f32 D_2211D0[2];
extern s32 D_2211E0[2];
extern s32 D_2211F0;
extern s32 D_002211F4;
extern u8 D_22122C;
extern u8 D_22122D;
extern u8 D_22122E;
extern f32 D_221230;
extern f32 D_221234;
extern f32 D_221238;
extern f32 D_22123C;
extern s32 D_2214D0;
extern s32 D_221D84;
extern s32 D_221E28;
extern State D_237000;
extern u8 D_23A7C0[];
extern u8 D_23A800[];
extern Pool D_23AB00;
extern Holder D_23EE00[];
extern u8 D_326880[][0x40];
extern Player *D_3367B8[];

s32 D_002206E4 = 0;

/* Sets all six entries of D_00171FC8 to one value. */
static inline void fill_alpha(s32 value) {
    s32 i;
    for (i = 5; i >= 0; i--)
        D_00171FC8[i] = value;
}

/* D_0021DE10, lowered by 0x14 when D_0021EDD4 is clear and D_0021EDD8 is 1. */
static inline s32 current_id(void) {
    s32 id = D_0021DE10;
    if (!D_0021EDD4 && D_0021EDD8 == 1)
        id -= 0x14;
    return id;
}

/* Loads the level with the given id and waits for its first stream to finish. */
void func_004E5638(s32 arg0) {
    s32 status;
    s32 id;
    s32 r;
    s32 p;
    u32 size;

    if (*D_0021DDA4 >= 2) {
        func_004E49D0();
        D_221D84 = 0x10000;
    }
    if (arg0 >= 0)
        D_00171C08[(u32)arg0 >> 5] |= 1 << (arg0 & 0x1F);
    func_0045C8E8(D_23A800);
    id = func_004E2AF8(arg0);
    if (id < 0) {
        fill_alpha(0x400);
        return;
    }
    if (D_237000.f8E == 0) {
        func_00489458(0);
        func_00489C28(0);
    }
    func_00453608(&D_237000, 0, 0x230);
    func_00453608(D_23A7C0, 0, 0x40);
    {
        u8 *channel = D_326880[0];
        s32 i;
        for (i = 0; i < 7; i++) {
            func_00453608(channel, 0, 0x40);
            channel += 0x40;
        }
    }
    D_0021EE08 = 0;
    D_0021EE04 = 1.0f;
    D_237000.f70 = id;
    D_237000.f74 = 0;
    D_237000.f7C = 0;
    func_004494E8(2, 0);
    D_237000.fA0 = (D_237000.fB0 = D_23AB00.fC) + 0x20000;
    D_237000.fA4 = (D_237000.fB4 = D_23AB00.f10) + D_221E28;
    D_237000.fA8 = 0;
    D_237000.fAC = 0;
    D_237000.fBC = 0;
    D_237000.fB8 = 0;
    D_221E28 = 0x10000;
    D_23AB00.f10 = D_23AB00.fC + 0x10000;
    func_004E7638();
    func_0045DE88();
    {
        s32 i;
        for (i = 0; i < 4; i++) {
            D_2211D0[i] = 1.0f;
            D_2211E0[i] = 0;
        }
    }
    D_0021DDB4 = 2;
    D_237000.fC0 = D_22122C;
    D_237000.fC4 = D_22122D;
    D_237000.fC8 = D_22122E;
    D_237000.fD0 = D_221230;
    D_237000.fD4 = D_221234;
    D_237000.fD8 = D_221238;
    D_237000.fDC = D_22123C;
    D_0021EE0C = 0.0f;
    if (!D_0021EDD4) {
        s32 i = 0;
        Player *player = D_3367B8[0];
        do {
            if (player && player->f2EF0) {
                player->f14->f3C(player, 0x63, 2, 0, 1);
                player->f2662 = 1;
                func_00523780(player);
            }
            i++;
            player = D_3367B8[i];
        } while (i < 10);
    }
    if (D_23EE00[0].f8)
        D_23EE00[0].f8->f34 |= 1;
    D_2211F0 = 1;
    D_002211F4 = 0x34;
    if (D_206948[0].f4)
        func_00489C28(1);
    if (D_00171D38[6])
        func_00463CB8(current_id(), id);
    r = func_00463AC0(current_id(), id);
    {
        s32 q = D_237000.fA0;
        D_237000.fA8 = q;
        D_237000.fAC = q + 0x28000;
        D_237000.fA0 = q + 0x28000;
    }
    func_001634A8(1);
    func_00463D70(0);
    func_001634A8(1);
    if (r)
        func_00463B78();
    func_004E55C0(1);
    if (D_206948[0].f4)
        func_00489C28(1);
    D_237000.fAC = D_237000.fA0;
    func_00463E08();
    D_237000.fAC = D_237000.fA4 - (D_237000.fCC << 11);
    size = D_237000.fCE << 11;
    p = D_237000.fA8;
    D_237000.fA8 = D_237000.fAC - size;
    D_237000.fA4 = D_237000.fA8;
    func_00453808((void *)D_237000.fA8, (const void *)p, size);
    func_00463E08();
    D_221E28 = ((D_237000.fA4 - D_23AB00.fC) >> 1) & 0xFFFFFFF0;
    D_23AB00.f10 = D_23AB00.fC + D_221E28;
    func_004E7638();
    func_00489FA0(&D_2214D0, 1, 0x12C, 0, 0);
    D_002206E4 = func_0048A170((s32)&D_2214D0, D_237000.f70, 3, 0, 0);
    {
        s32 i;
        for (i = 5; i >= 0; i--)
            D_00171FC8[i] = 0x400;
    }
    {
        s32 i = 0;
        do {
            func_004E0858();
            func_00138D70(0);
            if (i++ > 300)
                break;
            func_0048A230((s32)&D_2214D0, D_002206E4, &status);
        } while (status != 4);
    }
    func_0048A368(&D_2214D0, D_002206E4, 0.75f);
    D_237000.f88 = 0;
    func_0048A290((s32)&D_2214D0, D_002206E4);
    func_0048A498((s32)&D_2214D0, D_0021DE04);
    func_00463D70(1);
    {
        s32 i;
        for (i = 0; D_237000.f88 < i; i--)
            func_00138D70(0);
    }
}
