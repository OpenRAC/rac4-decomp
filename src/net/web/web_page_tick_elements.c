/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *web_page_get_element(void *arg0, s32 arg1);
extern void assert_fail(const char *, s32);
extern u8 str_cpage_cpp[];

// Walks slots 0 to 0xFF of arg0; each slot that answers gets a second lookup and its vtable call (entry 0x14).
void web_page_tick_elements(void *arg0) {
    s32 i;
    void *temp_s0;

    for (i = 0; i < 0x100; i++) {
        if (web_page_get_element(arg0, i) == NULL) {
            break;
        }
        temp_s0 = web_page_get_element(arg0, i);
        if (temp_s0 == NULL) {
            assert_fail(str_cpage_cpp, 0x638);
        }
        (*(void (**)(void *, void *))(*(u8 **)((u8 *)temp_s0 + 0xB0) + 0x14))(temp_s0, arg0);
    }
}
