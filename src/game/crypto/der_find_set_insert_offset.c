/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"
typedef struct {
    const u8 *bytes;
    u32 length;
} MenuRecordPayload;
s32 ber_read_header(u32 *size, s32 *tag, s32 *tagEnd, MenuRecordPayload *payload, const u8 *record, u32 remaining);
extern s32 mem_compare_checked(s32, s32, s32);

/* Scans the encoded elements in elements for the first one that sorts after the element a and stores
   that offset in *insert_offset, or elements_size when none does; probably keeps a DER SET OF in order. */
s32 der_find_set_insert_offset(s32 *insert_offset, u8 *element, u32 element_size, u8 *elements, u32 elements_size)
{
    MenuRecordPayload payload;
    u32 size;
    s32 tag, tagEnd;
    u32 offset = 0;
    while (offset < elements_size) {
        u8 *record = elements + offset;
        s32 status = ber_read_header(&size, &tag, &tagEnd, &payload, record, elements_size - offset);
        if (status != 0) {
            return status;
        }
        status = mem_compare_checked((s32)element, (s32)record, element_size < size ? element_size : size);
        if (status < 0 || (status == 0 && element_size < size)) {
            *insert_offset = offset;
            return 0;
        }
        offset += size;
    }
    *insert_offset = elements_size;
    return 0;
}
