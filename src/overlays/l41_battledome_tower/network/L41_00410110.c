/* cflags: -G16 -fno-expensive-optimizations -Wa,-mips4 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[8];
    u8 x[10];
    u8 y[10];
    u8 z[10];
    u8 a[10];
    u8 b[10];
    u8 c[10];
    s32 vote_start[2];
    s32 last[2];
    u8 pad54[0x6C - 0x54];
    s32 active_since[2];
} Data;
typedef struct {
    u8 pad0[0xAC];
    Data *data;
} Object;
typedef struct {
    u8 pad0[0x594];
    u8 f594[3][10];
    u8 pad5B2[2];
    f32 time[2];
} Board;
typedef struct {
    u8 pad0[0x26];
    u8 f26;
    u8 pad27[3];
    u8 f2A;
} Sys;
typedef struct {
    u8 pad0[0x218];
    s32 time;
} Game;
typedef struct {
    u8 pad0[0x2F10];
    s32 slot;
    s32 side;
    u8 pad2F18[0x2FEA - 0x2F18];
    u8 id;
    u8 pad2FEB[0x31F0 - 0x2FEB];
} Player;

extern Sys *match_rules;
extern s32 *hero_count_ptr;
extern Board D_L41_0036D600;
extern s32 D_L41_00381510[];
extern s32 D_L41_003814C0[];
extern s32 D_L41_003814E8[];
extern Player D_L41_00347AA0[];
extern char D_L41_00375950[][128];
extern Game online_session_state;
s32 D_L41_002212E8[4] = {0};
s32 D_L41_002212F8[2] = {0};

extern void func_0053CB20(u32 *, void *, s32);
extern void func_L41_0040F438(Object *, s32, s32);
extern void func_L00_00652E40(s32);
extern void func_L00_00629EA0(s32, s32, s32);
extern void func_L00_00637818(s32, s32);
extern void func_00496CB0(u8, s32);
extern void func_L01_004C6030(u8, char *);
extern f32 func_L41_0040F390(Object *, s32);
extern char *text_get(s32);
extern s32 func_0011A700(char *, s32);
extern void libc_sprintf(char *, const char *, ...);
extern void func_0011A5D0(char *, char *);
extern char *libc_strstr(char *, const char *);
extern void message_request_once(s32, s32, s32);
extern Player *local_hero_get(s32);
extern void sound_play_moby(s32, s32, Object *);
extern void moby_set_state(Object *, s32, s32);

/* Handles the upgrade events: type 0 sets a team's vote start time, 1 records a player's vote, 2
   makes an item active and announces it to the team, and 3 gives a team an item, resets its
   meter and plays the matching messages. */
void func_L41_00410110(Object *moby, u32 *event)
{
    Data *vars = moby->data;
    s32 snd;

    switch (*event & 0xF) {
    case 0: {
        s32 slot;
        s32 val;

        func_0053CB20(event, &slot, 4);
        func_0053CB20(event, &val, 4);
        vars->vote_start[slot] = val;
        vars->last[slot] = val;
        if (val == 0) {
            u8 u = D_L41_0036D600.f594[0][slot];
            u8 w = D_L41_0036D600.f594[1][slot];
            s32 kind = 1;

            if (u) kind = 2;
            if (w) kind = 3;
            func_L41_0040F438(moby, slot, kind);
        }
        break;
    }
    case 1: {
        s32 slot;
        u8 kind;
        u8 val;

        func_0053CB20(event, &slot, 4);
        func_0053CB20(event, &kind, 1);
        func_0053CB20(event, &val, 1);
        switch (kind) {
        case 1:
            vars->x[slot] = val;
            break;
        case 2:
            vars->y[slot] = val;
            break;
        case 3:
            vars->z[slot] = val;
            break;
        }
        break;
    }
    case 2: {
        s32 slot;
        u8 kind;
        u8 item;
        s32 v;
        s32 name;
        s32 i;

        func_0053CB20(event, &slot, 4);
        name = -1;
        snd = -1;
        func_0053CB20(event, &kind, 1);
        func_0053CB20(event, &item, 1);
        func_0053CB20(event, &v, 4);
        switch (kind) {
        case 1:
            if (item) {
                vars->a[slot] = item;
                name = D_L41_003814C0[item - 1];
                snd = D_L41_00381510[item - 1];
            }
            break;
        case 2:
            if (item) {
                vars->b[slot] = item;
                name = D_L41_003814C0[item + 1];
                snd = D_L41_00381510[item + 1];
            }
            break;
        case 3:
            if (item) {
                vars->c[slot] = item;
                name = D_L41_003814C0[item + 5];
                snd = D_L41_00381510[item + 5];
            }
            break;
        }
        vars->active_since[slot] = v;
        if (kind == 0 && v == 0) {
            kind = 1;
            if (D_L41_0036D600.f594[0][slot]) kind = 2;
            if (D_L41_0036D600.f594[1][slot]) kind = 3;
            func_L41_0040F438(moby, slot, kind);
            func_L00_00652E40(slot);
        }
        if (snd != -1) {
            func_L00_00629EA0(slot, kind - 1, snd);
        }
        {
        Player *p;

        for (i = 0; p = &D_L41_00347AA0[i], i < *hero_count_ptr; i++) {
            if (p->side == slot && name != -1 && v > 0) {
                s32 seconds = match_rules->f26;

                seconds = (f32)seconds * func_L41_0040F390(moby, p->side) + 0.5f;

                if (seconds > 0) {
                    if (func_0011A700(text_get(0x3267), 0x25)) {
                        char buf[0x80];
                        char *q;

                        libc_sprintf(buf, "%s ", text_get(name));
                        func_0011A5D0(buf, text_get(0x3267));
                        q = libc_strstr(buf, "%s");
                        if (q) q[1] = 'd';
                        libc_sprintf(D_L41_00375950[p->id], buf, seconds);
                        func_L01_004C6030(p->id, D_L41_00375950[p->id]);
                    } else {
                        func_L01_004C6030(p->id, text_get(name));
                    }
                    message_request_once(0x2F5D, 0x63E, 2);
                }
            }
        }
        }
        break;
    }
    case 3: {
        s32 slot;
        u8 kind;
        u8 item;
        s32 i;
        s32 enable;

        func_0053CB20(event, &slot, 4);
        func_0053CB20(event, &kind, 1);
        func_0053CB20(event, &item, 1);
        if (slot != 10 && item != 0) {
            s32 other;

            snd = -1;
            enable = 1;
            other = -1;

            switch (kind) {
            case 1:
                D_L41_0036D600.f594[0][slot] = item;
                D_L41_0036D600.time[slot] = 0;
                vars->active_since[slot] = 0;
                snd = D_L41_003814E8[item - 1];
                other = D_L41_00381510[item - 1];
                break;
            case 2:
                D_L41_0036D600.f594[1][slot] = item;
                D_L41_0036D600.time[slot] = 0;
                vars->active_since[slot] = 0;
                snd = D_L41_003814E8[item + 1];
                other = D_L41_00381510[item + 1];
                break;
            case 3:
                D_L41_0036D600.f594[2][slot] = item;
                D_L41_0036D600.time[slot] = 0;
                vars->active_since[slot] = 0;
                snd = D_L41_003814E8[item + 5];
                other = D_L41_00381510[item + 5];
                break;
            }
            if (other != -1) {
                func_L00_00629EA0(slot, kind - 1, other);
            }
            func_L00_00637818(slot, kind - 1);
            if (snd == -1) {
                enable = 0;
                goto done;
            }
                for (i = 0; i < *hero_count_ptr; i++) {
                    Player *p = local_hero_get(i);

                    if (p && p->side == slot) {
                        if (snd != -1) {
                            func_00496CB0(p->id, snd);
                        }
                        switch (kind) {
                        case 1:
                            switch (item) {
                            case 1: message_request_once(0x2F62, 0x643, 2); break;
                            case 2: message_request_once(0x2F63, 0x644, 2); break;
                            }
                            break;
                        case 2:
                            switch (item) {
                            case 1: message_request_once(0x2F64, 0x645, 2); break;
                            case 2: message_request_once(0x2F66, 0x647, 2); break;
                            case 3:
                                if (match_rules->f2A == 1) {
                                    message_request_once(0x3351, 0x79C, 2);
                                } else {
                                    message_request_once(0x3352, 0x79D, 2);
                                }
                                break;
                            case 4: message_request_once(0x2F65, 0x646, 2); break;
                            }
                            break;
                        case 3:
                            switch (item) {
                            case 1: message_request_once(0x2F6A, 0x64B, 2); break;
                            case 2: message_request_once(0x2F68, 0x649, 2); break;
                            case 3: message_request_once(0x2F69, 0x64A, 2); break;
                            case 4: message_request_once(0x2F67, 0x648, 2); break;
                            }
                            break;
                        }
                        D_L41_002212E8[p->id] = online_session_state.time;
                        message_request_once(0x2F5C, 0x63D, 2);
                    }
                }
                sound_play_moby(2, 0x10, moby);
        done:
            D_L41_002212F8[slot] = online_session_state.time;
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    }
}
