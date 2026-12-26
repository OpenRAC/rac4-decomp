/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct RiserPart {
    u8 pad0[0x10];
    vu0_q position;
} RiserPart;

typedef struct RiserVars {
    u8 pad0[0x60];
    RiserPart *part;
    f32 progress;
} RiserVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x8B];
    RiserVars *vars;
} Moby;

/* In every mode but 5, copies the object's f10 vector into its fAC->f60 record
   and lowers that vector's z by twice the remaining fraction 1 - fAC->f64. */
void riser_place_part(Moby *moby) {
    RiserVars *vars = moby->vars;
    vu0_q v;
    vu0_q scale;
    f32 drop;

    if (moby->state == 5) {
        return;
    }
    vars->part->position = moby->position;
    drop = 1.0f - vars->progress;
    drop = drop + drop;
    v = vars->part->position;
    /* qmtc2 takes a 64-bit GPR: widen the bits of drop to 64 bits. */
    __asm__("qmtc2 %2, %1\n\tvsubx.z %0, %0, %1x"
            : "+j"(v), "=&j"(scale)
            : "r"((s64)*(s32 *)&drop));
    vars->part->position = v;
}
