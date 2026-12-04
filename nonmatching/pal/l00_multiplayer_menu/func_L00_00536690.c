/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE 216/224. Resolves the input length, grows its storage, and restores the old pointer on allocation failure. The saved pointer and branch schedule differ.
 * Reproduce with tools/check_func.py --version pal func_L00_00536690 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00536690
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00536690.c --diff. */
#include "pal/l00_hash_table.h"

typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    u8 pad0C[4];
    u64 flags;
} PalMenuEncodedInteger;

extern void *func_0011A370(void *, const void *, u32);
extern s32 func_0011AB04(const char *);

s32 func_L00_00536690(PalMenuEncodedInteger *integer, const u8 *value, s32 length)
{
    u8 *previous;

    if (length < 0) {
        if (value == NULL) {
            return 0;
        }
        length = func_0011AB04((const char *)value);
    }
    if (integer->length < length || integer->data == NULL) {
        previous = integer->data;
        if (previous != NULL) {
            integer->data = func_L00_004FB200(previous, length + 1, 0);
        } else {
            integer->data = func_L00_004FB1D8(length + 1);
        }
        if (integer->data == NULL) {
            integer->data = previous;
            return 0;
        }
    }
    integer->length = length;
    if (value != NULL) {
        func_0011A370(integer->data, value, length);
        integer->data[length] = 0;
    }
    integer->flags = 0;
    return 1;
}
