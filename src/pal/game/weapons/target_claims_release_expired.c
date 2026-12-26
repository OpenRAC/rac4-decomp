#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Obj {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x13];
    u16 f34;
} Obj;

typedef struct TargetClaim {
    Obj *moby;
    s32 claim_key;
    s32 expire_timer;
    s32 fC;
} TargetClaim;

extern TargetClaim target_claims[];
extern s32 timer_tick_pal(s32 *);

/* Clears the key when the object is NULL or its f20 is 0xFE/0xFD, or when `timer_tick_pal`(&f8) returns nonzero. */
static inline void func_004EB600_check(TargetClaim *p)
{
    Obj *o = p->moby;

    if (o == 0 || o->f20 == 0xFE || o->f20 == 0xFD) {
        p->claim_key = 0;
        return;
    }
    if (timer_tick_pal(&p->expire_timer) != 0) {
        p->claim_key = 0;
    }
}

/* For each of the 32 entries of `target_claims` holding key, clears the key if f34 lacks 0x1000 or the check above says so. */
void target_claims_release_expired(s32 key)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (target_claims[i].claim_key == key) {
            if (!(target_claims[i].moby->f34 & 0x1000)) {
                target_claims[i].claim_key = 0;
            } else {
                func_004EB600_check(&target_claims[i]);
            }
        }
    }
}
