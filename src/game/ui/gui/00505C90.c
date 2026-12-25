#include "common.h"
#include "names/game.h"

extern s32 gui_page_queue_screen(void *arg0, s32 arg1);
extern void *func_005010E0();
extern s32 D_222038_[];

/* Queues the object in one of the 16 pending slots of the current page (`gui_page_queue_screen`). Returns
   the slot, or -1 when there is no page or it was not added. */
s32 func_00505C90(s32 item) {
    u8 *manager;
    u8 *data;
    s32 page;
    s32 slot;

    slot = -1;
    if (D_222038_[1] != 0) {
        manager = (u8 *)D_222038_;
    } else {
        manager = func_005010E0();
    }
    data = *(u8 **)(manager + 4);
    page = 0;
    if (data != NULL) {
        page = *(s32 *)(data + (*(s32 *)(data + 0x14) << 2));
    }
    if (page != 0) {
        slot = gui_page_queue_screen((void *)page, item);
    }
    return slot;
}
