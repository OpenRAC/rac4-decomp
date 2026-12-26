/* cflags: @ee29 -O2 -G0 */
#include "pal/menu_time_callbacks.h"
#include "names/levels.h"

extern void func_00520F68(s32);
extern s32 func_00520FC0(s32, s32);
extern void func_00521010(s32, s32, s32, s32);
extern s32 ssl_time_new(void);
/* Compares an ASN.1 time (type 23 is UTCTime) with the current time and returns the comparison
   result. */
s32 x509_cmp_current_time(s32 *asn1_time) {
    s32 now = ssl_time_new();
    s32 parsed = ssl_time_new();
    s32 result;
    ssl_time_now((TimeValue *)now);
    if (asn1_time[1] == 0x17) func_00521010(asn1_time[2], asn1_time[0], 1, parsed);
    result = func_00520FC0(parsed, now);
    func_00520F68(parsed);
    func_00520F68(now);
    return result;
}
