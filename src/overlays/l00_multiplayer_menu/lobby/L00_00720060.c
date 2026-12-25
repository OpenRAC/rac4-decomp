#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

extern s32 mp_session;
extern char *libc_strcpy(char *, char *);
extern s32 libc_strlen(u8 *);
extern void func_005C17B0(void *, void *, s32);
extern s32 func_L00_0076B4E8(void *, u8, s32);
extern s32 func_L00_0076C1F0(void *, s32, s32);

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
    u8 pad24[0x19C];
    s32 f1C0;
} Type4;

typedef struct {
    s32 f0;
    s32 f4;
    Type4 **f8;
} Type5;

typedef struct {
    s32 f0;
    u8 pad4[0x4F4];
    u8 f4F8;
    u8 pad4F9[3];
    s32 f4FC;
    u8 f500;
    u8 pad501[7];
    s32 f508;
    u8 pad50C[4];
    Type5 f510[1];
} Type3;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x50];
    s32 *f58;
} Type6;

typedef struct {
    u8 pad0[0xBC];
    Type6 *fBC;
    u8 padC0[0x1A5];
    u8 f265;
    u8 pad266[0x146];
    s32 f3AC;
    u8 f3B0;
    u8 f3B1;
    u8 pad3B2[2];
    s32 f3B4;
    s32 f3B8[16];
    char f3F8[16][16];
    u8 pad4F8[5];
    u8 f4FD;
} Type2;

/* Refreshes the second list on the challenges screen in the same way, taking entries whose field
   +0x20 is the local player and showing the name from field +0x1C. */
void func_L00_00720060(Type2 *screen) {
    char *sp[16];
    char buf[16][0x50];
    Type3 *data;
    Type5 *entries;
    Type4 *entry;
    s32 i;
    s32 entry_count;
    s32 selected_id;
    s32 selected_row;
    s32 j;
    s32 r;

    data = *(Type3 **)(mp_session + 0x3C);
    if (screen->f3B0 == 1) {
        if (data->f500 != 0) {
            return;
        }
        if (screen->f265 == 0 && screen->f3B1 == 0 && screen->f4FD == 0) {
            func_L00_0076B4E8(data, 0, 0);
            screen->f3B1 = 1;
            screen->f3AC = data->f508;
            screen->f3B0 = 0;
        }
    }
    if (data->f500 != 0 || screen->f3B1 == 0) {
        return;
    }
    if (data->f508 == screen->f3AC) {
        return;
    }
    entries = 0;
    if (data->f4F8 != 0 && data->f4FC >= 0) {
        entries = &data->f510[data->f4FC];
    }
    screen->f3B1 = 0;
    if (entries == 0) {
        return;
    }
    if (data->f508 == screen->f3AC) {
        return;
    }
    selected_id = -1;
    screen->f3AC = data->f508;
    entry_count = entries->f4;
    screen->f3B4 = 0;
    selected_row = 0;
    r = ((s32 (*)(Type6 *))screen->fBC->f58[0xA8 / 4])(screen->fBC);
    if (r != selected_id) {
        selected_id = screen->f3B8[r];
    }
    for (i = 0; i < entry_count && screen->f3B4 < 16; i++) {
        entry = entries->f8[i];
        if (entry->f20 == data->f0) {
            s32 n;

            screen->f3B8[screen->f3B4] = entry->f1C0;
            r = func_L00_0076C1F0(data, entry->f1C, entry->f1C);
            libc_strcpy(screen->f3F8[screen->f3B4], (char *)(r + 0x20));
            n = screen->f3B4;
            sp[n] = screen->f3F8[n];
            if ((selected_id ^ screen->f3B8[n]) == 0) {
                selected_row = n;
            }
            screen->f3B4 = n + 1;
        }
    }
    for (j = 0; j < screen->f3B4; j++) {
        func_005C17B0(buf[j], sp[j], libc_strlen((u8 *)sp[j]));
        sp[j] = buf[j];
    }
    ((void (*)(Type6 *, s32, char **))screen->fBC->f58[0x80 / 4])(screen->fBC, screen->f3B4, sp);
    ((void (*)(Type6 *, s32))screen->fBC->f58[0xA4 / 4])(screen->fBC, selected_row);
    if (screen->f3B4 > 0) {
        if (screen->fBC->f4 < 4) {
            ((void (*)(Type6 *, s32, s32))screen->fBC->f58[0x20 / 4])(screen->fBC, 4, 0);
        }
    } else if (screen->fBC->f4 >= 4) {
        ((void (*)(Type6 *, s32, s32))screen->fBC->f58[0x20 / 4])(screen->fBC, 3, 0);
    }
}
