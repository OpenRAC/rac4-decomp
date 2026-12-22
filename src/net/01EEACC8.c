/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern const char D_0019B870[];

s32 func_01EEACC8(u8 *a0) {
    struct {
        s32 sp0;
        void *sp4;
    } st;

    st.sp0 = 0;
    st.sp4 = a0 + 0x698;
    st.sp4 = (void *)func_01EEB110(a0, st.sp4);
    if (st.sp4 == 0) {
        func_01F0C090(D_0019B870, 0x2B3);
        *(s32 *)(a0 + 0x869C) = 0x258;
    } else {
        while (func_01EEB1B0(a0, &st.sp4, &st.sp0) != 0) {
        }
    }
    return st.sp0;
}
