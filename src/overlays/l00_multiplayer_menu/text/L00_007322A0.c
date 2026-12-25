#include "common.h"
#include "names/core.h"

extern void libc_strcpy(void *, void *);
extern char *libc_strncpy(char *, char *, s32);
extern u32 libc_snprintf(s8 *arg0, u32 arg1, s8 *arg2, ...);
extern s32 func_L00_005C9F50(s32);
extern void *func_L00_00732250(s32 unused, s32 val, s16 *e, u32 n);
extern u8 D_00220FE0[];
extern u8 D_004E96E8[];
extern u8 D_004E9768[];

// Fills the entry at entry from the table row picked by key's kind, or from the fallback text.
void func_L00_007322A0(s32 arg0, s32 *key, u8 *entry) {
    s32 *row;

    row = NULL;
    if (key[0] == 6) {
        row = func_L00_00732250(arg0, key[1], (s16 *)D_004E96E8, 8);
    } else if (key[0] == 7) {
        row = func_L00_00732250(arg0, key[1], (s16 *)D_004E9768, 0xB);
    }
    if (row != NULL) {
        libc_snprintf(entry, 0x50, (row[1] != -1) ? func_L00_005C9F50(row[1]) : D_00220FE0, key[1]);
        entry[0x4F] = 0;
        libc_strncpy(entry + 0x50, (row[2] != -1) ? func_L00_005C9F50(row[2]) : D_00220FE0, 0xA0);
        entry[0xEF] = 0;
        libc_strncpy(entry + 0xF0, (row[3] != -1) ? func_L00_005C9F50(row[3]) : D_00220FE0, 0xA0);
        entry[0x18F] = 0;
        return;
    }
    libc_strcpy(entry, func_L00_005C9F50(0x11B1));
}
