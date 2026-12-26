/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

struct TransporterVars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[2];
    u8 shade;
    u8 pad24[0x88];
    struct TransporterVars *vars;
    u8 padB0[0xC];
    s16 kind;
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

typedef struct {
    s32 f0;
    s32 mission;
    s32 place;
} Entry;

typedef struct {
    s32 f0;
    s32 (*call)(Moby *);
} Action;

typedef struct {
    u8 pad0[0xA];
    s16 pending;
} Menu;

extern Menu level_change_state;
extern u32 tip_seen_bits[];
extern u8 level_progress[];
extern s32 *hero_count_ptr;
extern s32 game_state;
extern s32 game_frame_count;
extern s32 current_level;
extern s32 D_0021E894;
extern s32 D_0021E89C;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern s32 current_mission;
extern f32 camera_blend_weights_full;
extern s32 D_00222B70[2];
extern s32 D_00222CC8;
extern Moby *moby_array;
extern Cuboid *level_cuboids;
extern s32 D_00223BE8;
extern u8 popup_queue[];
extern Hero *hero_pointers[];

extern int popup_queue_push(void *, s32);
extern int popup_queue_show_next_pal(void *);
extern void memcard_request_autosave(s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern Action *class_vtable_get_pal(s32, s32, s32);
extern s32 prompt_claim_pal(s32, s32, s32);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void hero_show_weapons(Hero *);
extern s32 hero_vehicle_is_wrecked(Hero *);
extern void views_set_black(void);
extern s32 tip_marker_init(Moby *);
extern void camera_start_blend(s32, f32);
extern Entry *mission_get_record(s32);
extern s32 challenge_check_result(Moby *);
extern s32 mission_moby_take_out_if_marked(Moby *);
extern s32 player_prompt_release(s32, s32);
extern void water_start_ripple_patch(s32, s32);
extern void func_L01_00636C58(void);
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

/* Whether the current entry of the planet has nothing that can be started now.
 * The answer is a 64-bit value: with an s32 GCC shares its 1 with the compares of the planet. */
static __inline__ u64 is_blocked(void) {
    u64 blocked;
    s32 flags;
    Entry *entry;
    s32 slot;

    blocked = 1;
    if (level_change_state.pending != 0) {
        flags = level_progress[current_mission * 12 + ((current_level - 1) % 20) * 0x304 + 8];
        if (((flags >> 2) & 1) || ((current_level == 1 || current_level == 0x15) && current_mission == 1)) {
            blocked = 1;
        } else {
            blocked = 1;
            slot = current_mission;
            entry = mission_get_record(slot);
            if (entry != 0) {
                if (entry->mission != -1) {
                    blocked = 0;
                } else if (entry->place != -1) {
                    Moby *moby = moby_array + entry->place;
                    Action *start = class_vtable_get_pal(moby->kind, 0x13, 0xC);
                    Action *busy = class_vtable_get_pal(moby->kind, 0x14, 8);

                    if (start != 0 && start->call != 0 && busy != 0 && busy->call != 0 && busy->call(moby) == 0) {
                        Action *check = 0;

                        if (moby->kind == 0xF6E) {
                            check = class_vtable_get_pal(0xF6E, 0, 8);
                        }
                        if (check == 0 || check->call == 0 || check->call(moby) != 0) {
                            blocked = 0;
                        }
                    }
                }
            }
        }
    }
    return blocked;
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
        if (vars->f7F == 0 || game_state != 0 || D_0021E894 != -2) {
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
        if (popup_queue_show_next_pal(popup_queue) == 0) {
            break;
        }
        clear_pads();
        prompt_claim_pal(0, 5, 0);
        lock_heroes();
        vars->has_departed = 1;
        if (camera_blend_weights_full >= 0.83f) {
            camera_blend_weights_full = 1.0f;
            func_L01_00636C58();
        }
        func_00474368(moby, 2, -1);
        break;
    }
    case 2: {
        if (first_time(&moby->flags, 1)) {
            if (vars->mission == 0x84 || vars->mission == 0x7F) {
                D_00222B70[0] = 1;
                D_00222B70[1] = 0x34;
            }
            if (vars->f7D) {
                D_00223BE8 = D_00222CC8;
                D_00222CC8 = 0;
            }
        }
        if (game_state != 2 && D_0021E894 != 2 && game_state != 1 && D_0021E894 != 1 && game_frame_count < 300 && camera_blend_weights_full > 0.7f) {
            camera_blend_weights_full = 1.0f;
        }
        lock_heroes();
        clear_pads();
        prompt_claim_pal(0, 5, 0);
        if (game_mode_in_cutscene() || game_state == 2 || D_0021E894 == 2 || game_state == 1 || D_0021E894 == 1) {
            break;
        }
        if (vars->planet == -1 || level_asset_load_get_current() != vars->planet) {
            Hero *hero;
            s32 i;

            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != 0) {
                    u64 blocked;

                    if (vars->place != -1) {
                        Cuboid *place = level_cuboids + vars->place;

                        spot = vu0_add_xyz(vu0_scale_xyz(vu0_scale_xyz(place->side, vu0_lit_x(2.0f)), vu0_float_x(i)),
                                           place->center);
                        hero_teleport(hero, &spot, &place->turn, 0, 1, 1, 0, 1);
                    }
                    blocked = is_blocked();
                    if ((vars->planet == -1 || level_asset_load_get_current() != vars->planet) && blocked) {
                        camera_start_blend(i, 15.0f);
                    } else {
                        views_set_black();
                    }
                }
            }
        }
        if (D_0021E8A4 == 0 && coop_campaign_active == 1) {
            D_0021E89C = 1;
        }
        if (vars->f7D) {
            D_00222CC8 = D_00223BE8;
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

                func_00474368(pad, 3, -1);
                pad = next_of(other);
            }
        }
        free_heroes();
        func_00474368(moby, 3, -1);
        break;
    }
    }
    if (vars->planet != -1 && level_asset_load_get_current() == vars->planet && challenge_check_result(moby)) {
        views_set_black();
    }
}
