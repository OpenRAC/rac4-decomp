#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 progress;
    s32 owner_team;
    s32 contender_team;
    s32 fC;
    s32 f10;
    u8 pad14[0x2C - 0x14];
    f32 f2C;
    s32 f30;
    u8 pad34[0x3C - 0x34];
    f32 f3C;
} CapturePointVars;

typedef struct {
    u8 pad0[0x2F14];
    s32 team;
    u8 pad2F18[0x31F0 - 0x2F18];
} Player;

typedef struct {
    f32 dt;
    s32 team;
    s32 id;
} Msg0;

extern void guber_event_read(s32 *, void *, s32);
extern void sound_play_moby_pal(s32, s32, u8 *);
extern s32 moby_guber_uid(u8 *);
extern void func_L41_00629FE8(s32, s32, s32);
extern s32 help_message_show_with_cooldown(s16, s16, u32, s32);
extern s32 is_multiplayer;
extern s32 *hero_count_ptr;
extern Player local_heroes[];

static inline s32 team_of(Player *pl) {
    return pl->team;
}

/* Applies a capture point event: type 0 adds progress and sets the contending team, type 1 sets
   the progress, and type 2 gives the point to a team. */
void capture_point_handle_event(u8 *moby, s32 *event) {
    f32 progress_delta;
    s32 team;
    s32 id;
    f32 f;
    s32 a;
    s32 b;
    CapturePointVars *vars;
    u32 kind;
    s32 i;
    Player *p;
    Player *q;

    kind = *event & 0xF;
    vars = *(CapturePointVars **)(moby + 0xAC);
    switch (kind) {
    case 0:
        id = -1;
        progress_delta = 0.0f;
        team = 10;
        guber_event_read(event, &progress_delta, 4);
        guber_event_read(event, &team, 4);
        guber_event_read(event, &id, 4);
        vars->f3C += progress_delta;
        vars->f2C += 1.0f;
        if (moby[0x67] != 1) {
            if (vars->owner_team == 10) {
                vars->contender_team = team;
            } else if (team != vars->owner_team) {
                vars->contender_team = team;
            }
        }
        *(s32 *)((u8 *)vars + 0x10) = id;
        if (is_multiplayer == 1) {
            p = local_heroes;
            i = 0;
            if (i < *hero_count_ptr) {
                q = p;
                do {
                    s32 t;
                    t = p->team;
                    if (team != t && t == vars->owner_team) {
                        help_message_show_with_cooldown(0x299D, 0x314, 3000, 2);
                    }
                    q++;
                    i++;
                    p = q;
                } while (i < *hero_count_ptr);
            }
        }
        break;
    case 1:
        f = vars->progress;
        guber_event_read(event, &f, 4);
        vars->progress = f;
        break;
    case 2:
        kind = vars->contender_team;
        a = kind;
        b = *(s32 *)((u8 *)vars + 0x10);
        guber_event_read(event, &a, 4);
        guber_event_read(event, &b, 4);
        vars->owner_team = a;
        vars->contender_team = a;
        vars->f10 = b;
        vars->f30 = -1;
        moby[0x67] = 1;
        sound_play_moby_pal(3, 0, moby);
        func_L41_00629FE8(moby_guber_uid(moby), event[1], a);
        break;
    }
}
