/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/menu_connection.h"

typedef struct {
    void *object;
    void *descriptor;
} Resource;

struct MenuResources {
    s32 kind;
    Resource *current;
    u8 pad08[0x38];
    Resource items[5];
    MenuEntryArray *entries;
    s32 f6C;
};

typedef struct {
    MenuResources *resources;
    void *primary;
} SessionItems;

extern s64 func_L00_00527340(PalMenuConnection *, s32, s32, s32, u64, s32 *);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern MenuEntryArray *func_L00_00508528__pal(s32);
extern void *func_L00_004F7A78(void *, u8 **, u64);
extern s32 func_L00_004FF3D8(PalMenuConnection *, MenuEntryArray *);
extern s32 func_L00_00527B40(s64);
extern void *func_L00_004FF228(void);
extern void func_L00_004FF798(MenuResources *);
extern void *func_L00_004F7BE0(void *);
extern s32 func_L00_00508318(void *);
extern s32 func_L00_00527A98(void *, void *);
extern void func_L00_004F7FC0(void *);
extern void func_L00_004F7EA0(void *);
extern s32 func_L00_00506250(PalMenuConnection *, s32, s32);
extern void func_L00_00508310(MenuEntryArray *, MenuEntryRelease);

/* Read the menu records and keep the first item in its resource slot. */
s32 func_L00_005033F8(PalMenuConnection *s)
{
    s32 ready;
    u8 *next;
    s32 result = -1;
    s32 error;
    u8 *p;
    u64 size, total, amount, offset;
    void *item = NULL;
    MenuEntryArray *entries = NULL;
    MenuResources *resources;
    void *descriptor;
    s32 kind;

    amount = 0x19000;
    if (*(u64 *)(s->pad118 + 8)) amount = *(u64 *)(s->pad118 + 8);

    size = func_L00_00527340(s, 0x1130, 0x1131, -1, amount, &ready);
    if (!ready) return (s32)size;
    if (*(s32 *)(s->state->pad124 + 0x34) == 12) {
        *(s32 *)(s->state->pad164 + 4) = 1;
        return 1;
    }
    if (*(s32 *)(s->state->pad124 + 0x34) != 11) {
        error = 10;
        func_L00_004F84C8(20, 144, 0x72, 0, 0);
        goto alert;
    }
    p = s->pendingBuffer->data;
    entries = func_L00_00508528__pal(0);
    if (!entries) {
        func_L00_004F84C8(20, 144, 0x21, 0, 0);
        goto cleanup;
    }
    total = ((u64)p[0] << 16) | ((u64)p[1] << 8) | p[2];
    p += 3;
    if (total + 3 != size) {
        error = 50;
        func_L00_004F84C8(20, 144, 0x9F, 0, 0);
        goto alert;
    }
    for (offset = 0; offset < total; offset += 3 + amount) {
        amount = ((u64)p[0] << 16) | ((u64)p[1] << 8) | p[2];
        p += 3;
        if (amount + offset + 3 > total) {
            error = 50;
            func_L00_004F84C8(20, 144, 0x87, 0, 0);
            goto alert;
        }
        next = p;
        item = func_L00_004F7A78(NULL, &next, amount);
        if (!item) {
            error = 42;
            func_L00_004F84C8(20, 144, 0x80D, 0, 0);
            goto alert;
        }
        if (next != p + amount) {
            error = 50;
            func_L00_004F84C8(20, 144, 0x87, 0, 0);
            goto alert;
        }
        if (!func_L00_005081E0(entries, (s32)item)) {
            func_L00_004F84C8(20, 144, 0x21, 0, 0);
            goto cleanup;
        }
        item = NULL;
        p = next;
    }
    kind = func_L00_004FF3D8(s, entries);
    if (s->fB4 && !kind) {
        error = func_L00_00527B40(s->fE8);
        func_L00_004F84C8(20, 144, 0x86, 0, 0);
        goto alert;
    }
    resources = func_L00_004FF228();
    if (!resources) goto cleanup;
    if (((SessionItems *)s->fB0->pad90)->resources)
        func_L00_004FF798(((SessionItems *)s->fB0->pad90)->resources);
    ((SessionItems *)s->fB0->pad90)->resources = resources;
    resources->entries = entries;
    item = entries->entries[0];
    entries = NULL;
    descriptor = func_L00_004F7BE0(item);
    if (!descriptor || func_L00_00508318(descriptor)) {
        item = NULL;
        error = 2;
        func_L00_004F84C8(20, 144, 0xEF, 0, 0);
        goto alert;
    }
    kind = func_L00_00527A98(item, descriptor);
    if (kind < 0) {
        item = NULL;
        error = 2;
        func_L00_004F84C8(20, 144, 0xF7, 0, 0);
        goto alert;
    }
    resources->kind = kind;
    func_L00_004F7FC0(item);
    if (resources->items[kind].object) func_L00_004F7EA0(resources->items[kind].object);
    resources->items[kind].object = item;
    resources->current = &resources->items[kind];
    if (s->fB0 && ((SessionItems *)s->fB0->pad90)->primary)
        func_L00_004F7EA0(((SessionItems *)s->fB0->pad90)->primary);
    func_L00_004F7FC0(item);
    ((SessionItems *)s->fB0->pad90)->primary = item;
    item = NULL;
    result = 1;
    goto cleanup;

alert:
    func_L00_00506250(s, 2, error);
cleanup:
    if (item) func_L00_004F7EA0(item);
    if (entries) func_L00_00508310(entries, func_L00_004F7EA0);
    return result;
}
