/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x8B88];
    s32 f8B88;
    s32 f8B8C;
};

void func_01EED528(s32);
void func_01EF0C1C(void *);
void func_01F088BC(void *, s32);
void func_01F094CC(void *);

/* Finishes the download: when `succeeded` is zero or the byte count is short of the total, raises
   error 0x1D and sends the request again; then enters state 3. */
void func_01F09ADC(Type1 *download, s32 arg1, s32 succeeded) {
    if ((succeeded == 0) || (download->f8B8C != download->f8B88)) {
        func_01EED528(0x1D);
        func_01F094CC(download);
    }
    func_01EF0C1C((u8 *)download + 0x8BC4);
    func_01F088BC(download, 3);
}
