/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 func_01EF072C();
extern void assert_fail(char *arg0, s32 arg1);
extern s32 http_memory_sink_file_name[];

/* Appends `length` received bytes at `data` to the download buffer, copying only if they are not
   already in place, and checks the capacity. */
void http_memory_sink_append(u8 *sink, s32 a1, s32 a2, u8 *data, s32 length) {
    if (*(s32 *)(sink + 8) == 0) {
        assert_fail((char *)http_memory_sink_file_name, 0xAD);
    }
    func_01EF072C(*(s32 *)(sink + 0x18));
    if (data != (u8 *)(*(s32 *)(sink + 8) + *(s32 *)(sink + 0x14))) {
        if (*(s32 *)(sink + 0x14) != 0) {
            assert_fail((char *)http_memory_sink_file_name, 0xC2);
        }
        libc_memcpy((u8 *)(*(s32 *)(sink + 8) + *(s32 *)(sink + 0x14)), data, length);
    }
    *(s32 *)(sink + 0x14) = *(s32 *)(sink + 0x14) + length;
    if ((u32)*(s32 *)(sink + 0xC) < (u32)*(s32 *)(sink + 0x14)) {
        assert_fail((char *)http_memory_sink_file_name, 0xC6);
    }
    func_01EF072C(*(s32 *)(sink + 0x18));
}
