#include "common.h"
#include "names/levels.h"

typedef struct Type2 {
    char _p0[0x1E0];
    f32 f1E0;
    f32 f1E4;
    f32 f1E8;
    char _p1EC[0x4];
    f32 f1F0;
    f32 f1F4;
    f32 f1F8;
    char _p1FC[0x390];
    f32 sphere_scale;
    u32 sphere_color;
    char _p594[0x4];
    f32 radius;
} Type2;

typedef struct Type1 {
    char _p0[0xAC];
    Type2 *pvars;
} Type1;

f32 func_L00_005BD078(f32);

/* Advances the two sets of sphere rotation angles by a fixed step and copies the current radius
   and a gray color into the drawing fields. */
void hazard_emitter_spin_spheres(Type1 *moby) {
    Type2 *vars = moby->pvars;
    u32 color = 0xFF303030;
    f32 radius = vars->radius;
    f32 t;

    vars->f1E0 = func_L00_005BD078(vars->f1E0 + 0.03f);
    vars->f1E4 = func_L00_005BD078(vars->f1E4 + 0.03f);
    vars->f1E8 = func_L00_005BD078(vars->f1E8 + 0.03f);
    vars->f1F0 = func_L00_005BD078(vars->f1F0 - 0.021f);
    vars->f1F4 = func_L00_005BD078(vars->f1F4 - 0.021f);
    t = func_L00_005BD078(vars->f1F8 - 0.021f);
    vars->sphere_scale = radius;
    vars->sphere_color = color;
    vars->f1F8 = t;
}
