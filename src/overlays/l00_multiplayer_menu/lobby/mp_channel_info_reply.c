#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006DB890 (src/levels/39_multiplayer_menu/L39_006D8E90.c, GPL-3.0), the same code in both games. */

typedef struct Obj_006DA090 {
    u8 pad00[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x38];
    s32 f50;
    s32 f54;
} Obj_006DA090;
extern Obj_006DA090 *mp_session;
extern Obj_006DA090 *mp_session;
typedef struct { s32 w[0x19]; } Type1;
/* Reply callback for a channel information request: clears the wait flag and stores the
   0x64-byte reply. */
void mp_channel_info_reply(Type1 *reply) {
    u8 *channels = *(u8 **)((u8 *)mp_session + 0x60);
    channels[0xF4] = 0;
    *(Type1 *)(channels + 0xF8) = *reply;
}
