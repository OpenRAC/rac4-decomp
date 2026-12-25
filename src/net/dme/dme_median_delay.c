/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

s32 dme_client_timing(s32);

/* Sorts the client 100 timing samples and writes the median to out. Returns 0, 0x17 for a null
   out or 0x16 when there is no timing record. */
s32 dme_median_delay(s32 *out, s32 client) {
    u32 values[100];
    u32 *timing;
    u32 a;
    u32 b;
    s32 i;
    s32 j;

    if (out == NULL) return 0x17;
    timing = (u32 *)dme_client_timing(client);
    if (timing == NULL) return 0x16;
    i = 0;
    do {
        values[i] = *(u32 *)((char *)timing + (i << 2));
        i++;
    } while (i < 100);
    for (i = 99; i > 0; i--) {
        for (j = 0; j < i; j++) {
            a = values[j];
            b = values[j + 1];
            if (b < a) {
                values[j] = b;
                values[j + 1] = a;
            }
        }
    }
    *out = values[50];
    return 0;
}
