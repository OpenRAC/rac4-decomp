/* cflags: -msplit-addresses */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_vfprintf(void *, const char *, void *);
extern u8 *libc_impure_ptr[];
/* Formats arguments into the current global stream. */
s32 libc_printf(const char *fmt,...)
{
 u8 **slot=libc_impure_ptr; u8 *p=*slot; *(u8**)(*(u8**)(p+8)+0x54)=p; return libc_vfprintf(*(void**)(*slot+8),fmt,(u8*)__builtin_next_arg(fmt)-0x38);
}
