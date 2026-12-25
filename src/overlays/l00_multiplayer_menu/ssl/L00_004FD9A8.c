/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Ssl23InitMethodView {
    u8 pad0[0x54];
    s32 extensions;
} Ssl23InitMethodView;
extern Ssl23InitMethodView D_00499068;
extern s32 func_L00_00507D60(void);

/* Attach the shared method data to the negotiating SSL method once. */
void func_L00_004FD9A8(void) {
    s32 methods = func_L00_00507D60();
    if (D_00499068.extensions == 0) {
        D_00499068.extensions = methods + 0x10;
    }
}
