/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern void crypto_attr_free(u8 *);

/* Frees every attribute in the list, its pointer arrays and, if heap owned, the list itself. */
void crypto_attrs_free(u8 *attrs) {
    s32 i;
    void *block;

    for (i = 0; i < *(s32 *)(attrs + 4); i++)
        crypto_attr_free(*(u8 **)(*(s32 *)(attrs + 0xC) + i * 4));

    block = *(void **)(attrs + 0xC);
    if (block != NULL) {
        func_004FAD28(block);
        *(s32 *)(attrs + 0xC) = 0;
    }
    block = *(void **)(attrs + 0x10);
    if (block != NULL) {
        func_004FAD28(block);
    }
    if (*(s32 *)(attrs + 0x14) & 1) {
        func_004FAD28(attrs);
    }
}
