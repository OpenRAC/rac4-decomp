/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_005049D8 (src/levels/39_multiplayer_menu/L39_005047E8.c, GPL-3.0), the same code in both games. */

typedef struct {
    char pad0[0x88];
    s32 err_data[0x10];
    s32 err_data_flags[0x10];
    char pad108[0x80];
    s32 top;
} ErrorState;
extern ErrorState *ERR_get_state();
/* Attaches data and flags to the latest entry of the error queue. */
void err_set_error_data(s32 data, s32 flags) {
    ErrorState *state = ERR_get_state();
    s32 index = state->top;
    if (index == 0) {
        index = 15;
    }
    state->err_data[index] = data;
    state->err_data_flags[state->top] = flags;
}
