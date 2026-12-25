#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern int func_0045C850(void *q, int value);
extern int popup_queue_show_next(char *p);
extern s32 func_004CE088(u8 *arg0);
extern s32 func_004CE428(s32 i);
extern s32 gui_context_current(void);

typedef struct {
    u8 pad0[0x8];
    s32 f8;
} Type4;

typedef struct {
    u8 pad0[0x8];
    Type4 *f8;
    u8 padC[0xC];
} Type3;

typedef struct {
    u8 pad0[0x34];
    Type3 *f34;
    u8 pad38[0x18];
    s32 f50;
    s32 f54;
    u8 pad58[0x14];
} Type2;

typedef struct {
    u8 pad0[0x210];
    Type2 f210;
    s32 f27C;
} Type1;

extern unsigned int tip_seen_bits[];
extern char D_23A800[];
extern Type1 D_30ECC0[];

static inline Type3 *get_entry(Type2 *sub) {
    if (sub->f54 < 0) {
        return 0;
    }
    return &sub->f34[sub->f54];
}

/* Validate the selected list item for the current context, record it if unset in `tip_seen_bits`, and enqueue it. */
void func_004CE1D0(void) {
    s32 ctx;
    Type1 *slot;
    Type2 *list;
    Type3 *entry;
    Type4 *tip;
    u32 val;

    ctx = gui_context_current();
    slot = &D_30ECC0[ctx];
    list = &slot->f210;
    if (list->f50 <= 0) {
        return;
    }

    entry = get_entry(list);
    tip = entry->f8;
    if (func_004CE088((u8 *)tip) == 0) {
        return;
    }

    val = func_004CE428(tip->f8);
    if ((tip_seen_bits[val >> 5] & (1 << (val & 0x1F))) == 0) {
        D_30ECC0[ctx].f27C = val;
    }
    func_0045C850(D_23A800, val);
    popup_queue_show_next(D_23A800);
}
