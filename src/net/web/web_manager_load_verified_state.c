/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 web_manager[];
extern char str_svbrowser_cpp[];
extern s32 libc_strncmp(char *, char *, s32);
extern void web_page_restore_saved_location(s32, void *);
extern void web_page_set_state(s32, s32);
extern void web_manager_checksum_saved_state(s32 unused, s32 arg1, s32 arg2, s32 arg3);
extern void ui_string_table_add_from_text(s32, void *, s32);
extern void *urischeme_mgr_get_instance(void);
extern s32 urischeme_mgr_restore_cookies(void *e, void *arg);
extern void assert_fail(char *arg0, s32 arg1);

/* Checks a name against the entry, then resets and registers it. */
s32 web_manager_load_verified_state(u8 *a0, u8 *a1)
{
    char name[0x21];

    if (!*(s32 *)(a0 + 0xA4)) assert_fail(str_svbrowser_cpp, 0x3E8);
    web_page_set_state(*(s32 *)(a0 + 0xA4), 1);
    if (!web_manager[0]) assert_fail(str_svbrowser_cpp, 0x3EE);
    web_manager_checksum_saved_state((s32)a0, (s32)a1, (s32)name, 0x21);
    if (libc_strncmp(name, (char *)(a1 + 0x1B78), 0x21)) return 0;
    ui_string_table_add_from_text(*(s32 *)(a0 + 0x30C4), a1 + 0x384, 0x1000);
    web_page_restore_saved_location(*(s32 *)(a0 + 0xA4), a1);
    urischeme_mgr_restore_cookies(urischeme_mgr_get_instance(), a1);
    *(s32 *)(a1 + 0x1384) = 0;
    return 1;
}
