/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EF370C(s32);
extern void func_01EF6594(void *, s32, s32);
/* Factory creation: allocates a 0xBC-byte page settings widget, constructs it and stores it
   through the third argument. */
void func_01EF6A28(s32 a, s32 element, void **out_widget, s32 d, s32 context)
{
 void *widget=(void *)func_01EF370C(0xbc); func_01EF6594(widget,element,context); *out_widget=widget;
}
