#include "common.h"
#include "names/game.h"

extern void effect_glow_layers_draw(void *);
extern void effect_glow_draw(void *, float);
/* Works out a blend amount that falls from 1 as the word at pvars +0x54 goes from 90 to 100,
   then draws the glow with it. */
void effect_glow_draw_callback(char *moby)
{
    char *vars = *(char **)(moby + 0xAC);
    float strength = 1.0f - (float)(*(int *)(vars + 0x54) - 90) / 10.0f;
    effect_glow_layers_draw(moby);
    effect_glow_draw(moby, strength);
}
