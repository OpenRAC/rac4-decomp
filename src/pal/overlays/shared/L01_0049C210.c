#include "common.h"

typedef struct Line {
    s32 f0[2];
    f32 f8;
    u8 fC;
    u8 fD;
    u8 padE[2];
    s32 f10;
    s32 f14;
    s32 f18;
} Line;

typedef struct Stat {
    u16 f0;
    u8 pad2[2];
    u32 f4;
    u8 pad8[4];
} Stat;

typedef struct Level {
    f32 f0;
    u8 pad4[0x20];
} Level;

typedef struct Moby {
    u8 pad0[0xBC];
    s16 fBC;
} Moby;

typedef struct Vehicle {
    u8 pad0[0x2B0];
    Moby *f2B0;
} Vehicle;

typedef struct Pad {
    u8 pad0[0x1A0];
    union {
        u64 all;
        s32 word[2];
    } f1A0;
} Pad;

typedef struct Player {
    u8 pad0[0x2318];
    s32 f2318;
    u8 pad231C[0x26E4 - 0x231C];
    s32 f26E4;
    u8 pad26E8[0x2E20 - 0x26E8];
    f32 f2E20;
    u8 pad2E24[0x2EF4 - 0x2E24];
    Vehicle *f2EF4;
    u8 pad2EF8[8];
    Pad *f2F00;
    u8 pad2F04[0x20];
    f32 f2F24;
} Player;

typedef struct Squad {
    u8 pad0[0x1D0];
    Moby *f1D0[4];
} Squad;

typedef struct State {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 fF;
    u8 f10;
    u8 f11;
    s16 f12;
    s32 f14;
    f32 f18[2];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
} State;

typedef struct Announcer {
    u8 pad0[0xAC];
    State *fAC;
} Announcer;

extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 func_00453CE8(s32 *);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern f32 *func_00476F70(void *);
extern Squad *func_0047DE20(void);
extern s32 func_0054BD48(s32, s32);
extern s32 func_L01_004802B0(s32);
extern Stat D_001F1480[];
extern u8 D_001F8A55[];
extern u8 D_001F8E7C[];
extern u8 D_001F9484[];
extern u8 D_001F9D90[];
extern u8 D_001FA094[];
extern u32 D_0021DAF0;
extern s32 D_0021DFEC;
extern s32 D_L01_0021EC5C;
extern Player *D_003367B8[];
extern Line D_L01_003AA410[];
extern Level D_L01_003BD58C[];

static __inline__ s32 flag(s32 flags, s32 bit) {
    return (flags >> bit) & 1;
}

/* Collects the comments whose event has happened and that have not been heard lately, plays one of them at random and sets the pauses until the next. */
void func_L01_0049C210__pal(Announcer *self) {
    s32 picks[84];
    State *state = self->fAC;
    s32 n = 0;
    s32 i;

    state->f4 = -1;
    func_00453CE8(&state->f0);
    func_00453CE8(&state->f30);
    for (i = 0; i < 81; i++) {
        u8 ok;
        u8 quiet;
        u8 quiet2;

        if (D_001F1480[D_L01_003AA410[i].f14].f0 != 0 &&
            D_0021DAF0 - D_001F1480[D_L01_003AA410[i].f14].f4 < (s32)((f32)D_L01_003AA410[i].f10 * 50.0f)) {
            continue;
        }
        ok = 0;
        quiet = state->f0 <= 0;
        quiet2 = state->f30 <= 0;
        switch (D_L01_003AA410[i].fD) {
        case 0:
            ok = quiet;
            break;
        case 1:
            ok = state->f8 >= 26 && quiet2;
            break;
        case 2: {
            s32 j;
            Player *player;

            for (j = 0, player = D_003367B8[0]; j < 10; player = D_003367B8[++j]) {
                if (player != NULL &&
                    state->f18[j] - player->f2E20 > player->f2F24 * (D_L01_003BD58C[D_0021DFEC].f0 * 0.1f)) {
                    ok = quiet2;
                }
            }
            break;
        }
        case 3: {
            s32 j;
            Player *player;

            for (j = 0, player = D_003367B8[0]; j < 10; player = D_003367B8[++j]) {
                if (player != NULL && state->f0 <= 0 && player->f2E20 / player->f2F24 < 0.15f && player->f2E20 > 0.0f) {
                    ok = 1;
                }
            }
            if (ok) {
                if (state->fD) {
                    ok = 0;
                } else {
                    state->fD = 1;
                }
            } else if (state->fD) {
                state->fD = 0;
            }
            break;
        }
        case 5: {
            s32 any;
            s32 j;

            ok = 1;
            any = 0;
            for (j = 0; j < 4; j++) {
                Moby *moby = func_0047DE20()->f1D0[j];

                if (moby != NULL) {
                    f32 *health = func_00476F70(moby);

                    any = 1;
                    if (health != NULL && *health > 0.0f) {
                        ok = 0;
                    }
                }
            }
            if (!any) {
                ok = 0;
            }
            if (ok) {
                if (state->fE) {
                    ok = 0;
                } else {
                    state->fE = 1;
                }
            } else if (state->fE) {
                state->fE = 0;
            }
            break;
        }
        case 6:
            ok = D_L01_0021EC5C == 1;
            if (ok) {
                if (state->f11) {
                    ok = 0;
                } else {
                    state->f11 = 1;
                }
            } else if (state->f11) {
                state->f11 = 0;
            }
            break;
        case 7: {
            s32 j;
            Player *player;

            for (j = 0, player = D_003367B8[0]; j < 10; player = D_003367B8[++j]) {
                if (player != NULL && state->f8 >= 26 && func_0054BD48(player->f26E4, player->f2318) == 1) {
                    s32 k;

                    ok = 1;
                    for (k = 0; k < 30; k++) {
                        if (func_L01_004802B0(k)) {
                            ok = 0;
                            break;
                        }
                    }
                }
            }
            break;
        }
        case 8: {
            s32 j;
            Player *player;

            for (j = 0, player = D_003367B8[0]; j < 10; player = D_003367B8[++j]) {
                if (player != NULL && player->f2EF4 != NULL && player->f2EF4->f2B0 != NULL && player->f2EF4->f2B0->fBC == 0x2038) {
                    ok = 1;
                }
            }
            if (state->fF == 0 && ok) {
                state->f24++;
            } else {
                state->f24 = 0;
            }
            if (ok) {
                if (state->fF || state->f24 < 500) {
                    ok = 0;
                } else {
                    state->fF = 1;
                }
            } else if (state->fF) {
                state->fF = 0;
            }
            break;
        }
        case 9: {
            u8 was = state->fF;
            s32 j;
            Player *player;

            for (j = 0, player = D_003367B8[0]; j < 10; player = D_003367B8[++j]) {
                if (player != NULL && player->f2EF4 != NULL && player->f2EF4->f2B0 != NULL && player->f2EF4->f2B0->fBC == 0x2064) {
                    ok = 1;
                }
            }
            if (was == 0 && ok) {
                state->f28++;
            } else {
                state->f28 = 0;
            }
            if (ok) {
                if (state->f10 == 0 && state->f28 >= 500) {
                    state->f10 = 1;
                } else {
                    ok = 0;
                }
            } else if (state->f10) {
                state->f10 = 0;
            }
            break;
        }
        case 10: {
            s32 j;
            Player *player;

            for (j = 0, player = D_003367B8[0]; j < 10; player = D_003367B8[++j]) {
                if (player != NULL) {
                    if ((player->f2F00->f1A0.word[1] & 0x80) && player->f2318 == 1 && quiet) {
                        if (++state->f12 >= 10) {
                            ok = 1;
                        }
                    } else {
                        state->f12--;
                    }
                }
            }
            break;
        }
        case 11: {
            s32 j;
            Player *player;

            for (j = 0, player = D_003367B8[0]; j < 10; player = D_003367B8[++j]) {
                if (player != NULL) {
                    if ((player->f2F00->f1A0.all & 0x2800000000) && player->f2318 == 2 && quiet) {
                        if (++state->f14 >= 200) {
                            ok = 1;
                        }
                    } else {
                        state->f14 = 0;
                    }
                }
            }
            break;
        }
        case 12: {
            s32 j;
            Player *player;

            ok = quiet;
            for (j = 0, player = D_003367B8[0]; j < 10; player = D_003367B8[++j]) {
                if (player != NULL && player->f2EF4 != NULL && player->f2EF4->f2B0 != NULL) {
                    ok = 0;
                }
            }
            break;
        }
        }

        switch (D_L01_003AA410[i].fC) {
        case 1:
            if (D_001F8A55[0]) {
                ok = 0;
            }
            break;
        case 2:
            if (!flag(D_001FA094[0], 2)) {
                ok = 0;
            }
            break;
        case 3:
            ok = (D_L01_003AA410[i].f14 == 0 || D_001F1480[D_L01_003AA410[i].f14].f0 == 0) ? ok : 0;
            break;
        case 4:
            ok = ((D_L01_003AA410[i].f14 == 0 || D_001F1480[D_L01_003AA410[i].f14].f0 == 0) && !flag(D_001F8E7C[0], 3)) ? ok : 0;
            break;
        case 5:
            ok = ((D_L01_003AA410[i].f14 == 0 || D_001F1480[D_L01_003AA410[i].f14].f0 == 0) && flag(D_001F9D90[0], 2)) ? ok : 0;
            break;
        case 6:
            if (D_L01_003AA410[i].f18) {
                ok = 0;
            }
            break;
        case 7:
            ok = ((D_L01_003AA410[i].f14 == 0 || D_001F1480[D_L01_003AA410[i].f14].f0 == 0) && flag(D_001F9484[0], 3)) ? ok : 0;
            break;
        }
        if (ok) {
            picks[n++] = i;
        }
    }

    if (n > 0) {
        f32 roll = func_00472EB8(0.0f, (f32)n);
        s32 k = (s32)roll;
        s32 pick = picks[k];

        if (!(roll - (f32)k > D_L01_003AA410[pick].f8)) {
            s32 event;
            s32 slot;

            state->f4 = pick;
            for (slot = 0; slot < 2; slot++) {
                if (D_L01_003AA410[state->f4].f0[slot] != -1) {
                    func_0045DFC8(D_L01_003AA410[state->f4].f0[slot], slot == 0 ? D_L01_003AA410[state->f4].f14 : -1, 3, 0,
                                  0.0f, 1.0f, 0.0f, 64.0f);
                }
            }
            event = D_L01_003AA410[state->f4].fD;
            if (state->f4 != -1 && (event == 1 || event == 7 || event == 10 || event == 11)) {
                state->f8 = 0;
            }
            if (state->f0 <= 0 && event != 2 && event != 1) {
                state->f0 = (s32)((f32)func_00472E70(110, 170) * 50.0f);
            }
            if (state->f30 <= 0 && (event == 1 || event == 2)) {
                state->f30 = (s32)((f32)func_00472E70(110, 170) * 50.0f);
            }
        }
    }
}
