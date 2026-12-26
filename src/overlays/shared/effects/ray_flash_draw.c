#include "common.h"
#include "names/levels.h"

typedef struct Sub {
    char pad0[4];
    s16 ray_frames;
    s16 ring_frames;
} Sub;

typedef struct Type1 {
    char pad0[0xAC];
    Sub *pvars;
} Type1;

extern void ray_flash_draw_rings(Type1 *);
extern void ray_flash_draw_rays(Type1 *);

/* Draws the two parts of a ray flash effect, each while its own frame count is above 0. */
void ray_flash_draw(Type1 *moby) {
    Sub *vars = moby->pvars;

    if (vars->ring_frames > 0) {
        ray_flash_draw_rings(moby);
    }
    if (vars->ray_frames > 0) {
        ray_flash_draw_rays(moby);
    }
}
