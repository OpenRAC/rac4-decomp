/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/level_00.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x58];
    void *f58;
};

s32 func_L00_00710750();
s32 func_L00_00710D30(void *, s32);
extern s32 mp_label_vtable[];

/* Constructs a base widget, switches it to the label vtable and initializes it; returns the
   label. */
void *func_L00_00710CB8(Type1 *label, s32 desc) {
    func_L00_00710750(label);
    label->f58 = mp_label_vtable;
    func_L00_00710D30(label, desc);
    return label;
}
