/* cflags: -msplit-addresses */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 func_00122A28(void *, const char *, void *);
extern u8 *libc_impure_ptr[];
/* Formats arguments into the current global stream. */
s32 libc_printf(const char *fmt,...)
{
 u8 **slot=libc_impure_ptr; u8 *p=*slot; *(u8**)(*(u8**)(p+8)+0x54)=p; return func_00122A28(*(void**)(*slot+8),fmt,(u8*)__builtin_next_arg(fmt)-0x38);
}
