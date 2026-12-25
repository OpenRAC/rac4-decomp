#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Type3 {
    s32 f0;
    char _p4[0xC];
    s32 f10;
    char _p14[0x60];
    u8 f74;
} Type3;

typedef struct Type1 {
    char _p0[0xAC];
    Type3 *fAC;
} Type1;

typedef struct Type4 {
    char _p0[0x27B];
    u8 f27B;
} Type4;

typedef struct Type2 {
    char _p0[0x2EC];
    Type1 *f2EC;
    char _p2F0[0xE];
    s16 f2FE;
    char _p300[0x25CC - 0x300];
    s32 f25CC;
    char _p25D0[0x266D - 0x25D0];
    u8 f266D;
    char _p266E[0x26E4 - 0x266E];
    s32 f26E4;
    char _p26E8[0x2E20 - 0x26E8];
    f32 f2E20;
    char _p2E24[0x2EFC - 0x2E24];
    Type4 *f2EFC;
    char _p2F00[0x14];
    s32 f2F14;
} Type2;

typedef struct Type5 {
    char _p0[9];
    s8 f9;
    char _pA[0x16];
    u8 f20;
    char _p21[0xE];
    s8 f2F;
} Type5;

extern Type5 *match_rules;

extern s32 func_L41_004475C0(void *);
extern s32 func_0053F550(void *);
extern s32 func_00527668(void *);
extern s32 func_L41_00447520(s32);
extern s32 func_00548DA0(u8 *, s32);
extern s16 weapon_get_ammo(u8 *, s32);
extern s16 weapon_get_max_ammo(s32, s32);
extern s32 func_L41_00446010(void *);
extern s32 func_L41_00445FA8(s32);
extern s32 omega_mod_allows_weapon(s32, s32);
extern s32 message_request_once(s16, s16, s32);

/* Whether b's linked object (+0x2EFC) has its 0x27B flag set while b is in state 0x31. */
static inline long func_L41_00447608_flag(Type2 *b) {
    long r = 0;
    s32 t;
    if (b->f2EFC != 0 && b->f2EFC->f27B != 0) {
        t = b->f25CC == 0x31;
        r = t;
    }
    return r;
}

#define CAN_ACT(b) \
    (!((b)->f2E20 <= 0.0f) && \
     (b)->f25CC != 0x39 && \
     (b)->f25CC != 0x68 && \
     (b)->f25CC != 0x6A && \
     (b)->f25CC != 0x76 && \
     (b)->f25CC != 0x7A && \
     (b)->f25CC != 0x7B && \
     (b)->f25CC != 0x7E && \
     (b)->f25CC != 0x7F && \
     (b)->f25CC != 0x94 && \
     (b)->f25CC != 0x99 && \
     func_0053F550(b) == 0 && \
     !(func_L41_00447608_flag(b) & 0xFF))

/* Returns 1 when the hero standing on the pad can use it, by pad type (ammo only when not full,
   omega mod only when it fits the weapon); for a wrong team it may queue a message. */
s32 func_L41_00447608(Type1 *pad, Type2 *hero) {
    s32 result = 0;
    Type3 *pvars = pad->fAC;
    s32 busy = func_L41_004475C0(hero);
    s32 weapon, weapon_to_mod, mod;

    if (hero != 0 && hero->f2EC == pad && hero->f2FE == 0 && busy == 0 && CAN_ACT(hero) &&
        func_00527668(hero) != 0 &&
        (hero->f2F14 == pvars->f74 || (pvars->f74 == 10 && match_rules->f9 == 0 && match_rules->f2F != 0))) {
        switch (pvars->f0) {
        case 1:
        case 2:
            result = 1;
            break;
        case 3:
        case 4:
            weapon = func_L41_00447520(pvars->f10);
            if (!(u8)func_00548DA0((u8 *)hero->f26E4, weapon) ||
                (match_rules->f20 == 0 && weapon_get_ammo((u8 *)hero->f26E4, weapon) < weapon_get_max_ammo(hero->f26E4, weapon))) {
                result = 1;
            }
            break;
        case 5:
            weapon_to_mod = func_L41_00446010(hero);
            if (weapon_to_mod > 0) {
                mod = func_L41_00445FA8(pvars->f10);
                if (mod > 0) {
                    result = omega_mod_allows_weapon(weapon_to_mod, mod) != 0;
                }
            }
            break;
        }
    } else if (hero != 0 && hero->f266D != 0 && hero->f2EC == pad && hero->f2FE == 0 && CAN_ACT(hero) &&
               hero->f2F14 != pvars->f74 && match_rules->f9 != 0 && match_rules->f2F != 0) {
        message_request_once(0x2F5E, 0x63F, 2);
    }
    return result;
}
