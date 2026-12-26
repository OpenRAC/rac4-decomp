#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 progress;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 holder_id;
    s32 hold_time;
    s32 progress_time;
    s32 f1C;
    s32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
    f32 f30;
    s32 f34;
    s32 f38;
} CrankVars;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(void *, s32, s32, s32, s32);
} Vt;

typedef struct {
    u8 pad0[0x40];
    s32 f40;
} Info;

typedef struct {
    u8 pad0[4];
    Info *f4;
} Info2;

typedef struct {
    u8 pad0[0x14];
    Vt *methods;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
    u8 pad266E[0x2F10 - 0x266E];
    s32 player_index;
    s32 team;
    u8 pad2F18[0x2F28 - 0x2F18];
    Info2 *net_player;
    u8 pad2F2C[0x31F0 - 0x2F2C];
} Player;

extern void guber_event_read(s32 *, void *, s32);
extern void func_00474368(u8 *, s32, s32);
extern void crank_release_player_pal(u8 *, s32);
extern s32 moby_guber_uid(u8 *);
extern void func_L41_00629FE8(s32, s32, s32);
extern void help_message_show_with_cooldown(s32, s32, s32, s32);
extern Player *hero_list_full[];
extern s32 is_multiplayer;
extern s32 *hero_count_ptr;
extern Player local_heroes[];

/* Handles the events of an object that a hero can turn, probably a bolt crank: event 1 gives it
   to a hero (the newer time wins, then the lower id) or releases it, and event 0 updates its
   progress, which is complete at -1 or 1. */
void crank_handle_event(u8 *moby, s32 *event) {
    u8 flag;
    s32 hero_id;
    s32 event_time;
    f32 progress;
    s32 a10;
    s32 a14;
    s32 a18;
    s32 a1C;
    CrankVars *vars;
    u32 kind;
    s32 ok;
    Player *hero;
    Player *pl0;
    Player *p;
    Player *q;
    s32 i;

    kind = *event & 0xF;
    vars = *(CrankVars **)(moby + 0xAC);
    switch (kind) {
    case 1:
        guber_event_read(event, &hero_id, 4);
        guber_event_read(event, &event_time, 4);
        if (hero_id == -1) {
            if (event_time > vars->hold_time) {
                vars->hold_time = event_time;
                crank_release_player_pal(moby, 0);
            }
            break;
        }
        ok = 0;
        if (vars->holder_id == -1) {
            ok = 1;
        } else if (vars->holder_id != hero_id) {
            if (event_time > vars->hold_time) {
                ok = 1;
            } else if (event_time == vars->hold_time) {
                if (hero_id < vars->holder_id) ok = 1; else ok = 0;
            }
            if (ok) {
                crank_release_player_pal(moby, 0);
            }
        }
        hero = hero_list_full[hero_id];
        if (ok && hero != NULL) {
            vars->hold_time = event_time;
            vars->f2C = 0;
            vars->holder_id = hero->player_index;
            hero->methods->f3C(hero, 0x37, 1, 1, 1);
            moby[0x30] = 0xFF;
            if (vars->f34 == 0) {
                func_00474368(moby, 3, -1);
                if (hero->net_player->f4->f40 == 0) {
                    func_00474368(moby, 4, -1);
                }
            } else {
                func_00474368(moby, 3, -1);
            }
            vars->f38 = 0;
            *(f32 *)((u8 *)vars + 0x30) = vars->progress * (vars->f28 * 6.2831855f);
            if (is_multiplayer == 1) {
                p = local_heroes;
                i = 0;
                if (i < *hero_count_ptr) {
                    q = p;
                    do {
                        s32 t;
                        t = p->team;
                        if (hero->team != t && t == vars->f4) {
                            help_message_show_with_cooldown(0x299D, 0x314, 3000, 2);
                        }
                        q++;
                        i++;
                        p = q;
                    } while (i < *hero_count_ptr);
                }
            }
        } else {
            moby[0x30] = 0x20;
        }
        break;
    case 0:
        guber_event_read(event, &progress, 4);
        guber_event_read(event, &a10, 4);
        guber_event_read(event, &a14, 4);
        guber_event_read(event, &flag, 1);
        guber_event_read(event, &a18, 4);
        guber_event_read(event, &a1C, 4);
        if (flag) {
            crank_release_player_pal(moby, 0);
        }
        if (vars->progress_time < (s32)(event[1] + ((u32)event[0] >> 14))) {
            pl0 = NULL;
            if (vars->holder_id >= 0) {
                pl0 = hero_list_full[vars->holder_id];
            }
            if (a10 != 0 || pl0 == NULL || pl0->is_local == 0) {
                vars->progress = progress;
                vars->f4 = a18;
                vars->f8 = a1C;
            }
            vars->progress_time = event[1] + ((u32)event[0] >> 14);
            vars->f24 = progress;
            if (vars->progress == -1.0f || vars->progress == 1.0f) {
                vars->f20 = a14;
                moby[0x67] = 1;
                if (is_multiplayer == 1) {
                    func_L41_00629FE8(moby_guber_uid(moby), event[1], a1C);
                }
            }
            if (vars->f34 != 0 && a10 != 0) {
                if (vars->progress == 1.0f) {
                    func_00474368(moby, 5, -1);
                } else if (moby[0x20] == 5) {
                    func_00474368(moby, 1, -1);
                }
            }
        }
        break;
    }
}
