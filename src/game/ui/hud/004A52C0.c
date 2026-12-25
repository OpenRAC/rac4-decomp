#include "common.h"
#include "names/game_data.h"
typedef struct {
    char p0[0xD0];
    f32 fD0;
    char pD4[24];
} Type1;
extern Type1 hud_popups[];
/* Stores the float in the selected record. */
void func_004A52C0(s32 index, f32 value)
{
    hud_popups[index].fD0 = value;
}
