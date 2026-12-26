/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BFAD0 (src/levels/39_multiplayer_menu/L39_004BF3A0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct SslMethod {
    u8 pad0[0x54];
    s32 timeout;
} SslMethod;
extern SslMethod ssl23_client_method_data;
extern s32 func_L00_00507D60(void);

/* Sets the negotiating method's timeout from a base value plus 16 the first time it runs. */
void ssl23_init_method(void) {
    s32 base = func_L00_00507D60();
    if (ssl23_client_method_data.timeout == 0) {
        ssl23_client_method_data.timeout = base + 0x10;
    }
}
