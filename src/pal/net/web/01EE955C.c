/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void libc_strcat(void *, void *);
extern void libc_strcpy(void *, void *);
extern void assert_fail(char *, s32);
extern char str_cpage_cpp_pal[];
extern s8 str_bst_error[];
extern s8 str_bst_idle[];
extern s8 str_bst_dl_page[];
extern s8 str_bst_create_page[];
extern s8 str_bst_ani_out[];
extern s8 str_bst_ani_in[];
extern s8 str_bst_submit[];
extern s8 str_bst_submit_fail[];
extern s8 str_bst_dl_obj_while_ani_in[];
extern s8 str_bst_dl_obj_then_ani_in[];
extern s8 str_bst_dl_obj_then_ani_out[];
extern s8 str_bst_dl_obj[];
extern s8 str_bst_shutting_down[];
extern s8 web_state_change_arrow[];

/* Builds "OLD --> NEW" from the names of the current state at 0x5B10 and of arg1, then stores arg1 as the state. */
void func_01EE955C__pal(u8 *arg0, s32 arg1) {
    u8 line[0x80];
    s8 from[0x40];
    s8 to[0x40];

    libc_memset(line, 0, 0x78);
    switch (*(s32 *)(arg0 + 0x5B10)) {
    case -1:
        libc_sprintf(from, str_bst_error);
        break;
    case 0:
        libc_sprintf(from, str_bst_idle);
        break;
    case 1:
        libc_sprintf(from, str_bst_dl_page);
        break;
    case 11:
        libc_sprintf(from, str_bst_create_page);
        break;
    case 2:
        libc_sprintf(from, str_bst_ani_out);
        break;
    case 3:
        libc_sprintf(from, str_bst_ani_in);
        break;
    case 4:
        libc_sprintf(from, str_bst_submit);
        break;
    case 5:
        libc_sprintf(from, str_bst_submit_fail);
        break;
    case 6:
        libc_sprintf(from, str_bst_dl_obj_while_ani_in);
        break;
    case 8:
        libc_sprintf(from, str_bst_dl_obj_then_ani_in);
        break;
    case 9:
        libc_sprintf(from, str_bst_dl_obj_then_ani_out);
        break;
    case 10:
        libc_sprintf(from, str_bst_dl_obj);
        break;
    case 12:
        libc_sprintf(from, str_bst_shutting_down);
        break;
    default:
        assert_fail(str_cpage_cpp_pal, 0x9EC);
        break;
    }
    libc_strcpy(line, from);
    libc_strcat(line, web_state_change_arrow);
    switch (arg1) {
    case -1:
        libc_sprintf(to, str_bst_error);
        break;
    case 0:
        libc_sprintf(to, str_bst_idle);
        break;
    case 11:
        libc_sprintf(to, str_bst_create_page);
        break;
    case 1:
        libc_sprintf(to, str_bst_dl_page);
        break;
    case 2:
        libc_sprintf(to, str_bst_ani_out);
        break;
    case 3:
        libc_sprintf(to, str_bst_ani_in);
        break;
    case 4:
        libc_sprintf(to, str_bst_submit);
        break;
    case 5:
        libc_sprintf(to, str_bst_submit_fail);
        break;
    case 6:
        libc_sprintf(to, str_bst_dl_obj_while_ani_in);
        break;
    case 8:
        libc_sprintf(to, str_bst_dl_obj_then_ani_in);
        break;
    case 9:
        libc_sprintf(to, str_bst_dl_obj_then_ani_out);
        break;
    case 10:
        libc_sprintf(to, str_bst_dl_obj);
        break;
    case 12:
        libc_sprintf(to, str_bst_shutting_down);
        break;
    default:
        assert_fail(str_cpage_cpp_pal, 0xA1C);
        break;
    }
    libc_strcat(line, to);
    *(s32 *)(arg0 + 0x5B10) = arg1;
}
