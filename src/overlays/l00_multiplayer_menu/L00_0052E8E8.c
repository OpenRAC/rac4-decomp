/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "menu_entry_array.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004F1BB8.c, PAL's func_L39_004F2AD0 and PAL's func_L39_004F2AE8. */
typedef struct {
    s32 flags;
    MenuEntryArray *array;
} MenuCertificateExtensions;

void *func_L00_0052E8E8(const MenuCertificateExtensions *extensions, s32 index)
{
    if (extensions == NULL || index >= extensions->array->count || index < 0) {
        return NULL;
    }
    return extensions->array->entries[index];
}
