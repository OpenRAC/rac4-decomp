/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct Type1 Type1;
extern void func_01EEA034(Type1 *, s32);
extern s32 web_get_heap(void);
extern s32 func_01EF0550(s32, s32);
extern void func_01F088BC(void *arg0, s32 arg1);

/* When arg1 is 0, resets the member at +0xB8 and the value at +0x8B7C and frees the non-null
   buffers of the two 0x18-byte entries at +0x8B90. */
void func_01F087F8__pal(s32 self, s32 arg1) {
    s32 var_s2;
    s32 var_s3;
    s32 *temp_s0;

    if (arg1 == 0) {
        var_s3 = 0x8B90;
        func_01EEA034((Type1 *)(self + 0xB8), arg1);
        func_01F088BC((void *)self, 0);
        var_s2 = 1;
        do {
            temp_s0 = (s32 *)((s32)((u8 *)self + 8) + var_s3);
            var_s3 += 0x18;
            if (*temp_s0 != 0) {
                func_01EF0550(web_get_heap(), *temp_s0);
                *temp_s0 = 0;
            }
            var_s2 -= 1;
        } while (var_s2 >= 0);
    }
}
