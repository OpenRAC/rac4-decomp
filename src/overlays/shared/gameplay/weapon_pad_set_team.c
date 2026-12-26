#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct WeaponPadPvars {
    char _p0[0x8];
    s32 team_color_a;
    s32 team_color_b;
    char _p1[0x74 - 0x10];
    u8 team;
    char _p2[0x7C - 0x75];
    s32 f7C;
} WeaponPadPvars;

typedef struct Moby {
    char _p0[0x36];
    u16 f36;
    char _p1[0xAC - 0x38];
    WeaponPadPvars *pvars;
} Moby;

typedef struct {
    s32 a;
    s32 b;
} Pair;

extern Pair team_colors[];

/* Sets the pad's team: loads that team's two colors, clears the value at +0x7C and writes the
   team into bits 11-14 of the moby's +0x36. */
void weapon_pad_set_team(Moby *pad, s32 team)
{
  WeaponPadPvars *pvars = pad->pvars;
  int team_shift;
  team_shift = 11;
  if (pvars->team != team)
  {
    pvars->team = team;
    pvars->f7C = 0;
    pvars->team_color_a = team_colors[pvars->team].a;
    pvars->team_color_b = team_colors[pvars->team].b;
    pad->f36 = (pad->f36 & 0x87FF) | (pvars->team << team_shift);
  }
}
