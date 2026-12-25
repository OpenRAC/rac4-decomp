/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct {
    char _p0[0x63E4];
    void *f63E4[64];
} Type1;
extern void assert_fail(void *, s32);
extern void checkbox_input_tag_toggle(void *);
extern char D_0019D9E8[];
/* Looks for a checkbox in the form's list and toggles it. */
void form_tag_toggle_checkbox(Type1 *form, void *checkbox) {
    s32 i;
    for (i = 0; i < 64; i++) {
        void *entry = form->f63E4[i];
        if (entry == NULL) {
            assert_fail(D_0019D9E8, 0x1A4);
        }
        if (entry == checkbox) {
            checkbox_input_tag_toggle(entry);
            return;
        }
    }
}
