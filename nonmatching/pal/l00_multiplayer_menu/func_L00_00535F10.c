/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 532 / disc 520.
 *
 * Best bounded candidate: dec08w/p5.c, SIZE 532/520. The function checks tag 0x17, validates
 * five or six ASCII digit pairs against two tables, and permits an optional Z or a signed
 * two-pair offset. The level_00 ELF .data at 004A3010 and 004A3030 contains separate
 * contiguous eight-word minimum and maximum arrays. The resident program has code at the same
 * numeric address, so the level-specific data identity matters. Earlier drafts formed a
 * pointer beyond the one-past boundary when advancing the second suffix pair. p5 walks from
 * the first byte of each pair and cures that issue.
 *
 * The candidate checks before reading a second digit or suffix at the logical endpoint. Retail
 * allows the second-digit load when the incremented index equals the recorded length, and
 * could also load a marker at that index after accepting six pairs. A safe exact
 * reconstruction needs evidence for the backing buffer's padding and endpoint byte semantics.
 * Attempts using subtraction versus addition in the suffix room check and disabling strength
 * reduction did not improve the extent. The prefix digit checks, bound tables and suffix
 * dispatch remain to be scheduled. No direct level_00 call or word-sized pointer to this entry
 * was found to verify the padding contract.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_L00_00535F10 nonmatching/pal/l00_multiplayer_menu/func_L00_00535F10.c --diff
 */
#include "common.h"

typedef struct {
    s32 length, kind;
    const u8 *bytes;
} Record;

extern const s32 D_L00_004A3010[8];
extern const s32 D_L00_004A3030[8];

/* Validate a digit-pair record and its optional suffix. */
s32 func_L00_00535F10(const Record *record)
{
    s32 length, pos, field, value, first, second, marker;
    const u8 *bytes, *cursor;
    const s32 *low, *high;

    if (record->kind != 0x17) return 0;
    length = record->length;
    pos = 0;
    bytes = record->bytes;
    if (length < 11) return 0;
    cursor = bytes;
    for (field = 0; field < 6; ++field) {
        first = bytes[pos];
        if (field == 5) {
            marker = (s8)*cursor;
            if (marker == 'Z' || marker == '+' || marker == '-') goto suffix;
            first = *cursor;
        }
        if ((u32)(first - '0') >= 10) return 0;
        ++pos;
        ++cursor;
        if (length <= pos) return 0;
        second = *cursor;
        if ((u32)(second - '0') >= 10) return 0;
        ++pos;
        ++cursor;
        value = ((s8)first - '0') * 10 + (s8)second - '0';
        if (length < pos) return 0;
        if (value < D_L00_004A3010[field] || value > D_L00_004A3030[field]) return 0;
    }
    if (length == pos) return 1;
    marker = (s8)bytes[pos];
suffix:
    switch (marker) {
    case 'Z':
        ++pos;
        break;
    case '+':
    case '-':
        ++pos;
        if (length < pos + 4) return 0;
        low = D_L00_004A3010 + 6;
        high = D_L00_004A3030 + 6;
        cursor = bytes + pos;
        for (field = 6; field < 8; ++field) {
            first = cursor[0];
            if ((u32)(first - '0') >= 10) return 0;
            second = cursor[1];
            ++pos;
            if ((u32)(second - '0') >= 10) return 0;
            value = ((s8)first - '0') * 10 + (s8)second - '0';
            if (value < *low || value > *high) return 0;
            cursor += 2;
            ++pos;
            ++low;
            ++high;
        }
        break;
    }
    return (pos ^ length) == 0;
}
