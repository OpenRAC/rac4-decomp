/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_005362F8(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 ASN1_UTCTIME_check(s32);
extern s32 d2i_ASN1_bytes(s32, s32, s32, s32, s32);

/* Decodes a UTCTime (tag 0x17) and checks its text; reports an error and returns 0 on failure,
   freeing a new string. */
s32 d2i_ASN1_UTCTIME(s32 *out, s32 pp, s32 length) {
    s32 entry = d2i_ASN1_bytes((s32)out, pp, length, 0x17, 0);
    if (entry == 0) {
        ERR_put_error(0xD, 0x87, 4, 0, 0);
        return 0;
    }
    if (ASN1_UTCTIME_check(entry) != 0) {
        return entry;
    }
    ERR_put_error(0xD, 0x87, 0x7B, 0, 0);
    if (out == 0 || *out != entry) {
        func_005362F8((void *)entry);
    }
    return 0;
}
