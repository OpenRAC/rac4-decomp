#include "moby_lifecycle.h"
#include "names/game.h"

typedef struct Type1 {
    u8 pad0[6];
    u8 unk6;
    u8 pad7[7];
    u8 unkE;
    u8 unkF;
    s32 unk10;
    u8 pad14[0x10];
    f32 unk24;
    u8 pad28[0x18];
    s32 unk40;
} Type1;

typedef struct Type0 {
    u8 pad0[0x22];
    u8 unk22;
    u8 pad23;
    Type1 *unk24;
    u8 pad28[0xC];
    u16 unk34;
    u8 pad36[0x20];
    u8 unk56;
    u8 pad57[9];
    s32 unk60;
    u8 unk64;
    u8 unk65;
    u8 unk66;
    u8 pad67[9];
    f32 unk70;
    u8 pad74[2];
    u8 unk76;
    u8 unk77;
    f32 unk78;
    f32 unk7C;
    u8 pad80[0x18];
    s32 unk98;
    u8 pad9C[0x20];
    s16 unkBC;
} Type0;

extern u8 D_243750[];
extern Type1 *D_242C00[];
void moby_set_anim_frame(Type0 *, s32, f32);
void moby_update_bounds(Type0 *);

/* Changes a moby's class, taking the new class's animation, scale and flags; returns 0 if it
   already has that class. */
s32 moby_change_class(Type0 *moby, s32 class_id) {
    Type1 *t;
    Type1 *t2;

    if (moby->unkBC == class_id) {
        return 0;
    }
    moby->unkBC = class_id;
    moby->unk22 = D_243750[(s16)class_id];
    moby->unk24 = D_242C00[moby->unk22];
    moby_set_anim_frame(moby, 0, 0.0f);
    t = moby->unk24;
    moby->unk64 = t->unkE;
    moby->unk65 = 0xFF;
    moby->unk70 = t->unk24;
    if (moby->unk98 != 0) {
        moby->unk98 = t->unk10;
    }
    moby->unk56 = 0xFF;
    t2 = moby->unk24;
    if (t2 != 0) {
        if (t2->unk40 != 0) {
            moby->unk34 |= 0x10;
            moby->unk60 = t2->unk40;
        }
        if (moby->unk24->unkF == 0) {
            moby->unk34 &= ~0x400;
        } else {
            moby->unk76 = 0x18;
            moby->unk78 = 0.0f;
            moby->unk34 |= 0x400;
            moby->unk7C = 0.0f;
            moby->unk77 = 0;
        }
        if (moby->unk24->unk6 != 0) {
            moby->unk66 = 0x18;
        }
    }
    moby_update_bounds(moby);
    return 1;
}
