/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u16 value, pad;
} Frame;

typedef struct {
    u8 pad0[0x11];
    u8 f11;
    u8 f12;
    u8 pad13[0x20 - 0x13];
    Frame frames[1];
} Seq;

typedef struct {
    u8 pad0[0x48];
    Seq *seqs[1];
} Class;

typedef struct AnimBlend {
    Seq *f0;
    f32 f4;
    f32 f8;
    u16 fC;
    u8 padE[2];
    struct AnimBlend *next;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
    f32 f18;
    f32 f1C;
} AnimBlend;

typedef struct {
    u8 pad0[0x24];
    Class *cls;
    u8 pad28[0x36 - 0x28];
    u16 f36;
    u8 pad38[0x40 - 0x38];
    Seq *f40;
    f32 f44;
    f32 f48;
    u16 f4C;
    u8 pad4E[2];
    AnimBlend *f50;
    u8 f54;
    u8 f55;
    u8 pad56[0x6C - 0x56];
    u8 f6C;
    u8 f6D;
} AnimMoby;

extern void *anim_layer_alloc(u8 *object);
extern void func_0047BF48(u8 *arg0, s32 arg1, u16 arg2);
extern void func_005168E0(u8 *arg0);
extern void func_00522D00(u8 *arg0, s32 arg1, s32 arg2, f32 arg3);
extern s32 func_00523090(u8 *arg0, s32 arg1);
extern s32 hero_default_blend_frames[2];

/* Switches the hero to an animation at a frame, blending from the previous one over the given
   number of frames (a negative value picks a default). Flag 8 suppresses animation sounds and
   flag 0x10 sets bit 2 of the moby's flags at 0x36. */
void hero_set_anim(u8 *hero, s32 anim_id, s32 frame, f32 blend_frames, s32 flags)
{
    AnimMoby *moby;
    AnimBlend *blend;
    Seq *seq;

    if (blend_frames < 0.0f) {
        blend_frames = hero_default_blend_frames[*(s32 *)(hero + 0x650)];
    }
    moby = *(AnimMoby **)(hero + 0x2EF0);
    blend = anim_layer_alloc((u8 *)moby);
    if (blend != NULL) {
        blend->next = moby->f50;
        moby->f50 = blend;
        blend->f0 = moby->f40;
        blend->f4 = moby->f44;
        blend->f8 = 0.0f;
        blend->fC = moby->f4C;
        blend->f14 = moby->f54;
        blend->f15 = moby->f55;
        blend->f1C = 1.0f / blend_frames;
        blend->f16 = 0xFF;
        blend->f18 = 1.0f - blend->f1C;
        blend->f17 = 0xFF;
    }
    moby->f54 = anim_id;
    seq = moby->cls->seqs[anim_id];
    moby->f44 = frame;
    moby->f40 = seq;
    moby->f48 = 1.0f;
    moby->f4C = *(u16 *)(frame * 4 + (u32)seq + 0x20);
    *(f32 *)(hero + 0x640) = 1.0f;
    *(s32 *)(hero + 0x644) = (s16)moby->f4C;
    if (func_00523090(hero, anim_id) == 0) {
        (*(AnimMoby **)(hero + 0x2EF0))->f55 |= 0x10;
        *(s32 *)(hero + 0x648) |= 0x10;
    } else {
        (*(AnimMoby **)(hero + 0x2EF0))->f55 &= ~0x10;
        *(s32 *)(hero + 0x648) &= ~0x10;
    }
    if (frame >= 1 && frame < 12 && !(flags & 8)) {
        func_0047BF48((u8 *)moby, anim_id, frame);
    }
    moby->f6D = moby->cls->seqs[anim_id]->f11;
    moby->f6C = moby->cls->seqs[anim_id]->f12;
    if (flags & 0x10) {
        moby->f36 |= 4;
    } else {
        moby->f36 &= ~4;
    }
    if (*(s16 *)(hero + 0x2E2C) == 0) {
        func_00522D00(hero, anim_id, frame, blend_frames);
    }
    if (hero[0x2658] == 0 && anim_id != *(s32 *)(hero + 0x2DD4)) {
        func_005168E0(hero);
    }
}
