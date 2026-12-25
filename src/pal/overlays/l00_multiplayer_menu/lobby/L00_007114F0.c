#include "common.h"
#include "pal/dialog_71d890.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu.h"
#include "pal/request_761c88.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"

typedef struct Member {
    u8 pad0[0x1C];
    s32 x1C;
} Member;

typedef struct Team {
    s32 x0;
    s32 x4;
    Member **x8;
} Team;

typedef struct Teams {
    u8 x0;
    s32 x4;
    u8 pad8[0x28];
    Team x30[1];
} Teams;

typedef struct Session {
    u8 pad0[0x34];
    s32 *x34;
    u8 pad38[0x14];
    Teams *x4C;
} Session;

extern s32 D_L00_003F41E0[];
extern char D_L00_00220BF0[];
/* Keep the retail gp-relative load. The strong definition is in L00_00713698.c. */
s32 D_L00_00220BCC __attribute__((weak)) = -1;
extern const char *func_0045E850(s32 id);
extern s32 libc_sprintf(char *destination, const char *format, ...);
extern s32 func_L00_0070D8B0(PalRequest761C88 *request);

/* Returns the current team of teams, or 0 when there is none. */
static inline Team *func_L00_007114F0_team(Teams *teams)
{
    Team *team = 0;

    if (teams->x0 != 0 && teams->x4 >= 0) {
        team = &teams->x30[teams->x4];
    }
    return team;
}

/* Returns 1 when id is a member of the current team of teams. */
static inline u8 func_L00_007114F0_has(Teams *teams, s32 id)
{
    s32 found = 0;
    Team *team = func_L00_007114F0_team(teams);
    s32 i;

    if (team != 0) {
        for (i = 0; i < team->x4; i++) {
            if (team->x8[i]->x1C == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Sends a request for player id until it succeeds or the retry dialog is cancelled; refuses self and team members. */
s32 func_L00_007114F0(s32 id)
{
    Session *session = D_002234A4;
    Teams *teams = session->x4C;
    s32 *player = session->x34;
    struct Context *context = mp_menu_manager;
    s32 ok;
    s32 sent;
    PalRequest761C88 request;

    request.word_00 = D_L00_003F41E0[1];
    request.word_04 = 1;
    request.word_08 = id;
    libc_sprintf(request.text_1b, D_L00_00220BF0, D_L00_00220BCC);
    ok = 1;
    if (id == player[0]) {
        ok = 0;
        func_L00_0071D890(context, (s32)func_0045E850(0x33F0), (s32)func_0045E850(0x33F1), 4,
                          func_L00_0071DD50, 0, 0.6f, 0);
    }
    if (ok && func_L00_007114F0_has(teams, id)) {
        ok = 0;
        func_L00_0071D890(context, (s32)func_0045E850(0x33F0), (s32)func_0045E850(0x3631), 4,
                          func_L00_0071DD50, 0, 0.6f, 0);
    }
    if (ok) {
        do {
            sent = func_L00_0070D8B0(&request);
            if (sent == 0 && func_L00_0071D890(context, (s32)func_0045E850(0x2ED6), (s32)func_0045E850(0x33F4),
                                               0x18, func_L00_0071DD50, 0, 0.6f, 0) == 0x10) {
                ok = 0;
                sent = 1;
            }
        } while (sent == 0);
    }
    return ok;
}
