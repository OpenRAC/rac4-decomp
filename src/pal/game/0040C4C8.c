/* cflags: @ee296 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050E948. */
#include "common.h"

extern void func_00403308(void *, s32, s32);
extern s32 func_0040CD40(void *);

typedef struct {
    u16 year;
    u16 month;
    u16 day;
    u16 hour;
    u16 minute;
    u16 second;
    u32 micro;
    s16 zone;
} S;

s32 func_0040C4C8__pal(u8 *out, s32 *outLen, S *in)
{
    s32 status;
    s32 len;

    func_00403308(out, 0, 26);
    status = func_0040CD40(in);
    if (status != 0) return status;

    out[0] = in->year / 1000 + '0';
    out[1] = in->year % 1000 / 100 + '0';
    out[2] = in->year % 100 / 10 + '0';
    out[3] = in->year % 10 + '0';
    out[4] = in->month / 10 + '0';
    out[5] = in->month % 10 + '0';
    out[6] = in->day / 10 + '0';
    out[7] = in->day % 10 + '0';
    out[8] = in->hour / 10 + '0';
    out[9] = in->hour % 10 + '0';
    out[10] = in->minute / 10 + '0';
    out[11] = in->minute % 10 + '0';
    out[12] = in->second / 10 + '0';
    out[13] = in->second % 10 + '0';
    len = 14;
    if (in->micro != 0) {
        out[14] = '.';
        out[15] = in->micro / 100000 + '0';
        out[16] = in->micro % 100000 / 10000 + '0';
        out[17] = in->micro % 10000 / 1000 + '0';
        out[18] = in->micro % 1000 / 100 + '0';
        out[19] = in->micro % 100 / 10 + '0';
        out[20] = in->micro % 10 + '0';
        len = 21;
        while (out[len - 1] == '0') {
            len--;
        }
    }
    out[len++] = 'Z';
    *outLen = len;
    return 0;
}
