/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

u32 func_L00_005664E8(const char *s, char **end, s32 base, s32 *err);
u32 func_005664A8(u32 x);

/* Parses a dotted address of one to four numeric parts, stores the byte-swapped 32-bit address
   through addr when it is not null and returns 1, or 0 when the text is invalid. */
s32 inet_aton_mp(const char *text, u32 *addr) {
    u32 parts[4];
    u32 value;
    char *cursor;
    char *endptr;
    s32 err;
    s32 done, part_count;
    s32 ch;

    cursor = (char *)text;
    part_count = 0;
    done = 0;
    while (!done) {
        err = 0;
        value = func_L00_005664E8(cursor, &endptr, 0, &err);
        if (err == 0x22) {
            return 0;
        }
        if (endptr == cursor) {
            return 0;
        }
        parts[part_count] = value;
        cursor = endptr;
        ch = (unsigned char)*cursor;
        switch (*cursor) {
        case '.':
            if (part_count == 3) {
                return 0;
            }
            part_count++;
            cursor++;
            break;
        case '\0':
            done = 1;
            break;
        default:
            if ((u32)(ch - 9) < 5 || ch == ' ') {
                done = 1;
                break;
            }
            return 0;
        }
    }

    switch (part_count) {
    case 0:
        break;
    case 1:
        if (value > 0xffffff || parts[0] > 0xff) {
            return 0;
        }
        value |= parts[0] << 24;
        break;
    case 2:
        if (value > 0xffff || parts[0] > 0xff || parts[1] > 0xff) {
            return 0;
        }
        value |= (parts[0] << 24) | (parts[1] << 16);
        break;
    case 3:
        if (value > 0xff || parts[0] > 0xff || parts[1] > 0xff || parts[2] > 0xff) {
            return 0;
        }
        value |= (parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8);
        break;
    }
    if (addr != 0) {
        *addr = func_005664A8(value);
    }
    return 1;
}
