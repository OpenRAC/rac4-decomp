#include "common.h"
typedef struct {
    s32 mode, flags;
    char rest[0x160];
} State;
extern State D_00322FC8[];
extern s32 func_00505B20(void);
typedef struct {
    u8 enabled;
    u8 pad[0x23];
} MenuEntry;

extern void func_004A1170(void *arg0);
extern void func_004A1240(void *, s32);
extern void func_004A1440(void *, void *, s32);
extern void func_004DC2C8(void);
extern s32 func_004DC7D8(void);
extern MenuEntry D_00323130[];

/* Rebuild the list from enabled templates, select an entry, and request a refresh. */
void func_004DC200(void)
{
    State *state;
    u8 *base;
    MenuEntry *entry;
    MenuEntry *end;
    u8 *list;

    state = D_00322FC8 + func_00505B20();
    base = (u8 *)state;
    func_004DC2C8();
    func_004A1170(base + 0xE4);
    entry = D_00323130;
    end = entry + 9;
    do {
        if (entry->enabled != 0)
            func_004A1440(base + 0xE4, entry, -1);
        list = base + 0xE4;
        entry++;
    } while ((s32)entry < (s32)end);

    if (*(s32 *)(list + 0x50) > 0) {
        func_004A1240(list, func_004DC7D8());
    }
    state->flags = (state->flags | 2) & ~1;
}
