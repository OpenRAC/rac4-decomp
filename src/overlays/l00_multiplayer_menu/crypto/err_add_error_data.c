/* cflags: @ee29 -O2 -G0 -msingle-float */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void func_0011A5D0(u8 *, u8 *);
extern s32 libc_strlen(u8 *);
extern void *func_004FAD00(void *, s32, s32);
extern void func_004FAD28(void *);
extern void *crypto_malloc(s32);
extern void func_L00_005407E8(s32 a0, s32 a1);

/* Adds each non-null variadic argument to a growing buffer, then closes it with code 3. */
void err_add_error_data(s32 count, ...) {
    u8 *string;
    u8 *text;
    s32 length;
    s32 i;
    u8 *ap;
    s32 capacity;
    void *grown;
    s32 temp_a2;

    capacity = 0x40;
    text = crypto_malloc(0x41);
    if (text != NULL) {
        *text = 0;
        ap = (u8 *)__builtin_next_arg(count) - 0x38;
        length = 0;
        for (i = 0; i < count; i++) {
            ap += 8;
            string = *(u8 **)(ap - 8);
            if (string != NULL) {
                length += libc_strlen(string);
                temp_a2 = capacity + 1;
                if (capacity < length) {
                    capacity = length + 0x14;
                    grown = func_004FAD00(text, length + 0x15, temp_a2);
                    if (grown == NULL) {
                        func_004FAD28(text);
                        return;
                    }
                    text = grown;
                }
                func_0011A5D0(text, string);
            }
        }
        func_L00_005407E8(text, 3);
    }
}
