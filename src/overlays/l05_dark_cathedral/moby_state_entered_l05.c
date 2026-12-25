/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/levels.h"
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32; typedef s64 M2C_UNK64;
typedef long long s128; typedef unsigned long long u128;
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))
#define M2C_R5900_PAND(a,b) __builtin_pand((u128)(a),(u128)(b))
#define M2C_R5900_POR(a,b) __builtin_por((u128)(a),(u128)(b))
#define M2C_R5900_PCPYLD(a,b) __builtin_pcpyld((u128)(a),(u128)(b))
#define M2C_R5900_PEXTLW(a,b) __builtin_pextlw((u128)(a),(u128)(b))
#define M2C_R5900_PEXTUW(a,b) __builtin_pextuw((u128)(a),(u128)(b))
#define M2C_R5900_PROT3W(a) __builtin_prot3w((u128)(a))
typedef char m2c_fpr_width[(sizeof(f32)==4)?1:-1];

/* Returns 1 the first time it is called after bit 0 of the moby's byte at +0xBE is cleared, and
   sets the bit; returns 0 afterwards. */
s32 moby_state_entered_l05(void *moby) {
    u8 flags;

    flags = M2C_FIELD(moby, u8 *, 0xBE);
    if (!((flags ^ 1) & 1)) {
        return 0;
    }
    M2C_FIELD(moby, u8 *, 0xBE) = (u8) (flags | 1);
    return 1;
}
