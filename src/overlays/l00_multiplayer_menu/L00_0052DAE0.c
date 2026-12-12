/* cflags: @ee29 -O2 -G0 */
#include "common.h"

/* C adapted from rac3-decomp func_L39_004F1CE0 */

extern void *D_004A1B00;
extern s32 D_004A1B04;
extern s32 func_L00_0051AA08(s32, void **, s32, void *, void *, void *, void *);

/* Hands out the next index of the table at D_004A1B00. */
s32 func_L00_0052DAE0(s32 arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    D_004A1B04++;
    return func_L00_0051AA08(D_004A1B04 - 1, &D_004A1B00, arg0, arg1, arg2, arg3, arg4);
}
