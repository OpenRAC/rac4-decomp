#include "common.h"

typedef struct State {
    u8 enabled;
    u8 unknown1[3];
    s32 index;
    s32 selected;
    s32 selector;
    u8 unknown10[8];
    u64 primary_key;
    u64 current;
    u64 current_secondary;
    u64 key30;
    u64 key38;
    u8 unknown40[8];
    u64 key48;
} State;

typedef struct Entry {
    u8 prefix[0x10];
    u64 key;
    u8 pad18[8];
    u64 key20;
    u8 pad28[8];
} Entry;

extern State D_00239640;
extern Entry D_003D77B0[];
extern u32 *D_00221F20;
extern s32 D_00220A58;
u8 D_0021ECB0[5] = { 0, 1, 0, 1, 0 };

extern void func_0044D238(unsigned int a1);
extern void func_0044D1B8(unsigned int a1);
extern void func_0044DD78(void *unused, s32 id);
extern void func_0044DEC0(void *arg0, s32 arg1);

static inline void emit_entry(void *entry)
{
    D_00221F20[0] = 0x30000003;
    D_00221F20[1] = (u32)entry;
    D_00221F20[2] = 0;
    D_00221F20[3] = 0x50000003;
    D_00221F20 += 4;
}

// Selects entry index of D_003D77B0 for D_00239640: when the keys differ, emits a packet tag, copies the keys and sets bit 0 of D_00220A58 if D_0021ECB0[index] is set.
void func_0044D960(void *arg0, s32 index, s32 id, s32 arg3)
{
    State *s = &D_00239640;
    u64 key;
    s32 mask;

    if (D_00239640.enabled == 0) {
        func_0044D238((u32)s);
        emit_entry(&D_003D77B0[index]);
        func_0044DD78(arg0, id);
        return;
    }
    key = D_003D77B0[index].key;
    mask = (key & ~0xFF) ? -1 : 0xFF;
    if (s->index == index) {
        if ((s->primary_key & mask) == (key & mask) && s->key30 == D_003D77B0[index].key20) {
            func_0044D1B8((u32)s);
            func_0044D238((u32)s);
            func_0044DD78(arg0, id);
            func_0044DEC0(arg0, arg3);
            return;
        }
    } else if ((s->primary_key & mask) == (key & mask) && s->key30 == D_003D77B0[index].key20) {
        s->index = index;
        func_0044D1B8((u32)s);
        func_0044D238((u32)s);
        func_0044DD78(arg0, id);
        func_0044DEC0(arg0, arg3);
        return;
    }
    emit_entry(&D_003D77B0[index]);
    D_00239640.index = index;
    D_00239640.primary_key = D_003D77B0[index].key;
    D_00239640.key30 = D_003D77B0[index].key20;
    func_0044D1B8((u32)&D_00239640);
    func_0044D238((u32)&D_00239640);
    func_0044DD78(arg0, id);
    func_0044DEC0(arg0, arg3);
    if (D_0021ECB0[index] != 0) {
        D_00220A58 |= 1;
    }
}
