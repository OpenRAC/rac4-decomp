/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void *urischeme_mgr_get_instance(void);
extern s32 urischeme_mgr_restore_cookies(void *arg0, void *arg1);

typedef struct Blk { u8 b[0x80]; } Blk;

/* Restores the cookies and copies the saved path and port into the page; returns 1. */
s32 web_page_restore_saved_location(u8 *arg0, u8 *arg1) {
    urischeme_mgr_restore_cookies(urischeme_mgr_get_instance(), arg1);
    *(Blk *)(arg0 + 0x3A56) = *(Blk *)(arg1 + 0x100);
    *(u16 *)(arg0 + 0x3A54) = *(u16 *)(arg1 + 0x380);
    return 1;
}
