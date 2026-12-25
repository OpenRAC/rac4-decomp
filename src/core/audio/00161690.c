#include "common.h"
#include "names/resident_data.h"

extern s32 func_00161568(void);
extern void func_00152058(s32, s32, s32, void *);

s32 voice_headset_handle = 0;
s32 D_0021E028 = 0;
s32 D_0021E040 = 0;

/* Initializes the headset once, then, if ready, passes the buffer and length to func_00152058
   and returns the length it reports; otherwise returns 0. */
s32 func_00161690(s32 buffer, s32 length) {
    s32 transferred;

    transferred = 0;
    if (D_0021E028 == 0) {
        func_00161568();
    }
    if (D_0021E028 == 1) {
        D_0021E040 = length;
        func_00152058(voice_headset_handle, 1, buffer, &D_0021E040);
        transferred = D_0021E040;
    }
    return transferred;
}
