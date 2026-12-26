/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x674];
    u8 state;
    u8 pad675[0x6C8 - 0x675];
    Moby *linked;
} MobyVars;

struct Moby {
    u8 pad00[0xAC];
    MobyVars *vars;
};

extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);

/* Select the base position, then add the transformed offset to xyz.
 * The base position supplies w even when the offset is present. */
vu0_q squad_bot_get_muzzle_position(Moby *obj, const vu0_q *offset)
{
    struct {
        vu0_q columns[4];
        vu0_q transformed;
        vu0_q position;
    } frame;
    MobyVars *vars = obj->vars;
    s32 state;

    moby_joint_world_matrix(obj, 0, frame.columns);
    state = vars->state;
    if (state == 1 || state == 8 || state == 0 || state == 5)
        frame.position = frame.columns[3];
    else
        moby_joint_world_position(vars->linked, 0, &frame.position);

    if (offset) {
        vu0_q x = frame.columns[0];

        /* Load each column just before use. The X register is reused for
         * Z and then for the base position, the Y register for W and the
         * transformed offset. The entire ACC chain stays in this block. */
        __asm__("vmulax.xyzw ACC, %1, %2x\n\t"
                "lqc2 %0, %3\n\t"
                "vmadday.xyzw ACC, %0, %2y\n\t"
                "lqc2 %1, %4\n\t"
                "vmaddaz.xyzw ACC, %1, %2z\n\t"
                "lqc2 %0, %5\n\t"
                "vmaddw.xyzw %0, %0, %2w\n\t"
                "lqc2 %1, %6\n\t"
                "vadd.xyz %1, %1, %0"
                : "=&j"(frame.transformed), "=&j"(frame.position)
                : "j"(*offset), "m"(frame.columns[1]), "m"(frame.columns[2]),
                  "m"(frame.columns[3]), "m"(frame.position), "1"(x));
    }
    return frame.position;
}
