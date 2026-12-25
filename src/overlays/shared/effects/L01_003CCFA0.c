/* cflags: @ee29 -O2 -G8 */
#include "common.h"

/* Adapted to NTSC-U from the matched PAL function 003CD288 in
 * src/pal/overlays/shared/effects/L01_003CD5D0.c at OpenRAC main 3181de05. */
typedef struct {
    u8 pad00[0x4E];
    u8 flag;
} ObjectFields;

typedef struct {
    u8 pad00[0xAC];
    ObjectFields *data;
} FlagObject;

extern FlagObject *D_00220B70;

/* Returns 1 when the current manager object's flag at pvar+0x4E is set, else 0 (also 0 without
   an object). The flag is probably whether the view is indoors. */
s32 func_L01_003CCFA0(void) {
    if (D_00220B70 != NULL) {
        ObjectFields *fields = D_00220B70->data;
        return fields->flag != 0;
    }
    return 0;
}
