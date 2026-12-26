#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

s32 charset_loaded = 0;
u8 charset_byte_swapped = 0;
u8 charset_table = 0;
extern u8 *D_L00_00221274;

s32 charset_table_length = 0;
u8 D_L00_0021E63C = 0;
u8 D_L00_0021E63D = 0;
extern u8 *D_L00_0021E640;

extern u8 charset_data[];
extern s32 font_glyph_count(void);

/* Update the marker flags and publish the table after them. */
static inline void publish_marker_table(u8 *updated, u8 *second, u8 **table, s32 *status)
{
    if (charset_data[0] == 0xFF) {
        charset_data[1] = 0xFE;
        *updated = 1;
        *second = 0;
    } else if (charset_data[1] == 0xFF) {
        charset_data[0] = 0xFE;
        *updated = 1;
        *second = 1;
    }
    *table = &charset_data[2];
    *status = font_glyph_count();
}

void mp_keyboard_init_charset(void)
{
    publish_marker_table(&charset_byte_swapped, &charset_table, &D_L00_00221274, &charset_loaded);
}

/* Reads the two marker bytes of the character table header to set the enabled and byte-swapped
   flags, then records the table address and its length. */
void charset_setup_mp(void)
{
    publish_marker_table(&D_L00_0021E63C, &D_L00_0021E63D, &D_L00_0021E640, &charset_table_length);
}
