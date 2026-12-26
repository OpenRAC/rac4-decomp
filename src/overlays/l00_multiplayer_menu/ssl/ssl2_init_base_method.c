/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Ssl23InitMethodView {
    u8 pad0[0x54];
    s32 extensions;
} Ssl23InitMethodView;
extern Ssl23InitMethodView ssl2_base_method_data;
extern s32 func_L00_00507D60(void);

/* Attach the shared method data to the negotiating SSL method once. */
void ssl2_init_base_method(void) {
    s32 methods = func_L00_00507D60();
    if (ssl2_base_method_data.extensions == 0) {
        ssl2_base_method_data.extensions = methods + 0x10;
    }
}
