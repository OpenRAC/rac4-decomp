/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern const char str_svdownload_manager_cpp[];

/* Begins receiving a response: stores its status `status` and total size `total_size`, and empties both
   buffers. Returns 1; a zero size asserts. */
s32 net_download_begin(u8 *download, s32 a1, s32 a2, s32 status, s32 total_size) {
    s32 *second_buffer = (s32 *)(download + 0x8BA8);
    s32 *first_buffer = (s32 *)(download + 0x8B90);

    *(s32 *)(download + 0x8B84) = status;
    *(s32 *)(download + 0x8B8C) = 0;
    *(s32 *)(download + 0x8B88) = total_size;

    first_buffer[1] = 0;
    first_buffer[3] = 0;
    first_buffer[4] = 0;
    first_buffer[5] = -1;

    second_buffer[1] = 0;
    second_buffer[3] = 0;
    second_buffer[4] = 0;
    second_buffer[5] = -1;

    if (total_size == 0) {
        assert_fail(str_svdownload_manager_cpp, 0x309);
    }
    return 1;
}
