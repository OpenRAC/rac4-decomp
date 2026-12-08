/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/*
 * PAL near match. SIZE ours 248 / disc 252.
 *
 * The order of the null tests, cursor advance and branch delay slots differs. Five references move within the shifted body.
 * 1/6 checked references match at their offsets; 5 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EEFC44 nonmatching/pal/net/func_01EEFC44.c --diff
 */
#include "common.h"

typedef struct NetworkSlot NetworkSlot;
typedef struct {
    u8 pad00[0x3C];
    s32 (*getValue)(NetworkSlot *);
} NetworkSlotMethods;

struct NetworkSlot {
    u8 pad00[0xB0];
    const NetworkSlotMethods *methods;
};

typedef struct {
    u8 pad00[8];
    NetworkSlot *slots[0x100];
} SlotList;

typedef struct {
    u8 pad00[0x3A30];
    s32 selected;
    u8 pad3A34[0x6358 - 0x3A34];
    SlotList *list;
} NetworkInstance;

typedef struct {
    u8 pad00[0xA4];
    NetworkInstance *local;
    NetworkInstance *alternate;
} NetworkModule;

extern NetworkModule *D_0016E4B0;
extern char D_0019C480[];
extern const char D_0019C570[];
extern s32 func_01EF3E04(s32);
extern void func_01F0C090(char *, s32);
extern s32 func_0011AE00(const char *, const char *, u32);

/* Lookup the named slot on the selected network instance. */
s32 func_01EEFC44(void)
{
    NetworkInstance *local = D_0016E4B0->local;
    NetworkInstance *alternate;
    NetworkSlot **cursor;
    NetworkSlot **match;
    s32 i;

    if (local == NULL || (alternate = D_0016E4B0->alternate) == NULL)
        return 0;
    if (alternate->selected != 0)
        cursor = alternate->list->slots;
    else
        cursor = local->list->slots;

    if (*cursor != NULL) {
        i = 0;
        match = cursor;
        do {
            s32 name = func_01EF3E04((s32)*cursor++);
            if (name == 0)
                func_01F0C090(D_0019C480, 0x71C);
            if (func_0011AE00((const char *)name, D_0019C570, 9) == 0) {
                NetworkSlot *slot = *match;
                return slot->methods->getValue(slot);
            }
            if (++i >= 0x100)
                return 0;
            ++match;
        } while (*cursor != NULL);
    }
    return 0;
}
