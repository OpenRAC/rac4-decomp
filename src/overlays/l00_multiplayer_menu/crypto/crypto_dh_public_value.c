/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x1C];
    void *context;
} DhOperation;

extern s32 crypto_method_generate_key(void *arg0, s32 arg1);
extern s32 crypto_method_export_public(void *arg0, u8 *arg1, u32 *arg2, u32 arg3, s32 arg4);
extern s32 crypto_method_query(void *arg0, s32 arg1, s32 arg2, u32 *arg3);

/* reads data into buf, right-aligning it to the full size and zero-padding the front */
s32 crypto_dh_public_value(DhOperation *arg0, u8 *buf, u32 *len) {
    u32 size;
    u32 have;
    s32 diff;
    s32 i;
    s32 j;
    s32 result;

    if (arg0->context == 0) {
        result = 0x2722;
    } else if ((result = crypto_method_generate_key(arg0->context, 0)) == 0
            && (result = crypto_method_query(arg0->context, 0x103, 0, &size)) == 0
            && (result = crypto_method_export_public(arg0->context, buf, len, size, 0)) == 0) {
        have = *len;
        if (have < size) {
            diff = size - have;
            i = size - 1;
            j = have - 1;
            for (; i >= diff; i--, j--) {
                buf[i] = buf[j];
            }
            for (; i >= 0; i--) {
                buf[i] = 0;
            }
            *len = size;
        } else {
            result = (size < have) ? 0x2711 : 0;
        }
    }
    return result;
}
