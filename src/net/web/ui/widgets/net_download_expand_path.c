/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void libc_strcat(u8 *, u8 *);
extern s32 libc_strlen(u8 *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void *web_copy_string(void *, const void *, s32);
extern s32 web_string_find_offset(void *, void *);
extern void assert_fail(const char *, s32);
extern u8 str_svdownload_manager_cpp[];
extern u8 str_ata[];
extern s8 net_download_progress_format[];

/* Copies the string `path` into `arg1`; a six-character marker in it is replaced by text
   formatted from the object's name at 0x8BD4 and `value`. Strings of 0x80 bytes or more assert. */
void net_download_expand_path(u8 *download, u8 *out_path, u8 *path, s32 arg3, s32 value) {
    u8 text[0x80];
    s32 marker_pos;
    s32 rest_pos;
    s32 path_length;

    if ((u32)libc_strlen(path) >= 0x80U) {
        assert_fail(str_svdownload_manager_cpp, 0x262);
    }
    marker_pos = web_string_find_offset(path, str_ata);
    rest_pos = marker_pos + 6;
    if (marker_pos <= 0) {
        web_copy_string(out_path, path, 0x80);
        return;
    }
    libc_memcpy(out_path, path, marker_pos);
    (out_path + marker_pos)[-1] = 0;
    libc_sprintf(text, net_download_progress_format, download + 0x8BD4, value);
    libc_strcat(out_path, text);
    path_length = libc_strlen(path);
    web_copy_string(text, path + rest_pos, path_length);
    libc_strcat(out_path, text);
}
