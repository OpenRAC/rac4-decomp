/* Not matching yet: BYTES 108/652 (tools/try_func.py func_00468E58 --diff). Not part of the build. */
#include "common.h"

typedef struct { u8 *data; s32 size; s32 tag; s32 status; } Entry;
typedef struct { u8 pad0[0x28]; s32 errors; u8 pad2C[0xD4 - 0x2C]; } Card;
typedef struct { Card c[2]; u8 pad1A8[0x1B4 - 0x1A8]; s32 current; } CardState;

extern CardState D_00171948;
extern s32 D_0021F170;
extern s32 func_00468C38(u8 *);
extern s32 func_00468B40(Entry *);
extern s32 func_0011A2DC(const void *, const void *, s32);
extern void func_00453718(void *, const void *, s32);

/* Copies each saved chunk back into its table entry and counts unknown, short or missing ones. */
s32 func_00468E58(u8 *section, u8 *end, s32 index, Entry *table)
{
    s32 errors, total, i, n;
    u8 *dest, *src;

    if (func_00468C38(section) == 0) return 1;
    section += 8;
    errors = 0;
    total = 8;
    for (i = 0; table[i].data != 0; i++) table[i].status = 0;
    while (section < end && *(s32 *)section != -1) {
        for (i = 0; table[i].data != 0; i++) {
            if (table[i].tag == *(s32 *)section) break;
        }
        if (table[i].data != 0) {
            dest = table[i].data + index * table[i].size;
            if (((s32 *)section)[1] == table[i].size) {
                table[i].status = 1;
                n = table[i].size;
            } else if (((s32 *)section)[1] < table[i].size) {
                table[i].status = -1;
                n = ((s32 *)section)[1];
            } else {
                table[i].status = -2;
                n = table[i].size;
            }
            src = section + 8;
            if (func_0011A2DC(dest, src, n)) D_0021F170++;
            if (table[i].tag != 0x1770) {
                func_00453718(dest, src, n);
                total += 8 + ((n + 3) & ~3);
            } else {
                total += 8 + ((((s32 *)section)[1] + 3) & ~3);
            }
        } else {
            errors++;
        }
        section += 8 + ((((s32 *)section)[1] + 3) & ~3);
    }
    total += 8;
    if (total != func_00468B40(table)) errors++;
    section += 8;
    for (i = 0; table[i].data != 0 && table[i].tag != *(s32 *)section; i++) {
        if (table[i].status <= 0) errors++;
    }
    D_00171948.c[D_00171948.current].errors = errors;
    return errors;
}
