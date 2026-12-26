/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C41D0 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


typedef struct {
    char _p0[0x3C];
    s32 (*put_cipher_by_bytes)(void *, u8 *);
} V_004C41D0;
typedef struct {
    char _p0[0x8];
    V_004C41D0 *method;
} S_004C41D0;
typedef struct {
    s32 count;
    void **items;
} L_004C41D0;

/* Writes each cipher of the list in wire format with the method and returns the number of bytes.
   A null buffer only measures them. */
s32 ssl_encode_cipher_list(S_004C41D0 *ssl, L_004C41D0 *list, u8 *out) {
    u8 *start;
    s32 i;

    if (list == 0) {
        return 0;
    }
    start = out;
    for (i = 0; i < list->count; i++) {
        s32 n = ssl->method->put_cipher_by_bytes(list->items[i], out);
        if (out != 0) {
            out += n;
        }
    }
    return out - start;
}
