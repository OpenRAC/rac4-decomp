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
    Seq *seq;
    f32 frame;
    f32 f8;
    u16 frame_duration;
    u8 padE[2];
    struct AnimBlend *next;
    u8 anim_id;
    u8 anim_flags;
    u8 f16;
    u8 f17;
    f32 blend_weight;
    f32 blend_step;
} AnimBlend;

typedef struct {
    u8 pad0[0x24];
    Class *cls;
    u8 pad28[0x36 - 0x28];
    u16 flags;
    u8 pad38[0x40 - 0x38];
    Seq *anim_seq;
    f32 anim_frame;
    f32 anim_speed;
    u16 frame_duration;
    u8 pad4E[2];
    AnimBlend *blend_list;
    u8 anim_id;
    u8 anim_flags;
    u8 pad56[0x6C - 0x56];
    u8 f6C;
    u8 f6D;
} Moby;

extern void *anim_layer_alloc(u8 *object);
extern void moby_play_anim_sounds(u8 *arg0, s32 arg1, u16 arg2);
extern void hero_cancel_weapon_action(u8 *arg0);
extern void hero_sync_slot3_anims(u8 *arg0, s32 arg1, s32 arg2, f32 arg3);
extern s32 func_00523090(u8 *arg0, s32 arg1);
extern s32 hero_default_blend_frames[2];

/* Switches the hero to an animation at a frame, blending from the previous one over the given
   number of frames (a negative value picks a default). Flag 8 suppresses animation sounds and
   flag 0x10 sets bit 2 of the moby's flags at 0x36. */
void hero_set_anim(u8 *hero, s32 anim_id, s32 frame, f32 blend_frames, s32 flags)
{
    Moby *moby;
    AnimBlend *blend;
    Seq *seq;

    if (blend_frames < 0.0f) {
        blend_frames = hero_default_blend_frames[*(s32 *)(hero + 0x650)];
    }
    moby = *(Moby **)(hero + 0x2EF0);
    blend = anim_layer_alloc((u8 *)moby);
    if (blend != NULL) {
        blend->next = moby->blend_list;
        moby->blend_list = blend;
        blend->seq = moby->anim_seq;
        blend->frame = moby->anim_frame;
        blend->f8 = 0.0f;
        blend->frame_duration = moby->frame_duration;
        blend->anim_id = moby->anim_id;
        blend->anim_flags = moby->anim_flags;
        blend->blend_step = 1.0f / blend_frames;
        blend->f16 = 0xFF;
        blend->blend_weight = 1.0f - blend->blend_step;
        blend->f17 = 0xFF;
    }
    moby->anim_id = anim_id;
    seq = moby->cls->seqs[anim_id];
    moby->anim_frame = frame;
    moby->anim_seq = seq;
    moby->anim_speed = 1.0f;
    moby->frame_duration = *(u16 *)(frame * 4 + (u32)seq + 0x20);
    *(f32 *)(hero + 0x640) = 1.0f;
    *(s32 *)(hero + 0x644) = (s16)moby->frame_duration;
    if (func_00523090(hero, anim_id) == 0) {
        (*(Moby **)(hero + 0x2EF0))->anim_flags |= 0x10;
        *(s32 *)(hero + 0x648) |= 0x10;
    } else {
        (*(Moby **)(hero + 0x2EF0))->anim_flags &= ~0x10;
        *(s32 *)(hero + 0x648) &= ~0x10;
    }
    if (frame >= 1 && frame < 12 && !(flags & 8)) {
        moby_play_anim_sounds((u8 *)moby, anim_id, frame);
    }
    moby->f6D = moby->cls->seqs[anim_id]->f11;
    moby->f6C = moby->cls->seqs[anim_id]->f12;
    if (flags & 0x10) {
        moby->flags |= 4;
    } else {
        moby->flags &= ~4;
    }
    if (*(s16 *)(hero + 0x2E2C) == 0) {
        hero_sync_slot3_anims(hero, anim_id, frame, blend_frames);
    }
    if (hero[0x2658] == 0 && anim_id != *(s32 *)(hero + 0x2DD4)) {
        hero_cancel_weapon_action(hero);
    }
}
