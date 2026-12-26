/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"
extern void func_01F07D54(void **a0);
extern u8 xml_message_handler_vtable[];

// Calls func_01F07D54 with the pointer, then stores the address of `xml_message_handler_vtable` through it.
void func_01F07F20(void **a0) {
    func_01F07D54(a0);
    *a0 = xml_message_handler_vtable;
}
