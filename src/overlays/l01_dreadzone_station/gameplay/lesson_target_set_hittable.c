#include "common.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct LessonTargetVars LessonTargetVars;
struct LessonTargetVars {
    char _p0[0x29C];
    s32 f29C;
};
struct Moby {
    char _p0[0xAC];
    LessonTargetVars *vars;
};
/* Update the observed field through the documented pointer offsets. */

/* Stores a value at pvars +0x29C; the lesson script passes 1 when it brings a target out and 0
   at other steps. */
void lesson_target_set_hittable(Moby *moby, s32 value) {
    moby->vars->f29C = value;
}
