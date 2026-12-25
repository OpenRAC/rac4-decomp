/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    s32 f10;
} Class;

/* What the mission keeps: numbers of the objects that take part, and its timers. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    f32 f28;
    union {
        s16 f2C[10];
        struct {
            s32 pad;
            s32 f30;
        } s;
    } f2C;
} Vars;

typedef struct Moby {
    vu0_q f0;
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x69 - 0x36];
    u8 f69;
    u8 pad6A[0x98 - 0x6A];
    s32 f98;
    u8 pad9C[0xAC - 0x9C];
    Vars *fAC;
    u8 padB0[0xE];
    u8 fBE;
    u8 padBF[0x100 - 0xBF];
} Moby;

typedef struct {
    u8 pad00[0xA0];
    vu0_q fA0;
    u8 padB0[0x2318 - 0xB0];
    s32 f2318;
    u8 pad231C[0x2E24 - 0x231C];
    f32 f2E24;
    f32 f2E28;
} Player;

/* Handlers registered for a class of object. */
typedef struct {
    s32 (*f0)(Moby *);
    s32 (*f4)(Moby *);
    s32 (*f8)(Moby *);
} Handler;

typedef struct {
    u16 count;
    u16 pad2;
    u32 f4;
    u32 f8;
} Stat;

extern u8 D_00171E60[];
extern Stat message_records[];
extern u32 D_0021DAF0;
extern s32 current_level;
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
extern s32 D_0021E97C;
extern s32 current_mission;
extern Moby *moby_array;
extern s32 D_00222E60;
extern u16 *moby_group_lists[];
extern Player *hero_pointers[];

extern s32 func_00453CE8(s32 *);
extern s32 func_0045E168(s16, s16, s32);
extern s32 func_0045E1E0__pal(s16, s16, s32);
extern s32 message_request_once_after_delay(s16, s16, u32, s32);
extern void func_0045E6A0(void);
extern Handler *func_0046DD08(s32, s32, s32);
extern s32 func_00472DF8(void *, s32, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 math_lerp_cosine(f32, f32, f32);
extern Player *func_00511CC0(s32);
extern s32 func_005167E8(Player *);
extern s32 func_00523A60(Player *, s32);
extern void func_L00_005CABB0(s32, s32, s32, s32);
extern void func_L00_00621708(void *, s32, s32);
extern s32 func_L01_00460AC8(Moby *);
extern s32 func_L01_0056E170(void *);
extern s32 func_L01_0056E308(void *);
extern void func_L01_00572880(s16, s32);

/* Sets a flag; says whether it was clear before. */
static __inline__ s32 claim(u8 *flags, s32 mask) {
    if (!(*flags & mask)) {
        *flags |= mask;
        return 1;
    }
    return 0;
}

/* Sets the first flag; says whether it was clear before. */
static __inline__ s32 claim_first(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

/* Changes the height of a place. */
static __inline__ void set_height(vu0_q *place, f32 z) {
    *place = vu0_set_z(*place, vu0_float_x(z));
}

/* Starts a timer of n frames and sets the part of a second that a frame takes. */
static __inline__ void start(s32 *time, f32 *step, s32 n) {
    *time = n;
    *step = 1.0f / 50.0f;
}

/* Counts an event and notes its time. */
static __inline__ void record(s32 idx) {
    Stat *stat = &message_records[idx];
    u32 now;

    if (stat->count <= 0xFFFE) {
        stat->count++;
    }
    now = D_0021DAF0;
    if (stat->f4 < now) {
        stat->f4 = now;
    }
    stat->f8 = stat->f8 | (1 << ((current_level - 1) % 20)) | 0x80000000;
}

/* Moves the objects of a list to the height of the moment between two heights. */
static __inline__ void move_group(Vars *vars, f32 from, f32 to) {
    u16 *member = moby_group_lists[vars->f1C];

    while ((vars->f1C & 0xFF) != 0xFF && vars->f1C <= D_00222E60 && member != NULL
           && ((s16)member[-1] >= 0 || member == moby_group_lists[vars->f1C])) {
        Moby *rider = moby_array + (*member & 0x7FFF);

        member++;
        if (rider == NULL) {
            break;
        }
        set_height(&rider->f10, math_lerp_cosine(from, to, vars->f24 * vars->f28));
    }
}

/* Runs the script of a mission step by step: messages, waits for objects and players, and a platform that rises and sinks. */
void func_L01_00460070(Moby *moby) {
    Vars *vars = moby->fAC;

    if (func_L01_00460AC8(moby)) {
        return;
    }
    if (current_mission == 8) {
        func_00511CC0(0)->f2E24 *= 10.0f;
        func_00511CC0(0)->f2E28 *= 10.0f;
    }
    switch (moby->f69) {
    case 0:
        if (!claim(&moby->fBE, 2)) {
            s32 all;

            if (vars->f0 != -1) {
                Handler *handler = func_0046DD08(0xF6E, 0x14, 8);
                if (handler != NULL && handler->f4 != NULL && !handler->f4(moby_array + vars->f0)) {
                    break;
                }
            }
            record(0x668);
            func_L01_00572880(0x2F92, 1);
            message_request_once_after_delay(0x2F46, 0x628, 0x4B, 2);
            all = 1;
            {
                Player *player;
                s32 i;

                for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                    if (player != NULL && !func_00472DF8(&player->fA0, vars->f4, 0)) {
                        all = 0;
                    }
                }
            }
            if (all) {
                func_00474368(moby, 2, 1);
            }
        }
        break;
    case 1:
    case 2:
        message_request_once_after_delay(0x2F46, 0x628, 0x4B, 2);
        if (claim(&moby->fBE, 2)) {
            {
                Player *player;
                s32 i;

                for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                    if (player != NULL) {
                        vars->f2C.f2C[i] = player->f2318;
                    }
                }
            }
        }
        vars->f24++;
        {
            Player *player;
            s32 i;

            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL) {
                    if (vars->f2C.f2C[i] != player->f2318) {
                        vars->f24 = 0;
                        vars->f2C.f2C[i] = player->f2318;
                    }
                    if (vars->f24 > 0x4E2) {
                        func_0045E168(0x3337, 0x782, 2);
                    }
                }
            }
        }
        break;
    }
    switch (moby->f20) {
    case 2: {
        Handler *handler;

        if (claim_first(&moby->fBE)) {
            {
                Player *player;
                s32 i;

                for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                    if (player != NULL) {
                        func_00523A60(player, 1);
                    }
                }
            }
        }
        handler = func_0046DD08(0x20DC, 0x13, 0xC);
        if (handler != NULL && handler->f8 != NULL && !handler->f8(moby_array + vars->f8)) {
            func_00474368(moby, 3, 2);
        }
        break;
    }
    case 3:
        if (func_L01_0056E308(moby_array[vars->fC].fAC)) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        func_0045E168(0x30A7, 0x6E1, 2);
        if (D_0021E8A4 != 0 || D_0021E8A8 != 1) {
            func_0045E168(0x331E, 0x769, 2);
        }
        if (func_L01_0056E308(moby_array[vars->f10].fAC)) {
            func_00474368(moby, 5, -1);
        }
        break;
    case 5: {
        s32 found;

        if (D_00171E60[0] == 0) {
            func_0045E1E0__pal(0x345B, 0x7EC, 2);
        } else {
            func_0045E1E0__pal(0x3330, 0x77B, 2);
        }
        found = 0;
        {
            Player *player;
            s32 i;

            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != NULL && player->f2318 == 2) {
                    found = 1;
                }
            }
        }
        if ((D_0021E8A4 != 0 || D_0021E8A8 != 1) && !found) {
            func_L00_005CABB0(0x309C, 0x6D6, 0x5DC, 2);
        }
        if (func_L01_0056E308(moby_array[vars->f14].fAC)) {
            func_00474368(moby, 6, -1);
        }
        break;
    }
    case 6:
        if (claim_first(&moby->fBE)) {
            func_0045E6A0();
        }
        if ((D_0021E8A4 != 0 || D_0021E8A8 != 1) && func_005167E8(hero_pointers[0]) != 3) {
            func_0045E168(0x309E, 0x6D8, 2);
        }
        if (func_L01_0056E170(moby_array[vars->f18].fAC)) {
            func_00474368(moby, 7, -1);
        }
        break;
    case 7: {
        Handler *handler;

        if (claim_first(&moby->fBE)) {
            func_0045E6A0();
            if (vars->f2C.s.f30 != -1) {
                Handler *handler = func_0046DD08(0xF6E, 0x13, 0xC);
                if (handler != NULL && handler->f4 != NULL) {
                    handler->f4(moby_array + vars->f2C.s.f30);
                }
            }
        }
        handler = func_0046DD08(0xF6E, 0x14, 8);
        if (vars->f2C.s.f30 != -1 && handler != NULL && handler->f4 != NULL
            && !handler->f4(moby_array + vars->f2C.s.f30)) {
            break;
        }
        func_00511CC0(0)->f2E24 *= 10.0f;
        func_00511CC0(0)->f2E28 *= 10.0f;
        D_0021E97C = 10;
        if (func_0045E168(0x2F9E, 0x673, 2)) {
            func_00474368(moby, 8, 3);
        }
        break;
    }
    case 8:
        if (claim_first(&moby->fBE)) {
            vars->f24 = 50;
            vars->f28 = 1.0f / 50.0f;
        }
        move_group(vars, 198.5f, 200.5f);
        if (func_00453CE8(&vars->f24)) {
            func_00474368(moby, 9, -1);
        }
        break;
    case 9:
        if (claim_first(&moby->fBE)) {
            Moby *lead;

            start(&vars->f24, &vars->f28, 50);
            lead = moby_array + vars->f20;
            lead->f10 = vu0_set_z(lead->f10, vu0_const_x(0x4346B9DB));
            lead->f98 = lead->f24->f10;
            lead->f31 = 1;
            lead->f34 &= 0xFFFC;
        }
        move_group(vars, 200.5f, 198.5f);
        set_height(&moby_array[vars->f20].f10, math_lerp_cosine(200.72600f, 198.72600f, vars->f24 * vars->f28));
        func_L00_00621708(moby_array + vars->f20, 0x11, -1);
        if (func_00453CE8(&vars->f24)) {
            func_00474368(moby, 10, 4);
        }
        break;
    case 10:
        func_L00_00621708(moby_array + vars->f20, 0x11, -1);
        break;
    }
}
