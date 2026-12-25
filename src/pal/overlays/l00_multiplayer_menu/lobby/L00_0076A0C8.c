#include "common.h"

typedef struct {
    u8 b[11];
} Name_0076A0C8;

typedef struct {
    u8 b[0x90];
} Block_0076A0C8;

typedef struct {
    Name_0076A0C8 a;
    Name_0076A0C8 b;
    u8 pad16[2];
    Block_0076A0C8 c;
} Src_0076A0C8;

typedef struct {
    u8 _p0[0x167C];
    s16 f167C;
    u8 _p167E;
    u8 f167F;
} Profile_1721E0;

extern Src_0076A0C8 D_003DC33C;
extern Name_0076A0C8 D_0017390B[];
extern Block_0076A0C8 D_001737D0;
extern Profile_1721E0 D_001721E0;
extern s32 D_001695DC[];
u8 D_0021E021 = 0;

/* Copies the record at D_003DC33C (two 11-byte arrays and a 0x90-byte block) into the profile
   globals and sets two values from the network state. */
void func_L00_0076A0C8(void) {
    D_0017390B[0] = D_003DC33C.a;
    D_0017390B[-1] = D_003DC33C.b;
    D_001737D0 = D_003DC33C.c;
    D_001695DC[0] = D_001721E0.f167C;
    D_0021E021 = D_001721E0.f167F != 0;
}
