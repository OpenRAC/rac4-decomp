#include "common.h"
typedef struct {
    s32 mode, flags;
    char rest[0x160];
} State;
extern State D_00322FC8[];
extern s32 func_00506BB8(void);
extern void func_004DCCB8(void), func_004DD160(void), func_004DD558(void), func_004DDA40(void), func_004DD810(void), func_00502520(void *);
void func_004DCBE8(void *descriptor)
{
    State *p = D_00322FC8 + func_00506BB8();
    switch (p->mode) {
    case 0:
        p->mode = 2;
        break;
    case 2:
        func_004DCCB8();
        break;
    case 1:
        func_00502520(descriptor);
        break;
    }
    if (p->flags & 1)
        func_004DD160();
    if (p->flags & 2)
        func_004DD558();
    func_004DDA40();
    func_004DD810();
}

typedef struct {
    u8 enabled;
    u8 pad[0x23];
} MenuEntry;

extern void func_004A1EA8(void *arg0);
extern void func_004A1F78(void *, s32);
extern void func_004A2178(void *, void *, s32);
extern void func_004DD228(void);
extern s32 func_004DD738(void);
extern MenuEntry D_00323130[];

/* Rebuild the list from enabled templates, select an entry, and request a refresh. */
void func_004DD160(void)
{
    State *state;
    u8 *base;
    MenuEntry *entry;
    MenuEntry *end;
    u8 *list;

    state = D_00322FC8 + func_00506BB8();
    base = (u8 *)state;
    func_004DD228();
    func_004A1EA8(base + 0xE4);
    entry = D_00323130;
    end = entry + 9;
    do {
        if (entry->enabled != 0)
            func_004A2178(base + 0xE4, entry, -1);
        list = base + 0xE4;
        entry++;
    } while ((s32)entry < (s32)end);

    if (*(s32 *)(list + 0x50) > 0) {
        func_004A1F78(list, func_004DD738());
    }
    state->flags = (state->flags | 2) & ~1;
}
