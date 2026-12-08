/* cflags: -mno-split-addresses */
/* BYTES 193/496 (72 words differ).
 * The callback loop uses different small-data address setup, and the request-completion guards schedule differently.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_00157F98 nonmatching/core/func_00157F98.c --diff
 */
#include "common.h"

typedef void (*Callback)(u32, u64);

typedef struct {
    Callback callback;
    u64 data;
} CallbackEntry;

extern s32 func_00158198(void);
extern void func_00127568(void *, s32);
extern void func_00158FF8(void);
extern s32 func_00159488(s32);

extern u32 D_001BD4C4[], D_0021D9C0[], D_0021D9C4[];
extern u64 D_0021DD00[];
u32 *D_0021DCA8 = 0;
s32 D_0021DCC4 = 0;
Callback D_0021DD0C = 0;
u64 D_0021DD10 = 0;
s32 D_0021DCE8 = 0;
s32 *D_0021DCC8[2] = {0, 0};
CallbackEntry *D_0021DCD8[2] = {0, 0};
u32 *D_0021DCE0[2] = {0, 0};
s32 D_0021DCF0 = 0;
Callback D_0021DCF8 = 0;
u32 D_21D9C0 = 0;
s32 D_0021DCBC = 0;
s32 D_0021DCEC = 0;
s32 D_0021DCC0 = 0;
void (*D_0021DCB8)(s32) = 0;

s32 func_00157F98(void)
{
    s32 slot, i;
    Callback callback;
    u64 data;
    CallbackEntry *entry;
    void (*finished)(s32);
    u32 result;

    if (D_0021DCA8 && func_00158198()) {
        if (D_0021DCC4) {
            if (D_0021DD0C)
                D_0021DD0C(D_001BD4C4[0], D_0021DD10);
            D_0021DD0C = 0;
            D_0021DCC4 = 0;
        } else {
            slot = (D_0021DCE8 ^ 1) != 0;
            for (i = 0; i < *D_0021DCC8[slot]; ++i) {
                entry = &D_0021DCD8[slot][i];
                if (entry->callback)
                    entry->callback(D_0021DCE0[slot][i + 1], entry->data);
            }
        }
    }

    if (D_0021DCF0) {
        func_00127568(D_0021D9C0, (s32)D_0021D9C4);
        result = D_0021D9C0[0];
        if (result != 0xFFFFFFFF) {
            callback = D_0021DCF8;
            if (callback) {
                data = D_0021DD00[0];
                D_0021DCF8 = 0;
                D_0021DD00[0] = 0;
                callback(result, data);
                D_0021D9C0[0] = 0;
            } else {
                D_21D9C0 = 0;
            }
            D_0021DCF0 = 0;
        }
    }

    if (!D_0021DCA8 && *D_0021DCC8[D_0021DCE8] && !D_0021DCEC)
        func_00158FF8();
    if (D_0021DCBC) {
        func_00159488(1);
        if (D_0021DCC0) {
            finished = D_0021DCB8;
            D_0021DCBC = 0;
            D_0021DCC0 = 0;
            if (finished)
                finished(1);
        }
    }
    return D_0021DCA8 != 0 || D_0021DCF0 != 0;
}
