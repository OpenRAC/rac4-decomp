#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 D_0030CBC0[];
extern u8 gui_slot_type_handlers[];

/* Dispatch based on array lookup and function pointer */
void hud_element_call_show_handler_level(s32 arg0) {
    void *ptr;
    void *ptr2;
    void (*func_ptr)(s32);
    s32 offset;
    u8 *table_entry;

    offset = arg0 * 0x3C;
    table_entry = D_0030CBC0 + offset;
    if (table_entry[0] != 0) {
        offset = *(s32 *)(table_entry + 0x4) * 0x10;
        ptr2 = gui_slot_type_handlers + offset;
        func_ptr = *(void (**)(s32))(ptr2 + 0x8);
        if (func_ptr != NULL) {
            func_ptr(arg0);
        }
    }
}
