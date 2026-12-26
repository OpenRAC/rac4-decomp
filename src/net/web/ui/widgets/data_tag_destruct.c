/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct DataTag DataTag;
struct DataTag {
    char _p0[0xB0];
    void *vtable;
};

void ui_widget_delete(void *);
extern s32 ui_widget_base_vtable[];

/* Destructor: restores the base virtual table and frees the object when bit 0 of flag is set. */
void data_tag_destruct(DataTag *self, s32 flag) {
    s32 temp_a1;

    temp_a1 = flag & 1;
    self->vtable = ui_widget_base_vtable;
    if (temp_a1 != 0) {
        ui_widget_delete(self);
    }
}
