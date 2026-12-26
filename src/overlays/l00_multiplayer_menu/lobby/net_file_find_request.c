#include "common.h"
#include "names/levels.h"

extern void net_file_parse_tag(s32 arg0, s32 arg1, s32 arg2);

/* Returns the file request at the index encoded in a tag string, or NULL when out of range; the
   index is also written out when the tag's serial number matches. */
void *net_file_find_request(void *pool, s32 tag, s32 *index_out) {
    s32 index;
    s32 serial;
    void *request;

    net_file_parse_tag(tag, (s32)&index, (s32)&serial);
    request = 0;
    if (index < *(s32 *)pool) {
        request = (void *)((u8 *)*(s32 *)((u8 *)pool + 4) + index * 0xD8);
    }
    if (request != 0) {
        if (serial == (s32)(*(u32 *)((u8 *)request + 4) >> 12)) {
            if (index_out != 0) {
                *index_out = index;
            }
        }
    }
    return request;
}
