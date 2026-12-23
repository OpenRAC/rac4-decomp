/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported from rac3-decomp's func_L39_004DF4A8 (src/levels/39_multiplayer_menu/L39_004DF158.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct {
    s32 top;
    s32 dmax;
    s32 d;
    s32 neg;
} BN;
typedef struct {
    s32 pad;
    s32 version;
    s32 write_params;
    BN *p;
    BN *q;
    BN *g;
} DSA;
typedef struct {
    s32 length;
    s32 type;
    u8 *data;
    s64 flags;
} ASN1_STRING;

extern s32 func_L00_00537F68(BN *);
extern s32 func_L00_00535FB0(s32, s32, s32);
extern void func_L00_00535E08(u8 **, s32, s32, s32, s32);
extern void *func_L00_004FACD8(s32);
extern void func_L00_004FAD28(void *);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_005386D0(BN *, u8 *);
extern s32 func_L00_00535150(ASN1_STRING *, u8 **);

/* Encode the DSA parameters at cursor or measure them for a null cursor. Return
 * the DER byte count, zero for absent params or -1 on allocation failure. */
s32 func_L00_0051B2A8(DSA *params, u8 **cursor)
{
    BN *numbers[3];
    ASN1_STRING integer;
    u32 bits, i, content_len = 0, len, max = 0;
    s32 encoded_len, result = -1;
    u8 *next;

    if (params == 0) {
        return 0;
    }
    numbers[0] = params->p;
    numbers[1] = params->q;
    numbers[2] = params->g;

    for (i = 0; i < 3; i++) {
        if (numbers[i] == 0) {
            continue;
        }
        bits = func_L00_00537F68(numbers[i]);
        len = (bits == 0) ? 0 : ((bits / 8) + 1);
        if (len > max) {
            max = len;
        }
        len = func_L00_00535FB0(0, len, numbers[i]->neg ? 0x102 : 2);
        content_len += len;
    }

    encoded_len = func_L00_00535FB0(1, content_len, 16);
    if (cursor == 0) {
        return encoded_len;
    }

    next = *cursor;
    func_L00_00535E08(&next, 1, content_len, 16, 0);

    integer.type = 2;
    integer.data = func_L00_004FACD8(max + 4);
    if (integer.data == 0) {
        func_L00_004F84C8(13, 0xB2, 0x21, 0, 0);
        goto err;
    }

    for (i = 0; i < 3; i++) {
        if (numbers[i] == 0) {
            continue;
        }
        integer.length = func_L00_005386D0(numbers[i], integer.data);
        func_L00_00535150(&integer, &next);
    }
    func_L00_004FAD28(integer.data);
    result = encoded_len;
err:
    *cursor = next;
    return result;
}
