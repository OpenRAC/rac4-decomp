/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 xml_node_attribute(s32,void *);
/* Stores a successful helper result. */
s32 ui_read_string_attribute(s32 a,void *b,void *out)
{
 s32 x=xml_node_attribute(a,b); if(x){*(s32 *)out=x; return 1;} return x;
}
