/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void web_set_error(s32 arg0);
extern void assert_fail(const char *, s32);
extern s32 str_svo_dbg_cpp;
extern s32 str_sv_library_version_is_header_version;
extern s32 web_library_version_string;

/* Runs the buffer-filling step on arg0 with the two checks, then returns the shared record at `web_library_version_string`. */
void *web_library_check_version(s32 arg0) {
    s8 buf[0xC0];
    u8 *rec;

    if (arg0 == 0) {
        web_set_error(0x23);
        assert_fail((const char *)&str_svo_dbg_cpp, 0x69);
    }
    rec = (u8 *)&web_library_version_string;
    if (libc_sprintf(buf, (s8 *)&str_sv_library_version_is_header_version, (s8 *)rec, arg0) >= 0xB1) {
        assert_fail((const char *)&str_svo_dbg_cpp, 0x73);
    }
    if (libc_strcmp((void *)arg0, rec) != 0) {
        web_set_error(0x23);
        assert_fail((const char *)&str_svo_dbg_cpp, 0x78);
    }
    return rec;
}
