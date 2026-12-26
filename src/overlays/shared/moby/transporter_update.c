/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

struct TransporterVars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[2];
    u8 shade;
    u8 pad24[0x88];
    struct TransporterVars *vars;
    u8 padB0[0xE];
    u8 flags;
    u8 padBF[0x41];
} Moby;

typedef struct TransporterVars {
    u8 pad00[0x6C];
    s32 mission;
    u8 pad70;
    u8 again;
    s8 does_autosave;
    u8 pad73;
    s32 place;
    s32 next;
    u8 f7C;
    u8 f7D;
    u8 has_departed;
    u8 f7F;
    u8 ready;
    u8 pad81[3];
    Moby *chain;
    s32 planet;
} TransporterVars;

typedef struct {
    u8 pad0000[0x3D0];
    s16 lock;
    u8 pad03D2[0x61];
    u8 busy;
    u8 pad0434[0x2198];
    s32 state;
    u8 pad25D0[0x850];
    f32 health;
    u8 pad2E24[0xCC];
    Moby *moby;
} Hero;

typedef struct {
    vu0_q f00;
    vu0_q side;
    vu0_q f20;
    vu0_q center;
    u8 pad40[0x30];
    vu0_q turn;
} Cuboid;

extern u32 tip_seen_bits[];
extern u8 level_progress[];
extern s32 *hero_count_ptr;
extern s32 game_state;
extern s32 game_frame_count;
extern s32 current_level;
extern s32 D_0021E814;
extern s32 D_0021E81C;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 current_mission;
extern f32 camera_blend_weights;
extern s32 D_00222A70[2];
extern s32 D_00222BC8;
extern Moby *moby_array;
extern Cuboid *level_cuboids;
extern s32 D_00223AE8;
extern u8 popup_queue[];
extern Hero *hero_pointers[];

extern int popup_queue_push(void *, s32);
extern int popup_queue_show_next(void *);
extern void memcard_request_autosave(s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 prompt_claim(s32, s32, s32);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void hero_show_weapons(Hero *);
extern s32 hero_vehicle_is_wrecked(Hero *);
extern void views_set_black(void);
extern s32 tip_marker_init(Moby *);
extern void camera_start_blend(s32, f32);
extern s32 challenge_check_result(Moby *);
extern s32 mission_moby_take_out_if_marked(Moby *);
extern s32 player_prompt_release(s32, s32);
extern void water_start_ripple_patch(s32, s32);
extern void func_L01_00631C70(void);
extern s32 game_mode_in_cutscene(void);
extern s32 level_asset_load_get_current(void);

/* The next pad of a chain, or 0 at its end. */
static __inline__ Moby *next_of(TransporterVars *vars) {
    if (vars->chain != 0) {
        return vars->chain;
    }
    if (vars->next != -1) {
        return moby_array + vars->next;
    }
    return 0;
}

/* Clears the buttons of every pad. */
static __inline__ void clear_pads(void) {
    s32 i;

    for (i = 0; i < *hero_count_ptr; i++) {
        player_prompt_release(i, 1);
        player_prompt_release(i, 2);
        player_prompt_release(i, 15);
        player_prompt_release(i, 12);
        player_prompt_release(i, 11);
    }
}

/* Takes the controls from every hero. */
static __inline__ void lock_heroes(void) {
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            water_start_ripple_patch(i, 2);
            hero->lock = 2;
        }
    }
}

/* Gives the controls back to every hero and shows them fully. */
static __inline__ void free_heroes(void) {
    Hero *hero;
    s32 i;

    for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
        if (hero != 0) {
            hero->lock = 0;
            hero_show_weapons(hero);
            hero->moby->shade = 0x80;
        }
    }
}

/* Whether a flag was still clear; sets it. */
static __inline__ s32 first_time(u8 *flags, s32 flag) {
    if ((*flags ^ flag) & flag) {
        *flags |= flag;
        return 1;
    }
    return 0;
}

/* Updates a transporter: when all heroes are ready it takes them to its place or to the next planet. */
void transporter_update(Moby *moby) {
    TransporterVars *vars = moby->vars;
    vu0_q spot;

    if (vars->planet != -1 && mission_moby_take_out_if_marked(moby)) {
        return;
    }
    if (tip_marker_init(moby)) {
        return;
    }
    switch (moby->state) {
    case 1: {
        s32 held;
        Hero *hero;
        s32 i;

        if (game_frame_count < 5 && (vars->mission == 0x84 || vars->mission == 0x7F)) {
            break;
        }
        if (vars->f7F == 0 || game_state != 0 || D_0021E814 != -2) {
            break;
        }
        held = 0;
        for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
            if (hero != 0 &&
                (hero->health <= 0.0f || hero->state == 0x39 || hero->state == 0x68 || hero->state == 0x6A ||
                 hero->state == 0x76 || hero->state == 0x7A || hero->state == 0x7B || hero->state == 0x7E ||
                 hero->state == 0x7F || hero->state == 0x94 || hero->state == 0x99 || hero_vehicle_is_wrecked(hero) ||
                 hero->busy)) {
                held = 1;
            }
        }
        if (held) {
            break;
        }
        if ((tip_seen_bits[(u32)vars->mission >> 5] & (1 << (vars->mission & 0x1F))) && vars->again == 0 &&
            (vars->f7C == 0 || level_progress[current_mission * 12 + ((current_level - 1) % 20) * 0x304 + 9] == 0)) {
            break;
        }
        if (vars->ready == 0) {
            Moby *pad;
            TransporterVars *other;

            vars->ready = 1;
            for (pad = moby; pad != 0; pad = next_of(other)) {
                other = pad->vars;
                if (popup_queue_push(popup_queue, other->mission) == 0) {
                    if (pad == moby) {
                        vars->ready = 0;
                    }
                    break;
                }
            }
        }
        if (popup_queue_show_next(popup_queue) == 0) {
            break;
        }
        clear_pads();
        prompt_claim(0, 5, 0);
        lock_heroes();
        vars->has_departed = 1;
        if (camera_blend_weights >= 0.83f) {
            camera_blend_weights = 1.0f;
            func_L01_00631C70();
        }
        moby_set_state(moby, 2, -1);
        break;
    }
    case 2: {
        if (first_time(&moby->flags, 1)) {
            if (vars->mission == 0x84 || vars->mission == 0x7F) {
                D_00222A70[0] = 1;
                D_00222A70[1] = 0x34;
            }
            if (vars->f7D) {
                D_00223AE8 = D_00222BC8;
                D_00222BC8 = 0;
            }
        }
        if (game_state != 2 && D_0021E814 != 2 && game_state != 1 && D_0021E814 != 1 && game_frame_count < 300 && camera_blend_weights > 0.7f) {
            camera_blend_weights = 1.0f;
        }
        lock_heroes();
        clear_pads();
        prompt_claim(0, 5, 0);
        if (game_mode_in_cutscene() || game_state == 2 || D_0021E814 == 2 || game_state == 1 || D_0021E814 == 1) {
            break;
        }
        if (vars->planet == -1 || level_asset_load_get_current() != vars->planet) {
            Hero *hero;
            s32 i;

            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != 0) {
                    if (vars->place != -1) {
                        Cuboid *place = level_cuboids + vars->place;

                        spot = vu0_add_xyz(vu0_scale_xyz(vu0_scale_xyz(place->side, vu0_lit_x(2.0f)), vu0_float_x(i)),
                                           place->center);
                        hero_teleport(hero, &spot, &place->turn, 0, 1, 1, 0, 1);
                    }
                    if (vars->planet == -1 || level_asset_load_get_current() != vars->planet) {
                        camera_start_blend(i, 15.0f);
                    } else {
                        views_set_black();
                    }
                }
            }
        }
        if (multiplayer_match_mode == 0 && coop_campaign_active == 1) {
            D_0021E81C = 1;
        }
        if (vars->f7D) {
            D_00222BC8 = D_00223AE8;
        }
        if (vars->does_autosave != 0 && vars->has_departed != 0) {
            memcard_request_autosave(0, -1);
        }
        if (vars->chain != 0 || vars->next != -1) {
            Moby *pad = vars->chain;

            if (pad == 0) {
                pad = moby_array + vars->next;
            }
            while (pad != 0) {
                TransporterVars *other = pad->vars;

                moby_set_state(pad, 3, -1);
                pad = next_of(other);
            }
        }
        free_heroes();
        moby_set_state(moby, 3, -1);
        break;
    }
    }
    if (vars->planet != -1 && level_asset_load_get_current() == vars->planet && challenge_check_result(moby)) {
        views_set_black();
    }
}
