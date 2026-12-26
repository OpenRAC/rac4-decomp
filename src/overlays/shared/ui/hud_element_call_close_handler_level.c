#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 D_0030CBC0[];
extern u8 gui_slot_type_handlers[];

typedef struct {
    u8 pad0[0xC];
    void (*handler)(s32);
} SlotType;

/* If slot `index` of D_0030CBC0 (0x3C bytes each) is in use, calls the handler at +0xC of its
   type's entry in `gui_slot_type_handlers`, when there is one, with the index. */
void hud_element_call_close_handler_level(s32 index) {
    s32 offset;
    u8 *ptr;
    s32 type_index;
    SlotType *entry;
    void (*handler)(s32);

    offset = index * 0x3C;
    ptr = D_0030CBC0 + offset;

    if (*ptr != 0) {
        type_index = *(s32 *)(ptr + 4);
        entry = (SlotType *)(gui_slot_type_handlers + (type_index << 4));
        handler = entry->handler;
        if (handler != NULL) {
            handler(index);
        }
    }
}
