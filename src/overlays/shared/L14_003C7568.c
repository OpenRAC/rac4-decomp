/* cflags: -G8 */
#include "common.h"
#include "vu0.h"

typedef vu0_q Matrix[4];
extern Matrix *D_0021FF70;

typedef struct {
    s32 index;
    f32 dx;
    f32 dy;
} ScrollVars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x0F];
    u8 flags30;
    u8 pad31[0x7B];
    ScrollVars *vars;
} ScrollObject;

/* Object class 0xD06 scrolls one of four matrices. The two axes
 * have different lower wrap thresholds in both levels. */
void func_L14_003C7568(ScrollObject *self)
{
    ScrollVars *vars = self->vars;
    f32 *value, delta;

    switch (self->state) {
    case 0:
        self->flags30 = 255;
        self->state = 1;
        break;
    case 1:
        if (vars->index >= 4)
            vars->index = 0;
        if (vars->dx != 0.0f) {
            value = (f32 *)(vars->index * sizeof(Matrix) + (u32)D_0021FF70) + 12;
            delta = vars->dx * 0.016666668f;
            *value += delta;
            while (*value > 1.0f)
                *value -= 1.0f;
            while (*value < -1.0f)
                *value += 1.0f;
        }
        if (vars->dy != 0.0f) {
            value = (f32 *)(vars->index * sizeof(Matrix) + (u32)D_0021FF70) + 13;
            delta = vars->dy * 0.016666668f;
            *value += delta;
            while (*value > 1.0f)
                *value -= 1.0f;
            while (*value < 1.0f)
                *value += 1.0f;
        }
        break;
    }
}
