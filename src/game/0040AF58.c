/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef struct {
    const u8 *bytes;
    u32 length;
} MenuRecordPayload;
s32 func_0040D948(u32 *size, s32 *tag, s32 *tagEnd, MenuRecordPayload *payload, const u8 *record, u32 remaining);
extern s32 func_00403380(s32, s32, s32);

/* Scan records and report the offset at which a match or end is reached. */
s32 func_0040AF58(s32 *moved, u8 *a, u32 n, u8 *b, u32 m)
{
    MenuRecordPayload payload;
    u32 size;
    s32 tag, tagEnd;
    u32 offset = 0;
    while (offset < m) {
        u8 *record = b + offset;
        s32 status = func_0040D948(&size, &tag, &tagEnd, &payload, record, m - offset);
        if (status != 0) {
            return status;
        }
        status = func_00403380((s32)a, (s32)record, n < size ? n : size);
        if (status < 0 || (status == 0 && n < size)) {
            *moved = offset;
            return 0;
        }
        offset += size;
    }
    *moved = m;
    return 0;
}
