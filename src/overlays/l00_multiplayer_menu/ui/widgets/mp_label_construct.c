/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MpLabel MpLabel;
struct MpLabel {
    char _p0[0x58];
    void *vtable;
};

s32 mp_widget_construct_base();
s32 mp_label_init(void *, s32);
extern s32 mp_label_vtable[];

/* Constructs a base widget, switches it to the label vtable and initializes it; returns the
   label. */
void *mp_label_construct(MpLabel *label, s32 desc) {
    mp_widget_construct_base(label);
    label->vtable = mp_label_vtable;
    mp_label_init(label, desc);
    return label;
}
