/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

extern s32 func_004FAD28(void *);

/* Frees an attribute record's owned data (flag 2) and the record itself (flag 1). */
void crypto_attr_free(u8 *attr) {
    if (*(s32 *)(attr + 0x14) & 2) {
        void *p = *(void **)(attr + 0xC);
        if (p != NULL) {
            func_004FAD28(p);
        }
    }
    if (*(s32 *)(attr + 0x14) & 1) {
        func_004FAD28(attr);
    }
}
