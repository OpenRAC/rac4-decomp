/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BFB70 (src/levels/39_multiplayer_menu/L39_004BF3A0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/levels.h"

 

extern u32 ssl3_num_ciphers(void);
extern u32 func_L00_004FE270(u32);
extern u32 func_L00_004FDA18(u32);

/* Returns cipher `index` of the SSLv3 list followed by the SSLv2 list. */
s32 ssl23_cipher_at(u32 index) {
    u32 ssl3_count = ssl3_num_ciphers();
    if (index < ssl3_count) {
        return func_L00_004FE270(index);
    }
    return func_L00_004FDA18(index - ssl3_count);
}
