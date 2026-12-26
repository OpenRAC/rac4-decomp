/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 xml_node_type(void *arg0);
extern s32 xml_node_name(void *arg0);
extern void assert_fail(const char *, s32);
extern s32 ui_form_handler_file_name[];
extern s32 str_create_game[];
extern s32 str_game_player[];

/* Returns 1 when the XML element `node` has one of the two tag names this handler takes, else 0. */
s32 ui_form_handler_accepts(s32 arg0, void *node)
{
    s32 accepted;

    if (xml_node_type(node) != 1) {
        assert_fail((char *)ui_form_handler_file_name, 0x2F);
    }
    accepted = 0;
    if (libc_strcmp((void *)xml_node_name(node), (u8 *)str_create_game) == 0
        || libc_strcmp((void *)xml_node_name(node), (u8 *)str_game_player) == 0) {
        accepted = 1;
    }
    return accepted;
}
