/* cflags: -G16 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 x[10];
    u8 y[10];
    u8 z[10];
    u8 a[10];
    u8 b[10];
    u8 c[10];
    s32 next[2];
    s32 last[2];
    u8 pad54[0x6C - 0x54];
    s32 held[2];
} ControllerVars;
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[3];
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    ControllerVars *vars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;
typedef struct {
    u8 pad0[0xC];
    s32 count;
    u8 pad10[0x68 - 0x10];
    s32 f68;
    u8 pad6C[0x80 - 0x6C];
    s32 team[2];
    u8 pad88[0x580 - 0x88];
    s16 f580[10];
    u8 f594[3][10];
    u8 pad5B2[2];
    f32 time[2];
    u8 pad5BC[0x5F0 - 0x5BC];
    u8 f5F0[10];
} Score;
typedef struct {
    u8 pad0[9];
    s8 f9;
    u8 fA;
    u8 padB[3];
    s8 fE;
    u8 padF[0x23 - 0xF];
    u8 f23;
    u8 pad24[2];
    u8 f26;
    u8 f27;
    s8 f28;
    s8 f29;
    u8 f2A;
} MatchSettings;
typedef struct {
    u8 pad0[0x1A9];
    u8 f1A9;
} Mode;
typedef struct {
    u8 pad0[0x14];
    s32 count;
    u8 pad18[0x218 - 0x18];
    s32 now;
} Game;
typedef struct {
    s32 f0;
    u8 pad4[0x2F10 - 4];
    s32 index;
    s32 team;
    u8 pad2F18[0x2FEA - 0x2F18];
    u8 id;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} Player;
typedef struct {
    s32 f0;
    s32 item;
    u8 pad8[0x10];
} Entry;
typedef struct {
    u8 pad0[0x48B0];
    s32 f48B0;
    u8 pad48B4[0x48C8 - 0x48B4];
    s32 f48C8;
} Save;

extern MatchSettings *match_rules;
extern Mode *match_setup;
extern s32 game_frame_count;
extern s32 current_level;
extern s32 *hero_count_ptr;
typedef struct { s32 f0; u8 f4; u8 f5; u8 f6; u8 pad[0xC4 - 7]; } Options;
extern Options D_00171D38;
extern Score D_L41_0036D600;
extern u8 D_L41_0036DB94[];
extern u8 D_L41_0036DB9E[];
extern s32 D_L41_00381520[];
extern Player D_L41_00347AA0[];
extern char D_L41_00375750[][128];
extern Entry D_L41_00375B50[][4];
extern Save message_records;
extern Game online_session_state;

extern void func_004E1A58(Moby *, s32);
extern s32 gui_context_current(void);
extern void gui_context_select(s32);
extern void moby_delete(Moby *);
extern void func_L41_0040E2C0(s32);
extern void func_L01_006B3D48(Moby *, s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void func_L00_00623208(s32);
extern void func_L00_00622220(s32, s32);
extern void func_L00_006295A0(s32, s32);
extern void func_L00_00654088(s32, f32);
extern f32 func_L41_0040F390(Moby *, s32);
extern s32 func_L41_0040E0E0(u8);
extern void func_00497980(s32);
extern char *text_get(s32);
extern char *libc_strcpy(char *, const char *);
extern void func_0011A5D0(char *, char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_0045D888(s32);
extern void func_L01_0056FC88(s32, s32);
extern s32 func_L00_0061E770(u8);
extern void func_L00_0061E610(u8, char *, s32);
extern s32 func_L41_0040F778(Moby *, s32);
extern s32 func_L41_0040F578(Moby *, s32);
extern s32 func_L41_0040DE98(u8);
extern void func_00496CB0(u8, s32);
extern void func_004A52C0(u8, f32);
extern void func_L41_0040E548(u8);
extern void func_L41_0040E680(u8, s32);
extern void func_L41_0040EA88(u8);
extern void func_L41_0040EB60(u8);
extern void func_L41_0040DF30(u8);
extern void sound_play_moby(s32, s32, Moby *);
extern void message_request_once(s32, s32, s32);
extern s32 func_L41_0040F128(Player *);
extern void func_L41_0040F4E0(Moby *, s32, s32, s32);
extern s32 func_L41_0040ED70(u8);
extern void func_L41_0040E010(u8);
extern void func_L41_0040EDE0(u8);
extern void func_L41_0040EBC8(u8);
extern void func_L41_0040DD68(u8);

static inline s32 first_time(Moby *obj)
{
    s32 v = obj->fBE;

    if ((v ^ 1) & 1) {
        obj->fBE = v | 1;
        return 1;
    }
    return 0;
}

/* Update of a multiplayer match controller moby. State 0 resets the per-player and per-team
   tables; state 1 refreshes the scoreboard and, on a timed schedule, shows each team's countdown
   and opens the four-button command menu for players, handing out the item they pick from it. */
void func_L41_004109B8(Moby *moby)
{
    ControllerVars *vars;
    s32 previous_context;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    moby->f98 = 0;
    moby->f34 = (moby->f34 | 0x41) & 0xEFFF;
    vars = moby->vars;
    func_004E1A58(moby, 1);
    previous_context = gui_context_current();
    gui_context_select(0);

    switch (moby->state) {
    case 0:
        if (match_setup->f1A9) {
            gui_context_select(previous_context);
            moby_delete(moby);
            return;
        }
        if (match_rules->f2A == 1) {
            D_L41_00381520[0] = 0x758D;
        } else {
            D_L41_00381520[0] = 0x758C;
        }
        moby->f30 = 0xFF;
        for (j = 0; j < 10; j++) {
            vars->x[j] = 0;
            vars->y[j] = 0;
            vars->z[j] = 0;
        }
        for (j = 0; j < 2; j++) {
            vars->a[j] = 0;
            vars->b[j] = 0;
            vars->c[j] = 0;
        }
        for (k = 0; k < online_session_state.count; k++) {
            func_L41_0040E2C0(k);
        }
        if (vars->f4 <= 0) {
            vars->f4 = match_rules->f29;
        }
        vars->f4 *= 1000;
        func_L01_006B3D48(moby, -1, 1);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (first_time(moby) && match_rules->f9) {
            func_L00_00623208(D_L41_0036D600.f68);
        }
        if ((game_frame_count & 3) == (((s32)moby >> 8) & 3)) {
            for (n = 0; n < D_L41_0036D600.count; n++) {
                if (match_rules->f23) {
                    func_L00_00622220(n, D_L41_0036D600.f5F0[n]);
                } else {
                    func_L00_00622220(n, D_L41_0036D600.f580[n]);
                }
                if (match_rules->f9) {
                    func_L00_006295A0(n, D_L41_0036D600.f5F0[n]);
                }
            }
        }
        if (match_rules->f9 && match_rules->fE && !match_rules->fA) {
            Player *player;

            for (i = 0; player = &D_L41_00347AA0[i], i < *hero_count_ptr; i++) {
                s32 team = D_L41_0036D600.team[player->team];
                s32 applies = 1;

                if (match_rules->f27 == 1 && player->f0 != team) {
                    applies = 0;
                }
                if (applies) {
                    f32 t = D_L41_0036D600.time[player->team];
                    s32 side = player->team;

                    if (t < 60.0f) {
                        f32 left = 60.0f - t;

                        if (t == 0.0f) left = 0.0f;
                        t = left;
                        func_L00_00654088(side, t);
                    } else {
                        if (match_rules->f28) {
                            if (60.0f <= t && vars->held[player->team] > 0) {
                                s32 elapsed_ms = online_session_state.now - vars->held[player->team];
                                s32 duration_ms = match_rules->f26 * 1000;
                                f32 r;

                                duration_ms = (f32)duration_ms * func_L41_0040F390(moby, player->team);
                                r = (f32)(duration_ms - elapsed_ms) / 1000.0f;
                                r += 1.0f;
                                if (r < 0.0f) r = 0.0f;
                                func_L00_00654088(player->team, r);
                            }
                        }
                        if (match_rules->f27 != 3 && func_L41_0040E0E0(player->id)) {
                            f32 r = (f32)(vars->f4 - (online_session_state.now - vars->next[player->team])) / 1000.0f;
                            s32 page;
                            s32 secs;
                            char buf[0x80];

                            r += 1.0f;
                            if (r < 0.0f) r = 0.0f;
                            if (vars->last[player->team] && online_session_state.now >= vars->last[player->team]) {
                                func_00497980(0x1C);
                                vars->last[player->team] += 1000;
                            }
                            page = 1;
                            if (D_L41_0036DB94[player->team]) page = 2;
                            if (D_L41_0036DB9E[player->team]) page = 3;
                            secs = r;
                            libc_strcpy(buf, text_get(0x25F7));
                            func_0011A5D0(buf, ": %2d");
                            libc_sprintf(D_L41_00375750[player->id], buf, page, secs);
                            if (D_00171D38.f5) {
                                if (func_0045D888(0x2E9D)) {
                                    func_L01_0056FC88(0x2E9D, 1);
                                    message_records.f48B0 |= 1 << ((current_level - 1) % 20);
                                }
                                if (func_0045D888(0x2E9F)) {
                                    func_L01_0056FC88(0x2E9F, 1);
                                    message_records.f48C8 |= 1 << ((current_level - 1) % 20);
                                }
                            }
                            if (!func_L00_0061E770(player->id)) {
                                func_L00_0061E610(player->id, D_L41_00375750[player->id], 2);
                            }
                        }
                    }
                }
                if (match_rules->f27 != 3) {
                    if (60.0f <= D_L41_0036D600.time[player->team] && vars->held[player->team] == 0
                        && !func_L41_0040F778(moby, player->team) && !func_L41_0040F578(moby, player->team)
                        && !func_L41_0040DE98(player->id)) {
                        s32 page = 1;
                        s32 has_item;

                        if (D_L41_0036DB94[player->team]) page = 2;
                        if (D_L41_0036DB9E[player->team]) page = 3;
                        has_item = 0;
                        switch (page) {
                        case 1:
                            if (vars->x[player->index]) {
                                has_item = 1;
                            } else {
                                has_item = 0;
                            }
                            break;
                        case 2:
                            if (vars->y[player->index]) {
                                has_item = 1;
                            } else {
                                has_item = 0;
                            }
                            break;
                        case 3:
                            if (vars->z[player->index]) {
                                has_item = 1;
                            } else {
                                has_item = 0;
                            }
                            break;
                        }
                        if (!func_L41_0040E0E0(player->id) && !has_item) {
                            u8 id;

                            func_00496CB0(player->id, 0x2320);
                            func_004A52C0(player->id, 2.0f);
                            id = player->id;
                            func_L41_0040E548(id);
                            func_L41_0040E680(id, page);
                            func_L41_0040EA88(id);
                            func_L41_0040EB60(id);
                            func_L41_0040DF30(id);
                            sound_play_moby(0, 0x10, moby);
                            message_request_once(0x2F5B, 0x63C, 2);
                        } else if (func_L41_0040E0E0(player->id) && !has_item) {
                            s32 choice;

                            func_00496CB0(player->id, 0x2320);
                            func_004A52C0(player->id, 2.0f);
                            message_request_once(0x2F5B, 0x63C, 2);
                            choice = func_L41_0040F128(player);
                            if (choice >= 0) {
                                sound_play_moby(1, 0x10, moby);
                                func_L41_0040F4E0(moby, player->index, page, D_L41_00375B50[player->id][choice].item);
                                switch (page) {
                                case 1:
                                    vars->x[player->index] = D_L41_00375B50[player->id][choice].item;
                                    break;
                                case 2:
                                    vars->y[player->index] = D_L41_00375B50[player->id][choice].item;
                                    break;
                                case 3:
                                    vars->z[player->index] = D_L41_00375B50[player->id][choice].item;
                                    break;
                                }
                            }
                        } else if (func_L41_0040E0E0(player->id) && has_item) {
                            u8 id = player->id;

                            if (func_L41_0040ED70(id)) {
                                func_L41_0040E548(id);
                                func_L41_0040E010(id);
                            }
                        }
                        func_L41_0040EDE0(player->id);
                        func_L41_0040EBC8(player->id);
                        func_L41_0040DD68(player->id);
                    } else if (func_L41_0040E0E0(player->id)) {
                        if (func_L41_0040ED70(player->id)) {
                            u8 id = player->id;

                            func_L41_0040E548(id);
                            func_L41_0040E010(id);
                        }
                        func_L41_0040EDE0(player->id);
                        func_L41_0040EBC8(player->id);
                        func_L41_0040DD68(player->id);
                    }
                }
            }
        }
        break;
    }
    gui_context_select(previous_context);
}
