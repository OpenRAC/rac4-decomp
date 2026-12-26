/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_strlen(u8 *);
extern void assert_fail(char *arg0, s32 arg1);

extern s32 str_svbrowser_cpp[];

/* Copies a versioned record into the object: a string of up to 64 bytes (version 1 has a shorter
   field) and one more word, with assertions on bad data. */
void web_manager_copy_key(u8 *object, u8 *record) {
    s8 *base = (s8 *)object;
    s32 length = 0x40;
    s32 version = *(s32 *)record;
    s32 a;

    *(s32 *)(base + 0x2C) = version;
    if (version == 1) {
        length = 0x14;
    } else {
        assert_fail((char *)str_svbrowser_cpp, 0x106);
    }
    libc_memcpy((u8 *)(base + 0x30), record + 4, length);
    a = length + (s32)base;
    a = *(s8 *)(a + 0x30);
    if (a != 0) {
        assert_fail((char *)str_svbrowser_cpp, 0x10C);
    }
    if ((u32)libc_strlen((u8 *)(base + 0x30)) >= 0x41) {
        assert_fail((char *)str_svbrowser_cpp, 0x10D);
    }
    *(s32 *)(base + 0x74) = *(s32 *)(record + 0x48);
}
