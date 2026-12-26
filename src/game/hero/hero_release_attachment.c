#include "common.h"
#include "names/game.h"

extern void moby_delete(void *);

/* Release the attached object and restore the default motion factors. */
void hero_release_attachment(char *hero)
{
    f32 a, b, c, d;
    if (*(void **)(hero + 0x1C54)) {
        moby_delete(*(void **)(hero + 0x1C54));
        *(void **)(hero + 0x1C54) = 0;
    }
    if (*(s16 *)(hero + 0x3A0))
        *(s16 *)(hero + 0x3A0) = 0;
    a = 1.05f;
    b = 0.7f;
    c = 0.45f;
    d = 0.2025f;
    *(f32 *)(hero + 0x1F0) = a;
    *(f32 *)(hero + 0x1F4) = b;
    *(f32 *)(hero + 0x204) = c;
    *(f32 *)(hero + 0x240) = d;
    *(f32 *)(hero + 0x1F8) = a;
    *(f32 *)(hero + 0x1FC) = b;
}
