#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern u8 jumping_bot_interface[];
s32 jumping_bot_message_interface = 0;
s32 D_002218B8 = 0;
/* Returns the data block for id 13, 14 or 15 and writes its size in bytes (4, 28 or 16) through
   out_size; returns 0 for any other id. */
s32 *jumping_bot_get_interface(s32 a0, s32 id, s32 *out_size) {
    switch (id) {
    case 14:
        *out_size = 28;
        return (s32 *)jumping_bot_interface;
    case 13:
        *out_size = 4;
        return &jumping_bot_message_interface;
    case 15:
        *out_size = 16;
        return &D_002218B8;
    }
    return 0;
}
