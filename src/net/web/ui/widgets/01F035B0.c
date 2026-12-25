/* cflags: -Os -mno-split-addresses -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"

extern void func_01EF382C(void *,s32,s32);
extern void *web_copy_string(void *,const void *,s32);
extern s32 xml_node_attribute(s32, void *);
extern char D_00170A98[],D_0019DF20[],D_0019DF18[];
/* Initializes a record and looks up a named value. */
void func_01F035B0(u8 *p,s32 a,s32 b)
{
 func_01EF382C(p,a,b); *(void**)(p+0xb0)=D_00170A98; web_copy_string(p+0x38,D_0019DF20,0x40); *(void**)(p+0xa0)=(void *)xml_node_attribute(*(s32 *)p,D_0019DF18);
}
