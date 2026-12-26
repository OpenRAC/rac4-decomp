/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0x63E4];
    void *checkboxes[64];
} FormTag;
extern void assert_fail(void *, s32);
extern void checkbox_input_tag_toggle(void *);
extern char str_form_tag_cpp[];
/* Looks for a checkbox in the form's list and toggles it. */
void form_tag_toggle_checkbox(FormTag *form, void *checkbox) {
    s32 i;
    for (i = 0; i < 64; i++) {
        void *entry = form->checkboxes[i];
        if (entry == NULL) {
            assert_fail(str_form_tag_cpp, 0x1A4);
        }
        if (entry == checkbox) {
            checkbox_input_tag_toggle(entry);
            return;
        }
    }
}
