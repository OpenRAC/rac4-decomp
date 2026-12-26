/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern float death_height;

void func_L01_004B3C50(void);
void func_L01_004B2E50(void *arg0);
void moby_unit_enable(void *arg0);
void moby_set_state(void *arg0, s32 state, s32 type);

/* Resets a trooper: clears its attack and route fields, sets its death height 10 below itself
   (no higher than the level's), reinitializes it and puts it in state 3, mode 3. */
void route_trooper_reset(u8 *moby)
{
    float margin = 10.0f;
    u8 *vars = *(u8 **)(moby + 0xAC);
    float height;

    *(s16 *)(vars + 0x67E) = -1;
    vars[0x682] = 0;
    vars[0x683] = 0;
    vars[0x485] = 0;
    vars[0x687] = 0;
    *(s32 *)(vars + 0x674) = 0;
    /* The do/while keeps the `death_height` load after the subtraction, as in retail. */
    do {
        height = *(float *)(moby + 0x18) - margin;
    } while (0);
    *(float *)(vars + 0x228) = MIN(death_height, height);
    func_L01_004B3C50();
    func_L01_004B2E50(moby);
    moby_unit_enable(moby);
    moby_set_state(moby, 3, 3);
}
