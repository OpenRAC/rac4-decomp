/* cflags: -O2 -G0 -Wuninitialized */
#include "common.h"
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

extern M2C_UNK D_0022CA10;
extern M2C_UNK D_003ACE90;
extern M2C_UNK D_003ACF00;

/* Sets the two pointers at D_0022CA10 and D_0022CA10+8 to two fixed tables. */
void func_L02_004E3CE8(void) {
    M2C_FIELD(&D_0022CA10, M2C_UNK **, 0) = &D_003ACE90;
    M2C_FIELD(&D_0022CA10, M2C_UNK **, 8) = &D_003ACF00;
}
