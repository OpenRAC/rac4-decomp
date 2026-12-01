#include "common.h"

typedef struct AudioEntry {
    s32 handle;
    u16 id;
    u8 kind;
    u8 flags;
    u8 state;
    u8 previous;
    u8 pad0A[0xE];
    u32 userdata;
    s32 unknown1C;
    f32 gain;
    f32 envelope;
    f32 remaining;
    f32 rate;
    u8 pad30[0x20];
} AudioEntry;

extern AudioEntry D_00355DC0[];
extern f32 D_0021DE8C;
extern s32 func_0048B250(void *manager, s32 arg1);
extern void func_0048AF50(void *manager, f32 delta);
extern void func_0048B408(AudioEntry *entry);
extern s32 func_00157FA8(void);
extern s32 func_00138D70(s32 mode);

void func_0048B280(void *manager, s32 arg1, s32 count, void (*callback)(s32), s32 cbarg) {
    AudioEntry *entry;

    for (; !func_0048B250(manager, arg1) && count != 0; count--) {
        if (callback != 0) {
            callback(cbarg);
        }
        func_0048AF50(manager, D_0021DE8C);
        func_00157FA8();
        func_00138D70(0);
    }
    if (!func_0048B250(manager, arg1)) {
        s32 i;
        for (i = 0; i < 3; i++) {
            entry = D_00355DC0 + i;
            if (entry->state != 0) {
                func_0048B408(entry);
            }
        }
    }
}
