#include "common.h"
#include "names/levels.h"

typedef struct EncounterMoby {
    char pad0[0x30];
    u8 f30;
    char pad34[0x78];
    s32 vars;
} EncounterMoby;

extern void func_L00_005DD4A0(EncounterMoby *o);
extern s32 encounter_update(s32 a);

/* Keeps the moby's byte at +0x30 at 0xFF and removes the moby once the check on its variable
   word returns zero. */
void encounter_moby_update(EncounterMoby *moby) {
    moby->f30 = 0xFF;
    if (encounter_update(moby->vars) == 0) {
        func_L00_005DD4A0(moby);
    }
}
