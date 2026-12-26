#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Player Player;

typedef struct {
    u8 pad00[0x3C];
    s32 (*f3C)(Player *, s32, s32, s32, s32);
} HeroMethods;

typedef struct {
    u8 pad000[0x1A4];
    s32 buttons;
} Pad;

typedef struct {
    u8 pad00[0x23];
    u8 f23;
} HeroMoby;

struct Player {
    u8 pad0000[0x14];
    HeroMethods *methods;
    u8 pad0018[0xA0 - 0x18];
    vu0_q position;
    u8 pad00B0[0x3BA - 0xB0];
    s16 input_lock_timer;
    u8 pad03BC[0x2662 - 0x3BC];
    u8 f2662;
    u8 pad2663[0x2EF0 - 0x2663];
    HeroMoby *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    Pad *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 index;
};

typedef struct {
    s32 first;
    s32 second;
    u8 f08;
    u8 level;
    u8 f0A;
    u8 f0B;
    s32 area;
    f32 swing;
    f32 swing_speed;
    u8 pad18[0x20 - 0x18];
    f32 height;
    s32 made;
    s8 destination_level;
    s8 challenge_id;
    s8 prepare_level;
    u8 f2B;
    s32 timer;
    Player *player;
} ItemDispenserVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x31 - 0x21];
    u8 shown;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x60 - 0x36];
    s32 color;
    u8 pad64[0xAC - 0x64];
    ItemDispenserVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
    u8 padBF[0xF0 - 0xBF];
    f32 angles[4];
} Moby;

typedef struct {
    s32 (*make)(s32, s32, s32, s32, s32, s32);
    s32 (*update)(s32);
} Hook;

typedef struct {
    s32 mode;
    s32 f04;
    u8 pad08[0x14];
} PlayerPromptSlot;

typedef struct {
    vu0_q position;
    vu0_q rotation;
    u8 pad20[0x60];
} View;

extern s32 item_dropship_first_update(Moby *);
extern void func_L01_005DC070(Moby *, s32, s32);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void item_dropship_spawn_exhaust_particles(Moby *);
extern void item_dropship_draw_light_beam(Moby *);
extern void item_dropship_draw_exhaust_sparks(Moby *);
extern void hero_teleport(Player *, void *, void *, s32, s32, s32, s32, s32);
extern s32 prompt_claim_pal(s32, s32, s32);
extern void water_start_ripple_patch(s32, s32);
extern void camera_scripted_start(s32, vu0_q, vu0_q *, s32, s32, s32);
extern void camera_scripted_set_position(s32, vu0_q);
extern void camera_scripted_set_angles(s32, void *);
extern s32 scene_fade_in_advance(f32);
extern s32 view_blend_weights_fade_out(f32);
extern void camera_end_scripted_mode(s32, s32);
extern s32 func_L01_005BB1E0(void *, s32, s32, s32, s32, s32);
extern void func_L01_005DFBD8(void);
extern void ui_player_open_menu_page(s32, s32);
extern s32 timer_tick_pal(s32 *);
extern s32 sound_voice_is_active(s32, void *);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern s32 challenge_pick_next(void);
extern void func_L01_005AC970(void *, s32, s32);
extern s32 cuboid_contains_point(void *, s32, s32);
extern void sound_stream_update_all(void *, f32);
extern s32 voice_stream_play_pal(void *, s32, s32, s32, s32);
extern void moby_position_sine_bob(Moby *, f32 *, f32 *, f32, f32, f32);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern void sound_stop_moby_voices(Moby *, s32);
extern void level_change_request(s32, s32, s32);
extern void func_00474368(Moby *, s32, s32);

extern u32 tip_seen_bits[];
extern s16 D_001DFCCA[];
extern s32 game_state;
extern f32 frame_delta_seconds;
extern s32 current_level;
extern s32 D_0021E724;
extern s32 multiplayer_match_mode;
extern s32 D_0021EE58;
extern u8 D_L01_0021EB90;
extern s32 D_L01_00222B70[2];
extern s32 draw_callbacks;
extern s32 D_00221388;
extern s32 message_voice_stream;
extern s16 D_L01_00223EE4;
extern View cameras[];
extern vu0_q level_item_dispenser_matrix[4];
extern s32 D_00266580[];
extern Player *hero_pointers_pal[];
extern PlayerPromptSlot player_prompt_slots[];
extern s16 D_003BAD20[];

/* Whether an item has been taken. */
static __inline__ s32 is_taken(u32 id) {
    return tip_seen_bits[id >> 5] & (1 << (id & 0x1F));
}

/* Shows the object. */
static __inline__ void show(Moby *moby) {
    moby->shown = 1;
    moby->flags &= ~1;
}

/* Hides the object. */
static __inline__ void hide(Moby *moby) {
    moby->shown = 0;
    moby->flags |= 1;
}

/* Whether the object is shown. */
static __inline__ s32 is_visible(Moby *moby) {
    return ((u8)moby->flags ^ 1) & 1;
}

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The number of the level's first item. */
static __inline__ s16 first_item(void) {
    return D_003BAD20[multiplayer_match_mode == 0 && D_0021EE58 == 1 ? current_level - 20 : current_level];
}

/* The quadword of two pairs of floats. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rotation matrix of three angles. */
static __inline__ void euler_matrix(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Records where the object stands and how it is turned. */
static __inline__ void record_place(Moby *moby) {
    D_L01_0021EB90 = 1;
    euler_matrix(level_item_dispenser_matrix, moby->angles);
    vu0_store_axis(&level_item_dispenser_matrix[3]);
    level_item_dispenser_matrix[3] = moby->position;
}

/* Makes the item with the given number and starts state 1. */
static __inline__ void make_item(Moby *moby, ItemDispenserVars *vars, s32 id) {
    s32 item = first_item() + id;
    Hook *hook = class_vtable_get_pal(0xF6E, 0, 8);

    if (hook != 0 && hook->make != 0)
        vars->made = hook->make(item, 1, 0, 0, 0, -1);
    sound_stop_moby_voices(moby, 1);
}

/* Sets a place. */
static __inline__ void set_place(vu0_q *place, vu0_q xy, vu0_q zw) {
    *place = pcpyld_asm(zw, xy);
}

/* Sets a rotation. */
static __inline__ void set_turn(f32 *turn, f32 x, f32 y, f32 z) {
    turn[0] = x;
    turn[1] = y;
    turn[2] = z;
    turn[3] = 0.0f;
}

/* The waiting state: the view of the player that uses the object, its prompts and the button. */
static __inline__ void wait(Moby *moby, ItemDispenserVars *vars) {
    f32 turn[4];
    vu0_q place;

    if (is_visible(moby) && (current_level == 1 || current_level == 0x15))
        func_L01_005DC070(moby, 14, -1);
    moby->color = -1;
    if (is_visible(moby) && effect_sphere_is_visible(&D_00221388, &moby->position, 128.0f, 10.0f) != -1) {
        if (current_level == 1 || current_level == 0x15)
            callback_list_append_pal(&draw_callbacks, item_dropship_draw_exhaust_sparks, moby);
        item_dropship_spawn_exhaust_particles(moby);
    }
    if (vars->timer > 0) {
        set_turn(turn, 0.0f, 0.0f, 1.07f);
        set_place(&place, vu0_xy_const(0x435B7333, 0x43BD170A), vu0_z_const(0x42FBF0A4));
        if (vars->timer >= 0x7A)
            hero_teleport(vars->player, &place, turn, -1, 1, 1, 0, 1);
        {
            s32 i;
            Player *player;

            for (i = 0, player = hero_pointers_pal[0]; i < 10; player = hero_pointers_pal[++i]) {
                if (player != 0) {
                    prompt_claim_pal(player->index, 2, 0);
                    player->input_lock_timer = 12;
                    water_start_ripple_patch(player->index, 12);
                }
            }
        }
        if (vars->player != 0) {
            if (vars->timer == 0x79) {
                f32 turn2[4];
                vu0_q place2;
                View *view = cameras;

                place2 = join(vu0_xy_const(0x435D8000, 0x43C2CCCD), vu0_z_const(0x43088000));
                set_turn(turn2, 0.0f, 0.51f, -1.7f);
                camera_scripted_start(vars->player->index, view->position, &view->rotation, 4, 0, 0);
                camera_scripted_set_position(vars->player->index, place2);
                camera_scripted_set_angles(vars->player->index, turn2);
            }
            if (vars->timer >= 0x79)
                scene_fade_in_advance(0.2f);
            else if (vars->timer >= 0x75)
                view_blend_weights_fade_out(0.2f);
            if (vars->timer == 1) {
                if (scene_fade_in_advance(0.1f)) {
                    camera_end_scripted_mode(vars->player->index, 0);
                    D_L01_00223EE4 = 1;
                    {
                        s32 i;
                        Player *player;

                        for (i = 0, player = hero_pointers_pal[0]; i < 10; player = hero_pointers_pal[++i]) {
                            if (player != 0)
                                player->methods->f3C(player, 0, 1, 0, 1);
                        }
                    }
                    func_L01_005BB1E0(&message_voice_stream, 6, 0, 300, 0, 0);
                    func_L01_005DFBD8();
                    ui_player_open_menu_page(vars->player->index, 3);
                    func_L01_005DFBD8();
                    timer_tick_pal(&vars->timer);
                }
            } else {
                timer_tick_pal(&vars->timer);
            }
        }
        callback_list_append_pal(&draw_callbacks, item_dropship_draw_light_beam, moby);
    } else {
        if (D_L01_00223EE4 == 1) {
            if (view_blend_weights_fade_out(0.1f))
                D_L01_00223EE4 = 0;
            {
                s32 i;
                Player *player;

                for (i = 0, player = hero_pointers_pal[0]; i < 10; player = hero_pointers_pal[++i]) {
                    if (player != 0) {
                        vars->player->moby->f23 = 0x80;
                        vars->player->f2662 = 0;
                    }
                }
            }
        }
        vars->timer = -0x50;
        callback_list_append_pal(&draw_callbacks, item_dropship_draw_light_beam, moby);
    }
    if (state_begins(moby))
        show(moby);
    if (is_visible(moby) && !sound_voice_is_active(1, moby))
        sound_play_moby_pal(1, 4, moby);
    if (is_visible(moby) && !sound_voice_is_active(0, moby))
        sound_play_moby_pal(0, 4, moby);
    if (vars->area != -1 && vars->timer <= 0) {
        if (challenge_pick_next() == -1)
            func_L01_005AC970(moby, 0x11, -1);
        {
            s32 i;
            Player *player;

            for (i = 0, player = hero_pointers_pal[0]; i < 10; player = hero_pointers_pal[++i]) {
                if (player != 0 && cuboid_contains_point(&player->position, vars->area, 0) && game_state != 2 && D_0021E724 != 2 &&
                    game_state != 1 && D_0021E724 != 1) {
                    prompt_claim_pal(i, 2, 0x855);
                    if (player_prompt_slots[i].mode == 2 && (player->pad->buttons & 0x10) && player->input_lock_timer == 0) {
                        s32 j;
                        Player *other;

                        for (j = 0, other = hero_pointers_pal[0]; j < 10; other = hero_pointers_pal[++j]) {
                            if (other != 0) {
                                other->input_lock_timer = 12;
                                water_start_ripple_patch(other->index, 12);
                                other->methods->f3C(other, 0x71, 1, 0, 1);
                                player_prompt_slots[other->index].f04 = 0;
                            }
                        }
                        vars->timer = 0x89;
                        func_L01_005BB1E0(&message_voice_stream, 6, 0, 300, 0, 0);
                        sound_stream_update_all(&message_voice_stream, frame_delta_seconds);
                        voice_stream_play_pal(&message_voice_stream, 8, 6, 0, 0);
                        vars->player = player;
                    }
                }
            }
        }
    }
    moby_position_sine_bob(moby, &vars->swing, &vars->swing_speed, 0.05f, 0.05235988f, vars->height);
}

/* Update of the object that hands out a level's two items: waits for a player at it, makes the first and then the second
 * item, and hides itself once both are taken. */
void level_item_dispenser_update(Moby *moby) {
    ItemDispenserVars *vars = moby->vars;
    Hook *hook;

    if (item_dropship_first_update(moby))
        return;
    if (vars->f0B == 0 || is_taken(vars->first) || is_taken(vars->second)) {
        if (game_state == 2)
            hide(moby);
        else
            show(moby);
    }
    switch (moby->state) {
    case 1:
        wait(moby, vars);
        break;
    case 2:
        if (state_begins(moby)) {
            if (vars->first == -1) {
                func_00474368(moby, 1, -1);
            } else if (vars->level != D_00266580[0]) {
                D_001DFCCA[0] = 0;
                func_00474368(moby, 1, -1);
            } else {
                make_item(moby, vars, vars->first);
            }
        } else {
            if (game_state == 2) {
                D_L01_00222B70[0] = 0;
                D_L01_00222B70[1] = 0;
                hide(moby);
            }
            if (vars->f2B == 0)
                record_place(moby);
            hook = class_vtable_get_pal(0xF6E, 0x14, 8);
            if (hook != 0 && hook->update != 0 && hook->update(vars->made) == 0)
                break;
            D_001DFCCA[0] = 0;
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (state_begins(moby)) {
            if (vars->second == -1) {
                func_00474368(moby, 4, -1);
            } else if (vars->level != D_00266580[0]) {
                if (vars->destination_level != -1) {
                    level_change_request(vars->destination_level, vars->prepare_level != 0, vars->challenge_id);
                    D_001DFCCA[0] = 1;
                }
                func_00474368(moby, 4, -1);
            } else {
                make_item(moby, vars, vars->second);
            }
        } else {
            if (game_state == 2) {
                D_L01_00222B70[0] = 0;
                D_L01_00222B70[1] = 0;
                hide(moby);
            }
            if (vars->f2B == 0)
                record_place(moby);
            hook = class_vtable_get_pal(0xF6E, 0x14, 8);
            if (hook != 0 && hook->update != 0 && hook->update(vars->made) == 0)
                break;
            if (vars->destination_level != -1) {
                level_change_request(vars->destination_level, vars->prepare_level != 0, vars->challenge_id);
                D_001DFCCA[0] = 1;
            }
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (state_begins(moby)) {
            sound_stop_moby_voices(moby, 1);
            hide(moby);
        }
        break;
    }
}
