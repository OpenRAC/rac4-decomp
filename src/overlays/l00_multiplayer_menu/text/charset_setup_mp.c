/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
/* C adapted from rac3 func_L39_00595020 (L39), with hand fixes. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 charset_data[];
u8 charset_loaded = 0;
u8 charset_byte_swapped = 0;
u8 *charset_table = 0;
s32 charset_table_length = 0;
extern s32 func_L00_005BD910(void);
/* Reads the two marker bytes of the character table header to set the enabled and byte-swapped
   flags, then records the table address and its length. */
void charset_setup_mp(void) {
    if (charset_data[0] == 0xFF) {
        charset_data[1] = 0xFE;
        charset_loaded = 1;
        charset_byte_swapped = 0;
    } else if (charset_data[1] == 0xFF) {
        charset_data[0] = 0xFE;
        charset_loaded = 1;
        charset_byte_swapped = 1;
    }
    charset_table = &charset_data[2];
    charset_table_length = func_L00_005BD910();
}
