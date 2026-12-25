#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Anim {
    u8 pad0[0x10];
    u8 x10;
    u8 x11;
    u8 x12;
} Anim;

typedef struct Sub98 {
    s16 x0;
    s16 x2;
} Sub98;

typedef struct Cls {
    u8 pad0[6];
    u8 x6;
    u8 pad7;
    u8 x8;
    u8 pad9;
    u8 xA;
    u8 padB;
    u8 xC;
    u8 padD;
    u8 xE;
    u8 xF;
    Sub98 *x10;
    u8 pad14[8];
    s32 *x1C;
    u8 pad20[4];
    f32 x24;
    u8 pad28[0x18];
    s32 x40;
    u16 x44;
    u8 pad46;
    u8 x47;
    Anim *x48;
} Cls;

typedef struct Moby {
    u8 pad0[0x20];
    u8 x20;
    u8 x21;
    u8 x22;
    u8 x23;
    Cls *x24;
    u8 pad28[4];
    u8 x2C;
    u8 x2D;
    u16 x2E;
    u8 pad30[4];
    u16 x34;
    u16 x36;
    u8 pad38[8];
    Anim *x40;
    u8 pad44[4];
    f32 x48;
    s16 x4C;
    u8 pad4E[6];
    u8 x54;
    u8 x55;
    u8 x56;
    u8 x57;
    s32 x58;
    u8 pad5C[4];
    s32 x60;
    u8 x64;
    u8 x65;
    u8 x66;
    u8 pad67[5];
    u8 x6C;
    u8 x6D;
    s16 x6E;
    f32 x70;
    u8 pad74[2];
    u8 x76;
    u8 x77;
    s32 x78;
    s32 x7C;
    u8 pad80[0x14];
    s16 x94;
    u8 pad96[2];
    Sub98 *x98;
    u8 pad9C[8];
    u8 xA4;
    u8 xA5;
    u8 xA6;
    u8 xA7;
    s32 xA8;
    u8 padAC[0x10];
    s16 xBC;
} Moby;

extern u8 moby_class_slot[];
extern s16 extra_class_ids[];
extern s32 D_00246050[];
extern s32 D_002430C0[];
extern Cls *extra_class_data[];

void joint_pool_free(void);
void moby_free_anim_layers(Moby *m);
void fill_words(void *p, s32 v, s32 n);
void func_0046E380(Moby *m);
void joint_pool_alloc(Moby *m);
void func_0046F6B8(Moby *m);

// Resets a moby slot for class id: clears it, keeps +0x2D, then fills the defaults from the class tables.
void moby_init(Moby *moby, s32 class_id, s32 is_new) {
    s32 ff;
    u8 generation;
    s32 t;
    Cls *c;
    Cls *c2;
    Cls *c3;
    Anim *a;
    u8 e;

    if (is_new == 0 && moby->x58 != 0) {
        joint_pool_free();
        moby_free_anim_layers(moby);
    }
    ff = 0xFF;
    if (moby->x20 == ff) {
        moby->x2D = 0;
    }
    generation = moby->x2D;
    fill_words(moby, 0, 0x100);
    moby->x2D = generation;
    t = moby_class_slot[class_id];
    moby->xBC = class_id;
    moby->x2C = ff;
    moby->x21 = ff;
    moby->x56 = ff;
    moby->x64 = ff;
    moby->x65 = ff;
    moby->x6D = ff;
    moby->x94 = 0;
    moby->x6C = 0;
    moby->x22 = t;
    moby->x23 = 0x80;
    moby->xA6 = 0x80;
    moby->x2E = 0x7F80;
    moby->x6E = -1;
    moby->xA7 = 0x80;
    moby->xA4 = 0x7F;
    moby->xA5 = 0x7F;
    func_0046E380(moby);
    if (extra_class_ids[moby->x22] != class_id) {
        moby->x24 = 0;
        moby->x34 |= 0x45;
        moby->x98 = 0;
        moby->xA8 = D_00246050[moby->x22];
        if (moby->xA8 == 0) {
            moby->x34 |= 2;
        }
        return;
    }
    moby->xA8 = D_002430C0[moby->x22];
    if (moby->xA8 == 0) {
        moby->x34 |= 2;
    }
    c = extra_class_data[moby->x22];
    moby->x24 = c;
    e = c->xE;
    moby->x64 = e;
    moby->x34 |= c->x44;
    moby->x98 = c->x10;
    moby->x70 = c->x24;
    if (c->xA != 0 && (s8)e >= 0) {
        moby->x65 = e * 2;
    }
    moby->x4C = 1;
    moby->x48 = 1.0f;
    moby->x57 = moby->x24->x8;
    if (moby->x57 != 0) {
        joint_pool_alloc(moby);
        c2 = moby->x24;
        if (c2->x1C == 0 || *c2->x1C == 0) {
            if (moby->x98 == 0 || moby->x98->x2 == 0) {
                moby->x55 |= 0x40;
            }
        }
    } else {
        moby->x48 = 0.0f;
        moby->x34 |= 0x40;
    }
    c2 = moby->x24;
    if (c2->x40 != 0) {
        moby->x34 |= 0x10;
        moby->x60 = c2->x40;
    }
    if (moby->x24->xF != 0) {
        moby->x76 = 0x18;
        moby->x34 |= 0x400;
        moby->x78 = 0;
        moby->x7C = 0;
        moby->x77 = 0;
    }
    if (moby->x24->x6 != 0) {
        moby->x66 = 0x18;
    }
    if (moby->x24->x48 != 0) {
        a = moby->x24->x48;
        moby->x40 = a;
        moby->x54 = 0;
        moby->x6C = a->x12;
        moby->x6D = a->x11;
        if (a->x10 >= 2) {
            moby->x34 &= 0xFFFD;
        }
        c3 = moby->x24;
        if (c3->xC == 1) {
            if (c3->x48->x10 < 2) {
                moby->x48 = 0.0f;
                if (*(s8 *)&c3->x48->x11 < 0) {
                    moby->x34 |= 0x40;
                }
            } else if (moby->xA8 == 0) {
                moby->x48 = 0.83333331f;
            }
        }
    }
    if (moby->x58 != 0) {
        func_0046F6B8(moby);
    }
    moby->x36 |= moby->x24->x47;
}
