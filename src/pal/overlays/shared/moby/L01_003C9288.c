/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

struct Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[2];
    u8 shade;
    u8 pad24[0x88];
    struct Vars *vars;
    u8 padB0[0xC];
    s16 kind;
    u8 flags;
    u8 padBF[0x41];
} Moby;

typedef struct Vars {
    u8 pad00[0x6C];
    s32 mission;
    u8 pad70;
    u8 again;
    s8 f72;
    u8 pad73;
    s32 place;
    s32 next;
    u8 f7C;
    u8 f7D;
    u8 f7E;
    u8 f7F;
    u8 ready;
    u8 pad81[3];
    Moby *chain;
    s32 planet;
} Vars;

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

extern Menu D_001DFCC0;
extern u32 tip_seen_bits[];
extern u8 level_progress[];
extern s32 *hero_count_ptr;
extern s32 D_0021DE3C;
extern s32 game_frame_count;
extern s32 current_level;
extern s32 D_0021E894;
extern s32 D_0021E89C;
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern s32 current_mission;
extern f32 D_00222B50;
extern s32 D_00222B70[2];
extern s32 D_00222CC8;
extern Moby *moby_array;
extern Cuboid *level_cuboids;
extern s32 D_00223BE8;
extern u8 D_00243500[];
extern Hero *hero_pointers[];

extern int func_0045D048(void *, s32);
extern int func_0045D188(void *);
extern void func_00469B80(s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern Action *func_0046DD08(s32, s32, s32);
extern s32 func_0047C138(s32, s32, s32);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void func_00524BC0(Hero *);
extern s32 func_00540958(Hero *);
extern void func_L00_005B3E80(void);
extern s32 func_L01_003C9C18(Moby *);
extern void func_L01_0053AB18(s32, f32);
extern Entry *func_L01_00588328(s32);
extern s32 func_L01_00589E70(Moby *);
extern s32 func_L01_0058A000(Moby *);
extern s32 func_L01_005A5040(s32, s32);
extern void water_start_ripple_patch(s32, s32);
extern void func_L01_00636C58(void);
extern s32 func_L01_00636CA0(void);
extern s32 func_L01_006585C8(void);

/* The next pad of a chain, or 0 at its end. */
static __inline__ Moby *next_of(Vars *vars) {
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
        func_L01_005A5040(i, 1);
        func_L01_005A5040(i, 2);
        func_L01_005A5040(i, 15);
        func_L01_005A5040(i, 12);
        func_L01_005A5040(i, 11);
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
            func_00524BC0(hero);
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
    if (D_001DFCC0.pending != 0) {
        flags = level_progress[current_mission * 12 + ((current_level - 1) % 20) * 0x304 + 8];
        if (((flags >> 2) & 1) || ((current_level == 1 || current_level == 0x15) && current_mission == 1)) {
            blocked = 1;
        } else {
            blocked = 1;
            slot = current_mission;
            entry = func_L01_00588328(slot);
            if (entry != 0) {
                if (entry->mission != -1) {
                    blocked = 0;
                } else if (entry->place != -1) {
                    Moby *moby = moby_array + entry->place;
                    Action *start = func_0046DD08(moby->kind, 0x13, 0xC);
                    Action *busy = func_0046DD08(moby->kind, 0x14, 8);

                    if (start != 0 && start->call != 0 && busy != 0 && busy->call != 0 && busy->call(moby) == 0) {
                        Action *check = 0;

                        if (moby->kind == 0xF6E) {
                            check = func_0046DD08(0xF6E, 0, 8);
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
void func_L01_003C9288(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q spot;

    if (vars->planet != -1 && func_L01_0058A000(moby)) {
        return;
    }
    if (func_L01_003C9C18(moby)) {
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
        if (vars->f7F == 0 || D_0021DE3C != 0 || D_0021E894 != -2) {
            break;
        }
        held = 0;
        for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
            if (hero != 0 &&
                (hero->health <= 0.0f || hero->state == 0x39 || hero->state == 0x68 || hero->state == 0x6A ||
                 hero->state == 0x76 || hero->state == 0x7A || hero->state == 0x7B || hero->state == 0x7E ||
                 hero->state == 0x7F || hero->state == 0x94 || hero->state == 0x99 || func_00540958(hero) ||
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
            Vars *other;

            vars->ready = 1;
            for (pad = moby; pad != 0; pad = next_of(other)) {
                other = pad->vars;
                if (func_0045D048(D_00243500, other->mission) == 0) {
                    if (pad == moby) {
                        vars->ready = 0;
                    }
                    break;
                }
            }
        }
        if (func_0045D188(D_00243500) == 0) {
            break;
        }
        clear_pads();
        func_0047C138(0, 5, 0);
        lock_heroes();
        vars->f7E = 1;
        if (D_00222B50 >= 0.83f) {
            D_00222B50 = 1.0f;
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
        if (D_0021DE3C != 2 && D_0021E894 != 2 && D_0021DE3C != 1 && D_0021E894 != 1 && game_frame_count < 300 && D_00222B50 > 0.7f) {
            D_00222B50 = 1.0f;
        }
        lock_heroes();
        clear_pads();
        func_0047C138(0, 5, 0);
        if (func_L01_00636CA0() || D_0021DE3C == 2 || D_0021E894 == 2 || D_0021DE3C == 1 || D_0021E894 == 1) {
            break;
        }
        if (vars->planet == -1 || func_L01_006585C8() != vars->planet) {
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
                    if ((vars->planet == -1 || func_L01_006585C8() != vars->planet) && blocked) {
                        func_L01_0053AB18(i, 15.0f);
                    } else {
                        func_L00_005B3E80();
                    }
                }
            }
        }
        if (D_0021E8A4 == 0 && D_0021E8A8 == 1) {
            D_0021E89C = 1;
        }
        if (vars->f7D) {
            D_00222CC8 = D_00223BE8;
        }
        if (vars->f72 != 0 && vars->f7E != 0) {
            func_00469B80(0, -1);
        }
        if (vars->chain != 0 || vars->next != -1) {
            Moby *pad = vars->chain;

            if (pad == 0) {
                pad = moby_array + vars->next;
            }
            while (pad != 0) {
                Vars *other = pad->vars;

                func_00474368(pad, 3, -1);
                pad = next_of(other);
            }
        }
        free_heroes();
        func_00474368(moby, 3, -1);
        break;
    }
    }
    if (vars->planet != -1 && func_L01_006585C8() == vars->planet && func_L01_00589E70(moby)) {
        func_L00_005B3E80();
    }
}
