#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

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
} State;

typedef struct {
    u8 pad0[0x2F14];
    s32 f2F14;
    u8 pad2F18[0x31F0 - 0x2F18];
} Player;

typedef struct {
    f32 dt;
    s32 team;
    s32 id;
} Msg0;

extern void func_0053CB20(s32 *, void *, s32);
extern void sound_play_moby(s32, s32, u8 *);
extern s32 func_00511298(u8 *);
extern void func_L41_00625710(s32, s32, s32);
extern s32 func_L00_005C98F0(s16, s16, u32, s32);
extern s32 D_0021E694;
extern s32 *hero_count_ptr;
extern Player D_00347AA0[];

static inline s32 team_of(Player *pl) {
    return pl->f2F14;
}

/* Applies a capture point event: type 0 adds progress and sets the contending team, type 1 sets
   the progress, and type 2 gives the point to a team. */
void func_L41_00441068(u8 *moby, s32 *event) {
    f32 progress_delta;
    s32 team;
    s32 id;
    f32 f;
    s32 a;
    s32 b;
    State *vars;
    u32 kind;
    s32 i;
    Player *p;
    Player *q;

    kind = *event & 0xF;
    vars = *(State **)(moby + 0xAC);
    switch (kind) {
    case 0:
        id = -1;
        progress_delta = 0.0f;
        team = 10;
        func_0053CB20(event, &progress_delta, 4);
        func_0053CB20(event, &team, 4);
        func_0053CB20(event, &id, 4);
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
        if (D_0021E694 == 1) {
            p = D_00347AA0;
            i = 0;
            if (i < *hero_count_ptr) {
                q = p;
                do {
                    s32 t;
                    t = p->f2F14;
                    if (team != t && t == vars->owner_team) {
                        func_L00_005C98F0(0x299D, 0x314, 3600, 2);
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
        func_0053CB20(event, &f, 4);
        vars->progress = f;
        break;
    case 2:
        kind = vars->contender_team;
        a = kind;
        b = *(s32 *)((u8 *)vars + 0x10);
        func_0053CB20(event, &a, 4);
        func_0053CB20(event, &b, 4);
        vars->owner_team = a;
        vars->contender_team = a;
        vars->f10 = b;
        vars->f30 = -1;
        moby[0x67] = 1;
        sound_play_moby(3, 0, moby);
        func_L41_00625710(func_00511298(moby), event[1], a);
        break;
    }
}
