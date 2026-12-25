/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"

/* Transfer callback that sets the value at +4 of the context to 5 and returns 5. */
s32 func_L00_007763A8(s32 a1,s32 a2,s32 a3,char *context) {
    *(s32 *)(context+4)=5; return 5;
}
