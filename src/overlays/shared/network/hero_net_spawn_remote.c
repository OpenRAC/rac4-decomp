/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Hero Hero;
typedef struct Moby Moby;

typedef struct {
    f32 f0, f4, f8, fC;
    f32 f10, f14, f18;
    u8 pad1C[0x1C];
    s32 uid;
    u8 color;
    u8 pad3D[3];
    s32 team;
    f32 health;
    u8 pad48[0xC];
    s32 player_index;
    s32 f58[3];
    s32 f64[3];
    s32 f70[3];
} HeroCreateData;

typedef struct {
    u8 pad0[4];
    HeroCreateData *f4;
    u8 pad8[0x10];
    char f18[0x20];
} RemotePlayer;

typedef struct {
    u8 pad0[0x2C];
    void (*f2C)(Hero *, Moby *, HeroCreateData *, f32 *, s32);
} HeroTable;

typedef struct {
    f32 *f0;
    u8 pad4[0x4C];
    f32 f50;
    s32 f54;
    u8 pad58[0xC];
    f32 f64;
    u8 pad68[0x7E - 0x68];
    u16 f7E;
    u8 pad80[0xC];
    u8 f8C;
    u8 pad8D[0xE0 - 0x8D];
    Hero *fE0;
} MobyVars;

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} MobyClass;

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[2];
    u8 class_slot;
    u8 pad23;
    MobyClass *class_data;
    u8 pad28[0xC];
    u16 mode_flags;
    u16 f36;
    u8 pad38[0x28];
    s32 tint_color;
    u8 f64;
    u8 f65;
    u8 pad66[0xE];
    s16 f74;
    u8 pad76[0xAC - 0x76];
    MobyVars *pvars;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    vu0_q fF0;
};

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x370];
    vu0_q f390[3];
} Skeleton;

typedef struct {
    u8 pad0[0x10];
    f32 f10, f14, f18;
    u8 pad1C[0x54];
} HeroSize;

struct Hero {
    s32 id;
    u8 pad4[0x10];
    HeroTable *methods;
    u8 pad18[8];
    vu0_q basis[4];
    u8 pad60[0x40];
    vu0_q position;
    union {
        vu0_q q;
        f32 f[4];
    } fB0;
    u8 padC0[0x30];
    vu0_q fF0;
    u8 pad100[0xF0];
    f32 f1F0, f1F4;
    u8 pad1F8[0xC];
    f32 radius;
    u8 pad208[0x38];
    f32 radius_squared;
    u8 pad244[0x634 - 0x244];
    void *f634;
    u8 pad638[0x1970 - 0x638];
    u8 camera_axes[0x40];
    f32 camera_heading;
    u8 pad19B4[0x1C];
    f32 camera_pitch;
    u8 pad19D4[0x1A60 - 0x19D4];
    vu0_q look_direction;
    u8 pad1A70[0x2C];
    s32 view_pad_index;
    u8 pad1AA0[8];
    s32 view_player_index;
    u8 pad1AAC[0x25CC - 0x1AAC];
    s32 state;
    u8 pad25D0[0x114];
    s32 inventory;
    u8 pad26E8[0x2C78 - 0x26E8];
    s32 position_history_index, position_history_count;
    u8 pad2C80[0x60];
    vu0_q camera_angles;
    vu0_q f2CF0[3];
    u8 pad2D20[0x100];
    f32 health;
    u8 pad2E24[0xC0];
    u8 body_type;
    u8 pad2EE5[7];
    HeroSize *f2EEC;
    Moby *moby;
    u8 pad2EF4[8];
    Skeleton *view_camera;
    u8 pad2F00[0x10];
    s32 player_index;
    s32 team;
    u8 pad2F18[0xC];
    f32 max_health;
    RemotePlayer *net_player;
    u8 pad2F2C[3];
    u8 f2F2F;
    u8 pad2F30[0xB0];
    u8 f2FE0[0x3A78 - 0x2FE0];
    s32 f3A78;
    u8 pad3A7C[0x3AB0 - 0x3A7C];
};

typedef struct {
    char player_names[10][16];
    u8 padA0[0x5A];
    u8 player_teams[10];
} MatchSetup;

typedef struct {
    u8 pad0[0x1F];
    s8 f1F;
} MatchRules;

extern Hero net_hero_records[];
extern HeroTable remote_hero_vtable;
extern struct { MatchSetup *f0; } match_setup;
extern MatchRules *match_rules;
extern HeroSize hero_type_settings[];
extern s32 camera_invert_pitch[3][10];
extern s32 camera_invert_yaw[3][10];
extern s32 camera_turn_speed_setting[3][10];
extern u8 D_0024B86C[];
extern u8 D_00248F80[];
extern Hero *hero_by_player[];
extern s32 D_00223120;

extern char *libc_strcpy(char *, const char *);
extern void copy_aligned(void *, const void *, u32);
extern void camera_state_reset(void *, vu0_q *, f32, f32, void *);
extern Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(Moby *);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_copy_placement(void *, void *);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern s32 hero_equip_weapon_slot(void *, s32);
extern void hero_give_weapon(Hero *, s32, s32, s32);
extern void weapon_set_ammo(s32, s32, s32);
extern s16 weapon_get_max_ammo(s32, s32);
extern s32 remote_hero_record_construct(void *);
extern s32 player_get_skin_class_id(s32);
extern void autoaim_table_add_moby(Moby *, s32);
extern void hero_init_defaults(void *);
extern void hero_skin_classes_register(void);
extern void *hero_construct_base(void *);
extern s32 vehicle_color_get(s32);

/* Sets up a hero's record. */
static __inline__ Hero *make_hero(Hero *hero) {
    hero_construct_base(hero);
    hero->methods = &remote_hero_vtable;
    remote_hero_record_construct(hero->f2FE0);
    return hero;
}

/* One row of a matrix. */
static __inline__ void set_row(vu0_q *m, f32 x, f32 y, f32 z) {
    *m = vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The three rows of a matrix from three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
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
    set_row(&m[0], cy * cz, cy * sz, -sy);
    set_row(&m[1], cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    set_row(&m[2], cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The same as a matrix of four rows. */
static __inline__ void euler_matrix(vu0_q *m, const f32 *angle) {
    euler_basis(m, angle);
    vu0_store_axis3(m);
}

/* A vector turned by a matrix. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(v, m);
    return saved[0];
}

/* Creates the hero of a player on another machine from the data he sent: sets up his record and his object, places it,
 * and starts his health, size, camera and weapon. */
void hero_net_spawn_remote(RemotePlayer *remote) {
    f32 turn[4];
    s32 player;
    Hero *hero;
    Moby *moby;
    vu0_q xy, zw;
    s32 i;
    s32 team;
    u8 color;

    hero_skin_classes_register();
    player = remote->f4->player_index;
    hero = make_hero(&net_hero_records[player]);
    moby = moby_spawn(player_get_skin_class_id(player), 0xF0);
    moby_copy_placement(moby, 0);
    moby->f74 = 0;
    team = match_setup.f0->player_teams[player];
    moby->mode_flags |= 0x10;
    moby->f36 = ((moby->f36 | 0x8000) & 0x87FF) | (team << 11);
    moby->tint_color = vehicle_color_get(team);
    turn[0] = remote->f4->f10;
    turn[1] = remote->f4->f14;
    turn[2] = remote->f4->f18;
    turn[3] = 0.0f;
    hero->methods->f2C(hero, moby, remote->f4, turn, player);
    color = remote->f4->color;
    hero->f2F2F = 0xFF;
    hero->body_type = color;
    hero->f2EEC = &hero_type_settings[hero->body_type];
    hero->id = remote->f4->uid;
    hero->team = remote->f4->team;
    hero->health = remote->f4->health;
    hero->max_health = remote->f4->health;
    for (i = 0; i < 3; i++) {
        camera_invert_pitch[i][player] = remote->f4->f58[i];
        camera_invert_yaw[i][player] = remote->f4->f64[i];
        camera_turn_speed_setting[i][player] = remote->f4->f70[i];
    }
    libc_strcpy(remote->f18, match_setup.f0->player_names[player]);
    hero->f3A78 = 0;
    if (hero->moby != 0) {
        hero->moby->pvars->f0 = &hero->moby->pvars->f50;
        hero->moby->pvars->f50 = hero->health;
        hero->moby->pvars->f54 = 50;
        hero->moby->pvars->f64 = 0.65f;
        hero->moby->pvars->f7E = hero->team;
        hero->moby->pvars->f8C = 1;
        hero->moby->pvars->fE0 = hero;
        hero->moby->mode_flags |= 0x1020;
        hero->moby->mode_flags |= 0x46;
        hero->moby->f36 |= 2;
        D_00248F80[hero->moby->class_slot] = D_00248F80[D_0024B86C[0]];
        hero->moby->class_data->kind = 5;
        hero->moby->f64 = 0x10;
        hero->moby->f65 = 0x20;
        hero->moby->position = hero->position;
        hero->moby->fF0 = hero->fB0.q;
        moby_update_bounds(hero->moby);
    }
    hero->position_history_count = 0;
    hero->position_history_index = 0;
    hero->radius = hero_type_settings[hero->body_type].f10;
    hero->radius_squared = hero_type_settings[hero->body_type].f10 * hero_type_settings[hero->body_type].f10;
    hero->f1F0 = hero_type_settings[hero->body_type].f14;
    hero->f1F4 = hero_type_settings[hero->body_type].f18;
    autoaim_table_add_moby(hero->moby, hero->player_index);
    if (hero->team == 0) {
        hero->moby->fBE |= 0x10;
        hero->moby->fBE &= ~8;
    } else if (hero->team == 1) {
        hero->moby->fBE |= 8;
        hero->moby->fBE &= ~0x10;
    }
    hero_by_player[player] = hero;
    hero->net_player = remote;
    hero_init_defaults(hero);
    hero->view_camera->f10 = hero->fB0.q;
    hero->camera_angles = hero->fB0.q;
    euler_basis(hero->view_camera->f390, hero->fB0.f);
    euler_matrix(hero->basis, hero->fB0.f);
    euler_basis(hero->moby->basis, hero->fB0.f);
    hero->look_direction = hero->basis[0];
    hero->camera_pitch = 0.0f;
    hero->camera_heading = hero->fB0.f[2];
    xy = vu0_pair_const_q(0, 0);
    zw = vu0_pair_const_q(0x3F333333, 0);
    hero->fF0 = vu0_join(xy, zw);
    hero->fF0 = turned(hero->fF0, hero->basis);
    hero->fF0 = vu0_add_xyz(hero->fF0, hero->position);
    copy_aligned(hero->f2CF0, hero->view_camera->f390, 0x30);
    camera_state_reset(hero->camera_axes, &hero->position, hero->fB0.f[2], 0.0f, hero->f634);
    hero->view_pad_index = 0;
    hero->view_player_index = hero->player_index;
    hero->look_direction = vector_from_angles(&D_00223120, 1.0f, hero->camera_heading, -hero->camera_pitch);
    hero_equip_weapon_slot(hero, 2);
    weapon_set_ammo(hero->inventory, 2, weapon_get_max_ammo(hero->inventory, 2));
    hero->state = 0;
    if (match_rules->f1F != 0) {
        hero_give_weapon(hero, 0x11, 0, -1);
    }
    hero_give_weapon(hero, 0x12, 0, -1);
    moby_set_anim(hero->moby, 0, -1, 0.0f);
}
