/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct Angles {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Angles;

typedef struct Row {
    vu0_q q;
} Row;

typedef struct HeroMethods {
    u8 pad0[0x2C];
    void (*f2C)(Hero *, Moby *, vu0_q *, void *, s32);
} HeroMethods;

typedef struct HeroMobyVars {
    f32 *health_pointer;
    u8 pad4[0x4C];
    f32 health;
    s32 f54;
    u8 pad58[0xC];
    f32 f64;
    u8 pad68[0x16];
    s16 team;
    u8 pad80[0xC];
    u8 f8C;
    u8 pad8D[0x53];
    Hero *hero;
} HeroMobyVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[2];
    u8 class_slot;
    u8 pad23;
    u8 *class_data;
    u8 pad28[8];
    u8 f30;
    u8 pad31[3];
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x28];
    s32 tint_color;
    u8 f64;
    u8 f65;
    u8 pad66[0xE];
    s16 f74;
    u8 pad76[0x36];
    HeroMobyVars *pvars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    vu0_q fF0;
};

typedef struct Camera {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x370];
    vu0_q f390[3];
    u8 pad3C0[0xB0];
} Camera;

typedef struct PadNetHooks {
    u8 pad0[0x56C];
    void (*encode_callback)();
    void *encode_buffer;
} PadNetHooks;

typedef struct NetPlayerLink {
    u8 pad0[0x38];
    s32 f38;
} NetPlayerLink;

typedef struct NetPlayer {
    s32 f0;
    NetPlayerLink *f4;
    u8 pad8[0xAC0];
    s32 fAC8;
    s32 fACC;
} NetPlayer;

struct Hero {
    s32 id;
    u8 pad4[0x10];
    HeroMethods *methods;
    u8 pad18[8];
    vu0_q basis[4];
    u8 pad60[0x40];
    vu0_q position;
    vu0_q rotation;
    u8 padC0[0x30];
    vu0_q fF0;
    u8 pad100[0xF0];
    f32 f1F0;
    f32 f1F4;
    u8 pad1F8[0xC];
    f32 radius;
    u8 pad208[0x38];
    f32 radius_squared;
    u8 pad244[0x178];
    s16 f3BC;
    u8 pad3BE[0x276];
    s32 f634;
    u8 pad638[0x1338];
    u8 camera_axes[0x40];
    f32 camera_heading;
    u8 pad19B4[0x1C];
    f32 camera_pitch;
    u8 pad19D4[0x8C];
    vu0_q look_direction;
    u8 pad1A70[0x2C];
    s32 view_pad_index;
    u8 pad1AA0[8];
    s32 view_player_index;
    u8 pad1AAC[0x50];
    f32 camera_height;
    u8 pad1B00[0x49C];
    f32 f1F9C;
    s32 f1FA0;
    u8 pad1FA4[0xC];
    f32 f1FB0;
    u8 pad1FB4[0x16];
    s16 f1FCA;
    u8 pad1FCC[0xC];
    u8 f1FD8;
    u8 pad1FD9[0x33F];
    s32 weapon_id;
    u8 pad231C[0x33D];
    u8 gravity_mode;
    u8 pad265A[0x10];
    u8 f266A;
    u8 pad266B[0x79];
    void *inventory;
    u8 pad26E8[0x6F4];
    s32 f2DDC;
    u8 pad2DE0[0x40];
    f32 health;
    u8 pad2E24[0x4C];
    u8 f2E70;
    u8 f2E71;
    u8 pad2E72[0x72];
    u8 body_type;
    u8 pad2EE5[7];
    f32 *f2EEC;
    Moby *moby;
    s32 vehicle;
    u8 pad2EF8[4];
    Camera *view_camera;
    PadNetHooks *f2F00;
    f32 f2F04;
    f32 last_position_y;
    f32 last_position_z;
    s32 player_index;
    s32 team;
    s32 seat_state;
    u8 pad2F1C[8];
    f32 max_health;
    NetPlayer *net_player;
    u8 pad2F2C[3];
    u8 f2F2F;
    u8 pad2F30[0xBA];
    u8 net_slot;
    u8 pad2FEB;
    u8 f2FEC[0x1F4];
    s32 f31E0;
    u8 pad31E4[0xC];
};

typedef struct MatchSetup {
    u8 pad0[0xFA];
    u8 player_teams[10];
    u8 f104[10];
} MatchSetup;

typedef struct MatchRules {
    u8 pad0[9];
    s8 f9;
    u8 padA[0x15];
    s8 f1F;
    u8 pad20;
    s8 f21;
    u8 pad22[8];
    u8 f2A;
} MatchRules;

typedef struct OnlineSessionState {
    u8 pad0[0x10];
    s32 f10;
} OnlineSessionState;

typedef struct GameSettings {
    u8 pad0[0x18];
    s32 invert_pitch[3][4];
    s32 invert_yaw[3][4];
    s32 camera_turn_speed[3][4];
    u8 control_layouts[8];
} GameSettings;

typedef struct PlayerOptionSlots {
    u8 pad0[0x130];
    s32 f130[2];
} PlayerOptionSlots;

extern void *hero_construct_base(void *);
extern s32 player_get_skin_class_id(s32);
extern Moby *moby_spawn_pal(s32, s32);
extern void moby_copy_placement(void *, void *);
extern s32 vehicle_color_get(s32);
extern void autoaim_table_add_moby(Moby *, s32);
extern void pad_set_input_delay_mp(void *, s32);
extern void net_pad_encode_delta();
extern void hero_get_spawn_point(Hero *, vu0_q *, Angles *, s32);
extern void hero_update_ground_probe(Hero *, s32);
extern void camera_state_reset(void *, vu0_q *, f32, f32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern void camera_place_at_heading(void *, vu0_q *, f32, f32);
extern void hero_update_camera_height(Hero *);
extern void moby_update_bounds(Moby *);
extern s32 net_create_player(s32, vu0_q *, Angles *, s32, f32, s32, s32, s32, NetPlayer **);
extern void hero_reset_inventory(Hero *);
extern void hero_give_random_weapons(Hero *, s32);
extern s32 weapon_get_first_allowed(Hero *);
extern void hero_give_weapon(Hero *, s32, s32, s32);
extern s32 hero_equip_weapon_slot(Hero *, s32);
extern void recent_weapons_try_add_allowed(s32, s32, s32);
extern void weapon_give(void *, s32, s32, s32, s32);
extern void func_005140F0(Hero *);
extern void camera_reset(s32, s32);
extern void hero_init_defaults(void *);
extern void weapon_stats_apply_level(void *);

extern Hero hero_list[];
extern HeroMethods hero_vtable_l00;
extern OnlineSessionState online_session_state_pal;
extern struct { MatchSetup *p; } match_setup_pal;
extern Hero *hero_by_player[];
extern f32 hero_type_settings_l00[];
extern Camera mp_players_pal[];
extern PadNetHooks *lobby_player_pads[2];
extern struct { s32 *p; } hero_count_ptr;
extern s32 pad_input_delay_frames;
extern s32 D_00223220[2];
extern u8 D_L00_00249080[];
extern u8 D_L00_0024B96C[];
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];
extern s32 camera_turn_speed_setting[][10];
extern GameSettings game_settings;
extern PlayerOptionSlots player_option_slots;
extern struct { s32 v; } is_multiplayer;
extern MatchRules *match_rules;

/* x, y, z and a zero as a quadword. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z)
{
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of the rotation by angle's x, y and z, each to its own place. */
static __inline__ void euler_basis(vu0_q *x, vu0_q *y, vu0_q *z, const f32 *angle)
{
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
    *x = make_row(cy * cz, cy * sz, -sy);
    *y = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    *z = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* v by the four rows of m. */
static __inline__ void rotate(vu0_q *out, vu0_q v, const vu0_q *m)
{
    *out = vu0_turn4(v, m);
}

/* offset turned by basis and put at the hero's place. */
static __inline__ void place_point(const Hero *hero, const vu0_q *basis, vu0_q *out, vu0_q offset)
{
    vu0_q turned[1];

    *out = offset;
    rotate(&turned[0], *out, basis);
    *out = turned[0];
    *out = vu0_add_xyz(*out, hero->position);
}

/* Runs the constructor over the record and gives the record back. */
static inline Hero *hero_init(Hero *hero)
{
    hero_construct_base(hero);
    return hero;
}

/* Puts local player index's hero into a match: builds its record and object, places it, sets up camera, pad, health
   and network data, and hands out the starting weapons. The hero is
   marked as standing on a slope when its up vector's z is under 0.866. */
void hero_spawn_local(s32 index)
{
    Angles zero, angle;
    Row size;
    vu0_q place, eye, xy;
    s32 player = 0;
    vu0_q ones;
    Hero *hero;
    vu0_q *basis;
    Moby *moby;
    s32 count;
    s32 forced;
    s32 team;
    s32 i;

    hero = hero_init(&hero_list[index]);
    hero->player_index = -1;
    hero->methods = &hero_vtable_l00;
    count = 0;
    for (i = 0; i < 10; i++) {
        if (match_setup_pal.p->f104[i] == online_session_state_pal.f10) {
            if (count == index) {
                player = i;
                break;
            }
            count++;
        }
    }
    moby = moby_spawn_pal(player_get_skin_class_id(player), 0xF0);
    moby_copy_placement(moby, 0);
    moby->f74 = 0;
    team = match_setup_pal.p->player_teams[player];
    moby->f36 = ((moby->f36 | 0x8000) & 0x87FF) | (team << 11);
    moby->mode_flags |= 0x10;
    moby->tint_color = vehicle_color_get(team);
    size.q = vu0_pack(vu0_pair_const(0x41C80000, 0x41C80000), vu0_pair_const(0x41C80000, 0));
    qzero_r(&zero);
    hero->methods->f2C(hero, moby, &size.q, &zero, player);
    hero->team = match_setup_pal.p->player_teams[hero->player_index];
    hero_by_player[hero->player_index] = hero;
    autoaim_table_add_moby(hero->moby, hero->player_index);
    if (hero->team == 0) {
        hero->moby->fBE |= 0x10;
        hero->moby->fBE &= ~8;
    } else if (hero->team == 1) {
        hero->moby->fBE |= 8;
        hero->moby->fBE &= ~0x10;
    }
    hero->f2EEC = hero_type_settings_l00;
    hero->body_type = 0;
    hero->health = 50.0f;
    hero->max_health = 50.0f;
    hero->f2F2F = 0xFF;
    hero->f266A = 0;
    hero->f2E70 = 0;
    hero->f2E71 = 0;
    hero->view_camera = &mp_players_pal[index];
    hero->vehicle = 0;
    hero->seat_state = 0;
    hero->f31E0 = 0;
    hero->net_slot = index;
    hero->f2F00 = lobby_player_pads[index];
    if (*hero_count_ptr.p >= 3) {
        pad_set_input_delay_mp(hero->f2F00, 2);
    } else {
        pad_set_input_delay_mp(hero->f2F00, pad_input_delay_frames);
    }
    hero->f2F00->encode_callback = net_pad_encode_delta;
    hero->f2F00->encode_buffer = hero->f2FEC;
    hero->f3BC = 10;
    if (*hero_count_ptr.p >= 2) {
        hero->moby->f64 = 0x10;
        hero->moby->f65 = 0x20;
    }
    {
        f32 *sizes = hero->f2EEC;

        hero->radius = sizes[4];
        hero->radius_squared = sizes[4] * sizes[4];
        hero->f1F0 = sizes[5];
        hero->f1F4 = sizes[6];
    }
    hero_get_spawn_point(hero, &place, &angle, 1);
    hero->position = place;
    hero->rotation = *(vu0_q *)&angle;
    hero->view_camera->f10 = *(vu0_q *)&angle;
    euler_basis(&hero->basis[0], &hero->basis[1], &hero->basis[2], (f32 *)&hero->rotation);
    vu0_store_axis3(hero->basis);
    euler_basis(&hero->moby->basis[0], &hero->moby->basis[1], &hero->moby->basis[2], (f32 *)&hero->rotation);
    forced = 0;
    if (((f32 *)&hero->basis[2])[2] < 0.866f || forced) { /* FAKEMATCH: forced is always 0 and leaves no code; its label ends the block, so that cse does not carry an address and the zero over the if. */
        hero->gravity_mode = 1;
    }
    hero_update_ground_probe(hero, 1);
    hero->camera_pitch = 0.0f;
    hero->look_direction = hero->basis[0];
    hero->camera_heading = ((f32 *)&hero->rotation)[2];
    xy = vu0_pair_const_q(0, 0);
    place_point(hero, hero->basis, &hero->fF0, vu0_join(xy, vu0_pair_const_q(0x3F333333, 0)));
    euler_basis(&hero->view_camera->f390[0], &hero->view_camera->f390[1], &hero->view_camera->f390[2], &angle.x);
    basis = hero->basis;
    if (game_settings.control_layouts[hero->player_index] == 1) {
        hero->camera_height = 2.0f;
    } else {
        hero->camera_height = 1.15f;
    }
    ones = vu0_ones();
    eye = vu0_resize_by(&basis[2], hero->camera_height, ones);
    eye = vu0_add_xyz(eye, hero->position);
    camera_state_reset(hero->camera_axes, &eye, ((f32 *)&hero->rotation)[2], 0.0f, hero->f634);
    hero->view_pad_index = index;
    hero->view_player_index = hero->player_index;
    hero->look_direction = vector_from_angles_pal(D_00223220, 1.0f, hero->camera_heading, -hero->camera_pitch);
    camera_place_at_heading(hero->camera_axes, &eye, ((f32 *)&hero->rotation)[2], 0.0f);
    hero_update_camera_height(hero);
    if (hero->moby != 0) {
        hero->moby->f30 = 0xFF;
        hero->moby->position = place;
        hero->moby->fF0 = *(vu0_q *)&angle;
        hero->moby->mode_flags |= 0x1000;
        hero->moby->mode_flags |= 0x66;
        hero->moby->pvars->hero = hero;
        hero->moby->pvars->health_pointer = &hero->moby->pvars->health;
        hero->moby->pvars->health = hero->health;
        hero->moby->pvars->f54 = 0x32;
        hero->moby->pvars->f64 = 0.65f;
        hero->moby->pvars->team = hero->team;
        hero->moby->pvars->f8C = 1;
        D_L00_00249080[hero->moby->class_slot] = D_L00_00249080[D_L00_0024B96C[0]];
        hero->f1FA0 = 0x32;
        hero->f1F9C = hero->health;
        hero->f1FCA = hero->team;
        hero->f1FB0 = 0.65f;
        hero->f1FD8 = 1;
        hero->moby->class_data[0x46] = 5;
        hero->moby->f36 |= 2;
        moby_update_bounds(hero->moby);
    }
    for (i = 0; i < 3; i++) {
        camera_invert_pitch[i][player] = game_settings.invert_pitch[i][index];
        camera_invert_yaw[i][player] = game_settings.invert_yaw[i][index];
        camera_turn_speed_setting[i][player] = game_settings.camera_turn_speed[i][index];
    }
    net_create_player(hero->player_index, &place, &angle, hero->body_type, hero->health, hero->team, hero->weapon_id,
                  player_option_slots.f130[index], &hero->net_player);
    hero->id = hero->net_player->f4->f38;
    if (is_multiplayer.v == 1) {
        hero_reset_inventory(hero);
    }
    if (match_rules->f21 != 0) {
        hero_give_random_weapons(hero, 3);
    } else {
        s32 weapon = weapon_get_first_allowed(hero);

        hero_give_weapon(hero, weapon, 0, -1);
        hero_equip_weapon_slot(hero, weapon);
        recent_weapons_try_add_allowed(hero->net_slot, weapon, -1);
    }
    if (is_multiplayer.v != 1 || (match_rules->f9 != 0 && match_rules->f2A == 1)) {
        hero_give_weapon(hero, 0xD, 0, -1);
        recent_weapons_try_add_allowed(hero->net_slot, 0xD, -1);
    }
    if (match_rules->f1F != 0) {
        hero_give_weapon(hero, 0x11, 0, -1);
    }
    weapon_give(hero->inventory, 0xE, 0, 0, 0);
    hero_give_weapon(hero, 0x12, 0, -1);
    hero->f2DDC = 0;
    func_005140F0(hero);
    camera_reset(index, 1);
    hero_init_defaults(hero);
    hero->net_player->fAC8 = -1;
    hero->net_player->fACC = -1;
    weapon_stats_apply_level(hero->inventory);
    {
        vu0_q position = hero->position;

        hero->f2F04 = vec_x(position);
        hero->last_position_y = vec_y(position);
        hero->last_position_z = vec_z(position);
    }
}
