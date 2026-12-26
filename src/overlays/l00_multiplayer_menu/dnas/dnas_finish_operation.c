/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from rac3 func_L39_004D5370 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"


extern u8 dnas_session[];
extern s32 wait_sema(s32);
extern s32 dnas_transition(s32, s32, s32);

/* Closes the connection, clears 32 bytes of session data, takes the state lock and moves the
   session to its finishing state, passing -1 as the mode when closing. */
void dnas_finish_operation(s32 result, s32 closing)
{
    u8 *p = dnas_session;
    u8 *q = p + 0x10544;
    u32 i;

    (*(void (**)(void))(p + 0x10720))();
    for (i = 0; i < 0x20; i++) {
        q[i] = 0;
    }
    p = dnas_session;
    wait_sema(*(s32 *)(p + 0x106D4));
    dnas_transition(0, closing ? -1 : *(s32 *)(p + 0x106B4), result);
}
