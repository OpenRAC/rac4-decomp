#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

s32 player_move_anim_update_skip_pending = 0;

typedef struct {
    u8 id;
} State;

typedef struct {
    u8 pad0[0xE4];
    State state;
    State prev;
    s16 frames;
    f32 blend;
    f32 rate;
    f32 height;
    s16 timer;
    u8 padF6;
    u8 done;
} Anim;

typedef struct {
    u8 pad0[0x100];
    s32 mode;
    s32 kind;
    u8 pad108[0x120 - 0x108];
    s16 count;
    u8 pad122[4];
    s16 locked;
    u8 pad128[2];
    u8 flag;
    u8 pad12B[0x134 - 0x12B];
    u8 *target;
} Control;

typedef struct {
    u8 pad0[0x150];
    Control control;
    u8 pad288[0x470 - 0x150 - sizeof(Control)];
} Player;

typedef struct {
    u128 pos;
    u8 pad10[0x40 - 0x10];
    u128 last;
    u8 pad50[0x70 - 0x50];
    u8 *data;
    u8 pad74[0x94 - 0x74];
    s32 index;
} MoveMoby;

extern u8 mp_players_pal[];
extern void camera_get_up_component_ahead(void *, f32, void *, s32);
extern s32 timer_tick_short(s16 *);

static inline void set_state(Anim *anim, s32 state, f32 blend, s32 frames) {
    State old = anim->state;
    anim->blend = blend;
    anim->state.id = state;
    anim->frames = frames;
    anim->prev = old;
}

static inline void start_move(Anim *anim, f32 height, s32 state, f32 rate, s32 time, f32 blend, s32 frames) {
    anim->done = 0;
    anim->prev = anim->state;
    anim->state.id = state;
    anim->timer = time;
    anim->rate = rate;
    anim->frames = frames;
    anim->blend = blend;
    anim->height = height;
}

static inline void start_jump(Anim *anim, f32 height, s32 state, s32 time, f32 blend, f32 rate, s32 frames) {
    anim->frames = frames;
    anim->done = 0;
    anim->prev = anim->state;
    anim->state.id = state;
    anim->timer = time;
    anim->rate = rate;
    anim->blend = blend;
    anim->height = height;
}

/* Animation state machine for a player: picks the next move from the control state. */
void player_move_anim_update(MoveMoby *moby) {
    u8 *data = moby->data;
    Anim *anim = (Anim *)(data + 0x60);
    Player *player = &((Player *)mp_players_pal)[moby->index];
    Control *control = &player->control;

    if (player_move_anim_update_skip_pending != 0) {
        player_move_anim_update_skip_pending = 0;
        return;
    }
    if (anim->state.id == 0) {
        if (control->kind == 2 || control->kind == 0x1E) {
            set_state(anim, 1, 0.1f, 10);
        } else if (control->mode == 0xF) {
            start_move(anim, 3.0f, 3, 1.0f / 71, 71, 1.0f / 30, 30);
            camera_get_up_component_ahead(player, 3.0f, data + 0x90, 1);
            *(u128 *)(data + 0x80) = *(u128 *)(data + 0x70);
        } else if (control->mode == 0xC) {
            set_state(anim, 8, 1.0f / 30, 30);
        } else if (control->mode == 0xB) {
            if (control->locked == 0 || *(f32 *)(control->target + 0x104) <= 0.3f) {
                start_move(anim, 1.0f, 6, 1.0f / 29, 29, 1.0f / 30, 30);
                camera_get_up_component_ahead(player, 1.0f, data + 0x90, 0);
                *(u128 *)(data + 0x80) = *(u128 *)(data + 0x70);
            }
        } else if (control->mode == 0xD || control->mode == 0xE) {
            start_move(anim, 3.5f, 5, 1.0f / 37, 37, 1.0f / 30, 30);
            camera_get_up_component_ahead(player, 3.5f, data + 0x90, 1);
            *(u128 *)(data + 0x80) = *(u128 *)(data + 0x70);
        } else if (control->kind == 4) {
            set_state(anim, 2, 1.0f / 30, 30);
        }
    } else if (anim->state.id == 2 && control->mode == 0x83) {
        set_state(anim, 1, 0.1f, 10);
    } else if (anim->state.id != 9 && anim->state.id != 1 && control->mode == 0x14) {
        start_jump(anim, 1.5f, 9, 25, 1.0f, 1.0f / 25, 0);
        camera_get_up_component_ahead(player, 1.5f, (u8 *)anim + 0x30, 1);
        *(u128 *)((u8 *)anim + 0x20) = *(u128 *)((u8 *)anim + 0x10);
    } else if ((anim->state.id == 1 || anim->state.id == 2) && control->kind != 4 && control->kind != 2 && control->kind != 0x1E && control->mode != 0x83) {
        anim->blend = 1.0f;
        anim->frames = 0;
        anim->state.id = 0;
    } else if (anim->state.id == 7 && control->flag == 0) {
        start_move(anim, 1.0f, 6, 1.0f / 29, 29, 1.0f / 30, 30);
        camera_get_up_component_ahead(player, 1.0f, (u8 *)anim + 0x30, 1);
        *(u128 *)((u8 *)anim + 0x20) = *(u128 *)((u8 *)anim + 0x10);
    } else if (anim->state.id == 7 && control->kind == 2) {
        set_state(anim, 1, 1.0f / 17, 17);
    } else if (anim->state.id == 4 && control->kind != 4) {
        if (control->kind == 2) {
            anim->blend = 1.0f / 17;
            anim->state.id = 1;
            anim->frames = 17;
            anim->prev.id = 4;
        } else {
            anim->blend = 1.0f / 17;
            anim->state.id = 0;
            anim->frames = 17;
            anim->prev.id = 4;
        }
    } else if (anim->state.id == 3 && control->mode == 0xB) {
        start_move(anim, 1.0f, 6, 1.0f / 29, 29, 1.0f / 30, 30);
        camera_get_up_component_ahead(player, 1.0f, (u8 *)anim + 0x30, 1);
        *(u128 *)((u8 *)anim + 0x20) = *(u128 *)((u8 *)anim + 0x10);
    } else if (anim->state.id == 5 && control->mode == 0xC) {
        set_state(anim, 8, 1.0f / 30, 30);
    } else if (anim->state.id == 8 && control->mode != 0xC) {
        set_state(anim, 0, 1.0f / 17, 17);
    } else if (anim->state.id == 6 && control->mode != 0xB) {
        set_state(anim, 0, 1.0f / 17, 17);
    } else if ((anim->state.id == 3 || anim->state.id == 5) && control->kind != 4) {
        set_state(anim, 0, 1.0f / 17, 17);
    } else if ((anim->state.id == 9 && (control->kind == 2 || control->count >= 0x2E)) || (anim->state.id == 10 && (control->kind == 2 || control->count >= 0x2E))) {
        set_state(anim, 1, 1.0f / 17, 17);
        {
            u8 *body = moby->data;
            *(s16 *)(body + 0x20) = 0x4B;
            *(f32 *)(body + 0x44) = 1.0f / 75;
        }
        moby->last = moby->pos;
    } else if (anim->state.id == 9 && control->mode != 0x14) {
        set_state(anim, 10, 1.0f / 30, 30);
    } else if (anim->state.id == 10) {
        if (timer_tick_short(&anim->timer) != 0) {
            set_state(anim, 0, 1.0f / 17, 17);
        }
    }
}
