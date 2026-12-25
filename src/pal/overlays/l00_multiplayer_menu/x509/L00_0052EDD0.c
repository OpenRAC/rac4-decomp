/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "menu_entry_array.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004F1BB8.c, func_L39_004F2AD0 and func_L39_004F2AE8. */
typedef struct {
    s32 flags;
    MenuEntryArray *entries;
} X509NameView;

s32 func_L00_0052EDD0(const X509NameView *extensions)
{
    if (extensions == NULL) {
        return 0;
    }
    return extensions->entries->count;
}

/* Returns entry `index` of the object's entry stack, or null when the object is null or the
   index is out of range. */
void *func_L00_0052EDE8(const X509NameView *x509_name, s32 index)
{
    if (x509_name == NULL || index >= x509_name->entries->count || index < 0) {
        return NULL;
    }
    return x509_name->entries->entries[index];
}
