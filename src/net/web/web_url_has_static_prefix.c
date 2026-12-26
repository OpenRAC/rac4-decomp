/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern char *libc_strstr(char *searchee, char *lookfor);
extern void assert_fail(const char *, s32);
extern u8 str_cpage_cpp[];
extern char web_url_prefix_marker[];
extern char str_static[];

typedef struct {
    u8 b[15];
} Type15;

/* Copies the 15-byte record at arg1 into a local buffer and runs the callee on it. */
s32 web_url_has_static_prefix(s32 arg0, char *arg1) {
    char buf[16];
    char *end;
    s32 len;
    s32 ret;

    ret = 0;
    end = libc_strstr(arg1, web_url_prefix_marker);
    if (end != 0) {
        len = end - arg1;
        if (len >= 0xF) {
            assert_fail(str_cpage_cpp, 0x777);
        }
        *(Type15 *)buf = *(Type15 *)arg1;
        buf[len] = 0;
        ret = libc_strcmp(buf, str_static) == 0;
    }
    return ret;
}
