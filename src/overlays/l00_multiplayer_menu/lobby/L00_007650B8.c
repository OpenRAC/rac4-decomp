#include "common.h"

typedef struct {
    u8 b[11];
} Name_007650B8;

typedef struct {
    u8 b[0x90];
} Block_007650B8;

typedef struct {
    Name_007650B8 a;
    Name_007650B8 b;
    u8 pad16[2];
    Block_007650B8 c;
} Src_0076A0C8;

typedef struct {
    u8 _p0[0x167C];
    s16 f167C;
    u8 _p167E;
    u8 f167F;
} Profile_172160;

extern Src_0076A0C8 D_003DC33C;
extern Name_007650B8 D_17388B[];
extern Block_007650B8 D_173750;
extern Profile_172160 D_172160;
extern s32 D_16955C[];
extern u8 D_0021DF99;

/* Copies the record at D_003DC33C (two 11-byte arrays and a 0x90-byte block) into the profile
   globals and sets two values from the network state. */
void func_L00_007650B8(void) {
    D_17388B[0] = D_003DC33C.a;
    D_17388B[-1] = D_003DC33C.b;
    D_173750 = D_003DC33C.c;
    D_16955C[0] = D_172160.f167C;
    D_0021DF99 = D_172160.f167F != 0;
}
