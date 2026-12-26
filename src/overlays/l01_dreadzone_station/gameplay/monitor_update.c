/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct {
    s32 kind;
    u8 pad4[0xC];
    f32 texture_top;
    f32 texture_height;
    s32 texture;
    u32 color;
    s32 shine;
    Moby *guest;
} Vars;
struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x11];
    u8 visible;
    u8 pad32[0xAC - 0x32];
    Vars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 flags;
    u8 padBF[0xF8 - 0xBF];
    f32 heading;
};
typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[8];
    f32 heading;
    u8 padBC[0x22F0 - 0xBC];
    s32 weapon_moby;
    u8 pad22F4[0x2340 - 0x22F4];
    s32 f2340;
    u8 pad2344[0x2EF0 - 0x2344];
    s32 moby;
} Player;
typedef union {
    vu0_q q;
    f32 f[4];
} Vec;

extern s32 game_state;
extern s32 draw_callbacks;
extern Player *hero_pointers[];

extern s32 monitor_init_vars(Moby *);
extern void moby_preview_reset(void);
extern void font_set_color_codes_level(s8);
extern s32 extra_view_add_moby(s32, s32);
extern void func_L00_005C8448(s32);
extern void memcard_screen_set_reply_level(s32);
extern s32 rand_int(s32, s32);
extern void monitor_spawn_child(Moby *, s32);
extern f32 angle_add(f32, f32);
extern void extra_view_set_camera(vu0_q *, vu0_q *);
extern f32 rand_range(f32, f32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void monitor_draw_screen(void *);
extern void monitor_scroll_advance(Moby *);

static inline s32 enter_state(Moby *moby)
{
    s32 first = (moby->flags ^ 1) & 1;

    if (first != 0) {
        moby->flags |= 1;
        return 1;
    }
    return 0;
}

static inline f32 distance(vu0_q a, vu0_q b)
{
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(a, a)), saved));
}

static inline s32 player_near(Moby *moby)
{
    Player *player;
    s32 i;
    s32 near = 0;

    for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
        if (player != 0 && distance(player->position, moby->position) < 32.0f) {
            near = 1;
        }
    }
    return near;
}

static inline vu0_q offset(f32 angle, f32 radius)
{
    f32 sc[2];
    s32 vf15;
    f32 x, y;
    vu0_q lanes = vu0_call_c60(angle, vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    x = sc[0] * radius;
    y = sc[1] * radius;
    return vu0_pack(vu0_pair_floats(y, x), vu0_pair_const(0, 0));
}

static inline void pick(Vars *vars)
{
    s32 clip;

    vars->shine = 0;
    vars->color = 0xAF303030;
    do {
        clip = rand_int(0, 2);
    } while (clip == vars->texture);
    vars->texture_top = rand_range(0.0f, 0.2f);
    vars->texture_height = rand_range(0.8f, 1.0f);
    vars->texture = clip + 0x62;
}

/* Updates a monitor moby by its kind: picks the picture, tint and picture height, and for kinds
   6 and 7 aims a camera in front of the hero or a guest when a player is within 32 units. */
void monitor_update(Moby *moby)
{
    Vars *vars = moby->vars;

    if (monitor_init_vars(moby)) return;
    if (game_state == 2) return;
    switch (vars->kind) {
    case 0:
        if (enter_state(moby)) {
            vars->texture_top = 0.0f;
            vars->texture_height = 1.0f;
            vars->shine = 1;
            vars->texture = 0x6A;
            vars->color = 0xAF303030;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        if (enter_state(moby)) {
            vars->texture_top = 0.0f;
            vars->texture_height = 1.0f;
            vars->shine = 1;
            vars->texture = vars->kind + 0x6A;
            vars->color = 0x9F303030;
        }
        break;
    case 5:
    case 12:
        if (enter_state(moby)) {
            vars->texture_top = 0.0f;
            vars->texture_height = 0.81f;
            vars->shine = 1;
            vars->texture = -1;
            vars->color = 0xBA404040;
        }
        break;
    case 6:
        moby_preview_reset();
        if (player_near(moby)) {
            Vec place;
            vars->texture_top = 0.0f;
            vars->texture_height = 1.0f;
            vars->shine = 1;
            vars->texture = 0x7C;
            vars->color = 0xDA303030;
            font_set_color_codes_level(1);
            extra_view_add_moby(hero_pointers[0]->moby, 1);
            extra_view_add_moby(hero_pointers[0]->weapon_moby, 1);
            extra_view_add_moby(hero_pointers[0]->f2340, 1);
            func_L00_005C8448(0x404040);
            memcard_screen_set_reply_level(0x191919);
            {
                /* FAKEMATCH: the disc copies the hero from $v0 to $a0 behind the first read. Both variables live in this one block and the
                 * first dies in the copy, so local-alloc gives them the same register and the move is lost; the two names keep it. */
                register Player *first __asm__("$2") = hero_pointers[0];
                register Player *hero __asm__("$4"); /* FAKEMATCH: see above */

                place.q = vu0_set_xyz(place.q, offset(first->heading, 5.0f));
                hero = first;
                place.q = vu0_add_xyz(place.q, hero->position);
                place.f[2] += 1.0f;
                {
                    Vec final;
                    {
                        Vec turn;

                        turn.q = 0;
                        turn.f[2] = angle_add(hero->heading, 3.1415927f);
                        turn.f[3] = 1.0f;
                        final.q = turn.q;
                    }
                    extra_view_set_camera(&place.q, &final.q);
                }
            }
        } else {
            pick(vars);
        }
        break;
    case 7:
        if (enter_state(moby)) monitor_spawn_child(moby, 0x1BC5);
        moby_preview_reset();
        if (player_near(moby)) {
            Vec place;
            vars->texture_top = 0.0f;
            vars->texture_height = 1.0f;
            vars->shine = 1;
            vars->texture = 0x7C;
            vars->color = 0xDA303030;
            font_set_color_codes_level(1);
            extra_view_add_moby((s32)vars->guest, 1);
            func_L00_005C8448(0x404040);
            memcard_screen_set_reply_level(0x190919);
            place.q = vu0_set_xyz(place.q, offset(vars->guest->heading, 5.0f));
            place.q = vu0_add_xyz(place.q, vars->guest->position);
            place.f[2] += 1.3f;
            {
                Vec final;
                {
                    Vec turn;

                    turn.q = 0;
                    turn.f[2] = angle_add(vars->guest->heading, 3.1415927f);
                    turn.f[3] = 1.0f;
                    final.q = turn.q;
                }
                extra_view_set_camera(&place.q, &final.q);
            }
        } else {
            pick(vars);
        }
        break;
    case 8:
    case 11:
        if (enter_state(moby)) {
            vars->texture_top = 0.0f;
            vars->texture_height = 1.0f;
            vars->shine = 1;
            vars->texture = 0x7C;
            vars->color = 0xDA303030;
        }
        break;
    case 9:
        if (enter_state(moby)) {
            vars->texture_top = 0.0f;
            vars->texture_height = 1.0f;
            vars->shine = 1;
            vars->texture = rand_int(0x6B, 0x6E);
            vars->color = 0x9F303030;
        }
    case 10:
        if (enter_state(moby)) {
            vars->texture_top = 0.0f;
            vars->texture_height = 1.0f;
            vars->shine = 0;
            vars->texture = 0x6A;
            vars->color = 0xAF303030;
        }
        break;
    case 13:
        if (enter_state(moby)) {
            vars->texture_top = 0.0f;
            vars->texture_height = 1.0f;
            vars->shine = 1;
            vars->texture = 0x7C;
            vars->color = 0xDA303030;
        }
        break;
    case 14:
        pick(vars);
        break;
    }
    if (moby->visible) callback_list_append(&draw_callbacks, monitor_draw_screen, moby);
    monitor_scroll_advance(moby);
}
