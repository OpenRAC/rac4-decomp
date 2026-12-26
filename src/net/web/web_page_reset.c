/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

extern void xml_node_free(void **p);
extern void web_page_notify_loaded(void *a0);
extern void web_page_set_state(s32, s32);
extern void *web_page_get_element(void *arg0, s32 arg1);
extern void web_manager_reset_plugins(void);
extern void timer_pause(void *a0);
extern void timer_reset(void *arg0);

/* Cancels what the page is loading and resets its history timer and refresh state; with `arg1` 0
   it also releases the transport and sets state 0. */
void web_page_reset(s32 page, s32 keep_transport) {
    void **temp_v0;
    s32 temp_v0_2;
    s32 temp_s0;

    if (keep_transport == 0) {
        if (*(s32 *)(page + 0x5B10) != 0) {
            temp_v0 = *(void ***)(page + 0x5B20);
            if (temp_v0 != NULL) {
                (*(void (**)(void **))(*(s32 *)temp_v0 + 0x18))(temp_v0);
                *(s32 *)(page + 0x5B20) = 0;
            }
            web_page_set_state(page, 0);
        }
    }
    if (web_page_get_element((void *)page, 0) != 0) {
        web_page_notify_loaded((void *)page);
    }
    temp_v0_2 = *(s32 *)(page + 0x3A34);
    if (temp_v0_2 != 0) {
        xml_node_free((void **)temp_v0_2);
        *(s32 *)(page + 0x3A34) = 0;
    }
    temp_s0 = page + 0x5AFC;
    *(s32 *)(page + 0x5B18) = 0;
    *(s32 *)(page + 0x5B1C) = 0;
    timer_reset((void *)temp_s0);
    timer_pause((void *)temp_s0);
    *(s32 *)(page + 0x5B0C) = 0;
    web_manager_reset_plugins();
}
