#include "common.h"
#include "names/resident_data.h"

typedef void (*Callback)(u32, u64);
typedef struct {
    Callback callback;
    u64 data;
} CallbackEntry;
extern s32 func_00158198(void);
extern void func_00127568(void *, s32 *);
extern void func_00158FF8(void);
extern s32 func_00159488(s32 arg0);
extern u32 D_001BD4C4[];
extern u32 D_0021D9C0;
extern s32 D_0021D9C4;
u32 *snd_reply_buffer = 0;
void (*D_0021DCB8)(s32) = 0;
s32 D_0021DCBC = 0;
s32 D_0021DCC0 = 0;
s32 D_0021DCC4 = 0;
s32 *D_0021DCC8[2] = { 0, 0 };
CallbackEntry *D_0021DCD8[2] = { 0, 0 };
u32 *D_0021DCE0[2] = { 0, 0 };
s32 D_0021DCE8 = 0;
s32 D_0021DCEC = 0;
s32 D_0021DCF0 = 0;
CallbackEntry D_0021DCF8 __attribute__((section(".sdata"))) = { 0, 0 };
Callback D_0021DD0C = 0;
u64 D_0021DD10 = 0;

/* Run the sound driver's callbacks: deliver the results of a finished send, the reply of an
 * asynchronous request and the end of a load, and send the next queued buffer. Return whether
 * a send or a request is still running. */
s32 func_00157F98(void) {
    if (snd_reply_buffer != 0 && func_00158198() != 0) {
        if (D_0021DCC4 != 0) {
            if (D_0021DD0C != 0) {
                D_0021DD0C(D_001BD4C4[0], D_0021DD10);
            }
            D_0021DD0C = 0;
            D_0021DCC4 = 0;
        } else {
            s32 slot = D_0021DCE8 != 1;
            s32 i;

            for (i = 0; i < *D_0021DCC8[slot]; i++) {
                CallbackEntry *entry = (CallbackEntry *)((i << 4) + (s32)D_0021DCD8[slot]);

                if (entry->callback != 0) {
                    entry->callback(D_0021DCE0[slot][i + 1], entry->data);
                }
            }
        }
    }
    if (D_0021DCF0 != 0) {
        func_00127568(&D_0021D9C0, &D_0021D9C4);
        if (D_0021D9C0 != 0xFFFFFFFF) {
            Callback callback = D_0021DCF8.callback;

            if (callback != 0) {
                u64 data = D_0021DCF8.data;

                D_0021DCF8.callback = 0;
                D_0021DCF8.data = 0;
                callback(D_0021D9C0, data);
            }
            D_0021D9C0 = 0;
            D_0021DCF0 = 0;
        }
    }
    if (snd_reply_buffer == 0) {
        if (*D_0021DCC8[D_0021DCE8] != 0 && D_0021DCEC == 0) {
            func_00158FF8();
        }
    }
    if (D_0021DCBC != 0) {
        func_00159488(1);
        if (D_0021DCC0 != 0) {
            D_0021DCBC = 0;
            D_0021DCC0 = 0;
            if (D_0021DCB8 != 0) {
                D_0021DCB8(1);
            }
        }
    }
    return snd_reply_buffer != 0 || D_0021DCF0 != 0;
}
