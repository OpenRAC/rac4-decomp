/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    u8 **items;
} PointerStack;

extern s32 x509_get_subject_name(u8 *a0);
extern s32 x509_name_cmp(s32 a0, s32 a1);

/* Returns the first item of the stack whose name equals the given name, or null. */
u8 *stack_find_by_name(PointerStack *stack, s32 name) {
    s32 i;
    u8 *item;

    for (i = 0; i < stack->count; i++) {
        item = stack->items[i];
        if (x509_name_cmp(x509_get_subject_name(item), name) == 0) {
            return item;
        }
    }
    return 0;
}
