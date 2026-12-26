#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 moby_get_command_request(u32);
extern u32 moby_array;
extern u32 moby_list_end;
extern u32 request_mobys[];

s32 request_moby_count = 0;
u8 request_moby_list_built = 0;

/* Once only, fills a list with up to 256 mobys that have a request block, walking the moby
   array, and remembers the count. */
void request_moby_list_build(void) {
    u32 moby;
    u32 *dest;
    s32 count;
    u8 built;

    if (request_moby_list_built == 0) {
        moby = moby_array;
        dest = request_mobys;
        count = 0;
        for (;;) {
            if (moby >= moby_list_end) {
                built = 1;
                break;
            }
            if (moby_get_command_request(moby) != 0) {
                *dest = moby;
                dest++;
                count++;
                if (count >= 0x100) {
                    built = 1;
                    break;
                }
            }
            moby += 0x100;
        }
        request_moby_count = count;
        request_moby_list_built = built;
    }
}
