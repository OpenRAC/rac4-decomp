#include "common.h"
#include "names/level_41.h"

typedef struct Type2 {
    char _p0[0x8];
    s32 f8;
    s32 fC;
    char _p1[0x74 - 0x10];
    u8 f74;
    char _p2[0x7C - 0x75];
    s32 f7C;
} Type2;

typedef struct Type1 {
    char _p0[0x36];
    u16 f36;
    char _p1[0xAC - 0x38];
    Type2 *fAC;
} Type1;

typedef struct {
    s32 a;
    s32 b;
} Pair;

extern Pair team_colors[];

/* Sets the pad's team: loads that team's two colors, clears the value at +0x7C and writes the
   team into bits 11-14 of the moby's +0x36. */
void func_L41_004461A0(Type1 *pad, s32 team)
{
  Type2 *pvars = pad->fAC;
  int team_shift;
  team_shift = 11;
  if (pvars->f74 != team)
  {
    pvars->f74 = team;
    pvars->f7C = 0;
    pvars->f8 = team_colors[pvars->f74].a;
    pvars->fC = team_colors[pvars->f74].b;
    pad->f36 = (pad->f36 & 0x87FF) | (pvars->f74 << team_shift);
  }
}
