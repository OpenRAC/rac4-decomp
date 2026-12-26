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
    Sub98 *collision_data;
    u8 pad14[8];
    s32 *x1C;
    u8 pad20[4];
    f32 scale;
    u8 pad28[0x18];
    s32 x40;
    u16 mode_flags;
    u8 pad46;
    u8 x47;
    Anim *first_sequence;
} Cls;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 group_index;
    u8 class_slot;
    u8 alpha;
    Cls *class_data;
    u8 pad28[4];
    u8 hit_slot;
    u8 x2D;
    u16 x2E;
    u8 pad30[4];
    u16 mode_flags;
    u16 x36;
    u8 pad38[8];
    Anim *anim_sequence;
    u8 pad44[4];
    f32 anim_speed;
    s16 x4C;
    u8 pad4E[6];
    u8 anim_id;
    u8 anim_flags;
    u8 bounds_anim_id;
    u8 joint_count;
    s32 joint_matrices;
    u8 pad5C[4];
    s32 tint_color;
    u8 x64;
    u8 x65;
    u8 x66;
    u8 pad67[5];
    u8 x6C;
    u8 x6D;
    s16 x6E;
    f32 scale;
    u8 pad74[2];
    u8 x76;
    u8 shadow_slot;
    s32 x78;
    s32 x7C;
    u8 pad80[0x14];
    s16 x94;
    u8 pad96[2];
    Sub98 *collision;
    u8 pad9C[8];
    u8 grid_cells;
    u8 xA5;
    u8 xA6;
    u8 xA7;
    s32 update_function;
    u8 padAC[0x10];
    s16 class_id;
} Moby;

extern u8 moby_class_slot[];
extern s16 extra_class_ids[];
extern s32 D_00246050[];
extern s32 D_002430C0[];
extern Cls *extra_class_data[];

void joint_pool_free(void);
void moby_free_anim_layers(Moby *m);
void fill_words(void *p, s32 v, s32 n);
void moby_apply_default_light(Moby *m);
void joint_pool_alloc(Moby *m);
void moby_update_pose_pal(Moby *m);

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

    if (is_new == 0 && moby->joint_matrices != 0) {
        joint_pool_free();
        moby_free_anim_layers(moby);
    }
    ff = 0xFF;
    if (moby->state == ff) {
        moby->x2D = 0;
    }
    generation = moby->x2D;
    fill_words(moby, 0, 0x100);
    moby->x2D = generation;
    t = moby_class_slot[class_id];
    moby->class_id = class_id;
    moby->hit_slot = ff;
    moby->group_index = ff;
    moby->bounds_anim_id = ff;
    moby->x64 = ff;
    moby->x65 = ff;
    moby->x6D = ff;
    moby->x94 = 0;
    moby->x6C = 0;
    moby->class_slot = t;
    moby->alpha = 0x80;
    moby->xA6 = 0x80;
    moby->x2E = 0x7F80;
    moby->x6E = -1;
    moby->xA7 = 0x80;
    moby->grid_cells = 0x7F;
    moby->xA5 = 0x7F;
    moby_apply_default_light(moby);
    if (extra_class_ids[moby->class_slot] != class_id) {
        moby->class_data = 0;
        moby->mode_flags |= 0x45;
        moby->collision = 0;
        moby->update_function = D_00246050[moby->class_slot];
        if (moby->update_function == 0) {
            moby->mode_flags |= 2;
        }
        return;
    }
    moby->update_function = D_002430C0[moby->class_slot];
    if (moby->update_function == 0) {
        moby->mode_flags |= 2;
    }
    c = extra_class_data[moby->class_slot];
    moby->class_data = c;
    e = c->xE;
    moby->x64 = e;
    moby->mode_flags |= c->mode_flags;
    moby->collision = c->collision_data;
    moby->scale = c->scale;
    if (c->xA != 0 && (s8)e >= 0) {
        moby->x65 = e * 2;
    }
    moby->x4C = 1;
    moby->anim_speed = 1.0f;
    moby->joint_count = moby->class_data->x8;
    if (moby->joint_count != 0) {
        joint_pool_alloc(moby);
        c2 = moby->class_data;
        if (c2->x1C == 0 || *c2->x1C == 0) {
            if (moby->collision == 0 || moby->collision->x2 == 0) {
                moby->anim_flags |= 0x40;
            }
        }
    } else {
        moby->anim_speed = 0.0f;
        moby->mode_flags |= 0x40;
    }
    c2 = moby->class_data;
    if (c2->x40 != 0) {
        moby->mode_flags |= 0x10;
        moby->tint_color = c2->x40;
    }
    if (moby->class_data->xF != 0) {
        moby->x76 = 0x18;
        moby->mode_flags |= 0x400;
        moby->x78 = 0;
        moby->x7C = 0;
        moby->shadow_slot = 0;
    }
    if (moby->class_data->x6 != 0) {
        moby->x66 = 0x18;
    }
    if (moby->class_data->first_sequence != 0) {
        a = moby->class_data->first_sequence;
        moby->anim_sequence = a;
        moby->anim_id = 0;
        moby->x6C = a->x12;
        moby->x6D = a->x11;
        if (a->x10 >= 2) {
            moby->mode_flags &= 0xFFFD;
        }
        c3 = moby->class_data;
        if (c3->xC == 1) {
            if (c3->first_sequence->x10 < 2) {
                moby->anim_speed = 0.0f;
                if (*(s8 *)&c3->first_sequence->x11 < 0) {
                    moby->mode_flags |= 0x40;
                }
            } else if (moby->update_function == 0) {
                moby->anim_speed = 0.83333331f;
            }
        }
    }
    if (moby->joint_matrices != 0) {
        moby_update_pose_pal(moby);
    }
    moby->x36 |= moby->class_data->x47;
}
