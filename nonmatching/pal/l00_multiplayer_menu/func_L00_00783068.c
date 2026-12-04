/* cflags: -fno-expensive-optimizations */
/* PAL SCES_532.85 near miss.
 * SIZE ours 408 / disc 416. Output setup, comparison registers and the count load are reordered. The key
 * mappings and terminator behavior are recovered.
 * The candidate reuses one base for the five pending keys and the terminator index. The position-based check
 * compares its base against a different retail instruction. The retail LUI at 00783078 and the uses at
 * 00783084 and 007831DC independently confirm canonical D_003B1720_ at 003B1720, also used by the matched
 * reset routine.
 * Run python3 tools/check_func.py --version pal func_L00_00783068
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00783068.c --diff.
 */
#include "common.h"

typedef struct {
    u8 flags;
    u8 pad01[0xDB];
    char text[5];
} InputReport;

extern s32 D_003B1720_[];

/* Translate pending keys into the input report's flags and text. */
char *func_L00_00783068(InputReport *report) {
    s32 remaining;
    s32 length = 0;
    s32 *data = D_003B1720_;
    s32 *keys = data + 1;
    char *text = report->text;
    char *result;

    for (remaining = 4; remaining >= 0; remaining--, keys++) {
        s32 key = *keys;

        result = report->text;
        if ((u32)key & 0x80000000u) {
            if ((u32)key == 0x80000052u) {
                report->flags |= 0x81;
            } else if ((u32)key == 0x80000051u) {
                report->flags |= 0x82;
            } else if ((u32)key == 0x80000050u) {
                report->flags |= 0x83;
            } else if ((u32)key == 0x8000004Fu) {
                report->flags |= 0x84;
            } else if ((u32)key == 0x8000004Au) {
                report->flags |= 0x85;
            } else if ((u32)key == 0x8000004Du) {
                report->flags |= 0x86;
            } else if ((u32)key == 0x8000004Cu) {
                report->flags |= 0x87;
            }
        } else if (key == 8) {
            report->flags |= 0x89;
        } else if (key == 10) {
            report->flags |= 0x88;
        } else {
            text[length++] = key;
        }
    }

    if (data[0] < 5) {
        result[data[0]] = '\0';
    }
    return result;
}
