#include "common.h"
#include "names/game.h"
/* Sets the factor at 0x1AFC from the hero's state: 2.0, 0.6 or 1.15, raised to 1.75 when the
   value at 0x25D4 is 3. */
void hero_update_look_height(char *hero)
{
    float factor;
    if (*(int *)(hero + 0x1AE0) == 1) {
        *(float *)(hero + 0x1AFC) = 2.0f;
        return;
    }
    if (((*(int *)(hero + 0x25CC) == 4 || *(int *)(hero + 0x25CC) == 21) && *(int *)(hero + 0x1AE0) == 2) || *(unsigned char *)(hero + 0x2ECD))
        factor = 0.6f;
    else
        factor = 1.15f;
    *(float *)(hero + 0x1AFC) = factor;
    if (*(int *)(hero + 0x25D4) == 3)
        *(float *)(hero + 0x1AFC) = 1.75f;
}
