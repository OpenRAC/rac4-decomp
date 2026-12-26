#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 is_online_game;
extern u8 D_0021EE18;
extern s32 packet_buffer_size_short;
extern s32 D_23AB0C[];

/* Writes the table offset for size to *address_out (or the ED90 value when set); returns -1 if size is above 0x40000. */
s32 work_buffer_override = 0;

/* Gives the address of a work buffer of the given size at the end of a memory region, or the
   override address when one is set and the game is not online. Returns -1, with a null address,
   for sizes above 0x40000. */
s32 work_buffer_get(u32 size, s32 *address_out) {
    if (size > 0x40000U) {
        *address_out = 0;
        return -1;
    }
    if (is_online_game == 1 || D_0021EE18 != 0 || work_buffer_override == 0) {
        *address_out = (D_23AB0C[0] + packet_buffer_size_short) - size;
    } else {
        *address_out = work_buffer_override;
    }
    return 0;
}
