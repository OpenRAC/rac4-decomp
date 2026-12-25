#include "common.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/resident_data.h"

typedef struct Vars {
    u8 pad0[0x1A8];
    u8 f1A8[0x50];
    u8 f1F8[1];
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0x64 - 0x31];
    u8 f64;
    u8 f65;
    u8 pad66[0xAC - 0x66];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
    u8 padBE[0x100 - 0xBE];
} Moby;

typedef struct Game {
    u8 pad0[0x250];
    u8 f250;
    u8 pad251[0x258 - 0x251];
    s32 f258;
    u8 pad25C[0x63C - 0x25C];
    s16 f63C;
} Game;

typedef struct Rules {
    u8 pad0[0x18];
    s8 f18;
    u8 pad19[0x23 - 0x19];
    s8 f23;
    u8 pad24[0x28 - 0x24];
    u8 f28;
} Rules;

typedef struct Score {
    s32 f0;
    u8 pad4[0xC - 4];
    s32 fC;
    u8 pad10[0x64 - 0x10];
    s32 f64;
    u8 pad68[0x594 - 0x68];
    u8 f594[10];
    u8 f59E[10];
    u8 f5A8[10];
    u8 pad5B2[2];
    f32 f5B4[10];
    s16 f5DC[10];
    u8 f5F0[10];
} Score;

typedef struct Handler {
    u8 pad0[0xC];
    s32 (*fC)(void);
    void (*f10)(void);
} Handler;

extern Game online_session_state;
extern Rules *match_rules;
extern Moby *moby_array_start;
extern Moby *D_002227AC;
extern Score D_0036D600;
extern Handler *class_vtable_get(s32, s32, s32);
extern void func_L41_005CE1D8(void);
extern void func_L41_0061E808(s32, Vars *, u8 *, u8 *);

/* Starts the round's clock with the length from the rules, in minutes of the given length; -1 stands for no limit. */
static __inline__ void start_clock(Moby *moby, s32 minute) {
    s32 length = match_rules->f18 * minute;

    if (length <= 0) {
        length = -1;
    }
    func_L41_0061E808(length, moby->fAC, moby->fAC->f1A8, moby->fAC->f1F8);
}

/* Sets the round up once: hides the objects of class 0x2566 and starts the clock with the length from the rules; after that
 * keeps each side's seconds of holding between 0 and 60 and asks the end-of-round handler. */
void func_L41_003BD5A8(Moby *moby) {
    if (online_session_state.f63C != 0) {
        D_0036D600.f0 = -1;
    }
    if (moby->f20 == 0) {
        Moby *other;

        for (other = moby_array_start; other < D_002227AC; other++) {
            if (other->fBC == 0x2566) {
                other->f64 = 0;
                other->f65 = 0;
            }
        }
        /* FAKEMATCH: both ways do the same. The disc loads f258 (lw v1, 0x258(v0) at 0x3BD634) and never uses it: jump2 merges two
         * equal tails and drops the branch, and no pass behind it drops the load. */
        if (online_session_state.f258 > 0) {
            start_clock(moby, 60000);
            moby->f20 = 1;
            moby->f30 = 0xFF;
            return;
        }
        start_clock(moby, 60000);
        moby->f20 = 1;
        moby->f30 = 0xFF;
        return;
    }
    if (D_0036D600.f64 == 0) {
        s32 i;

        for (i = 0; i < D_0036D600.fC; i++) {
            if ((D_0036D600.f5B4[i] < 60.0f || (s8)match_rules->f28 != 0) && D_0036D600.f5A8[i] == 0) {
                if (D_0036D600.f594[i] == 0) {
                    if (match_rules->f28 == 0) {
                        if (D_0036D600.f5F0[i] != 0) {
                            D_0036D600.f5B4[i] += D_0036D600.f5DC[i] * 0.016666668f;
                        } else {
                            D_0036D600.f5B4[i] = 0.0f;
                        }
                    } else {
                        if (D_0036D600.f5F0[i] != 0) {
                            D_0036D600.f5B4[i] = 60.0f;
                        } else {
                            D_0036D600.f5B4[i] = 0.0f;
                        }
                    }
                } else if (D_0036D600.f59E[i] == 0) {
                    if (match_rules->f28 == 0) {
                        if (D_0036D600.f5F0[i] >= 2) {
                            D_0036D600.f5B4[i] += D_0036D600.f5DC[i] * 0.016666668f;
                        } else {
                            D_0036D600.f5B4[i] = 0.0f;
                        }
                    } else {
                        if (D_0036D600.f5F0[i] >= 2) {
                            D_0036D600.f5B4[i] = 60.0f;
                        } else {
                            D_0036D600.f5B4[i] = 0.0f;
                        }
                    }
                } else {
                    if (match_rules->f28 == 0) {
                        if (D_0036D600.f5F0[i] < 5) {
                            D_0036D600.f5B4[i] = 0.0f;
                        } else {
                            D_0036D600.f5B4[i] += D_0036D600.f5DC[i] * 0.016666668f;
                        }
                    } else {
                        if (D_0036D600.f5F0[i] >= 5) {
                            D_0036D600.f5B4[i] = 60.0f;
                        } else {
                            D_0036D600.f5B4[i] = 0.0f;
                        }
                    }
                }
            }
            if (D_0036D600.f5B4[i] >= 60.0f) {
                D_0036D600.f5B4[i] = 60.0f;
            }
        }
        if (online_session_state.f250 != 0 && match_rules->f23 != 0) {
            Handler *handler = class_vtable_get(0x2075, 0, 0x24);

            if (handler != 0 && handler->fC != 0 && handler->f10 != 0 && handler->fC() <= 0) {
                handler->f10();
            }
        }
    }
    func_L41_005CE1D8();
}
