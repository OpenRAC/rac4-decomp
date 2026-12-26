/* cflags: @ee296 -O2 -G0 -falign-loops=1 */
#include "common.h"
#include "names/net.h"

extern void ui_form_field_free(void *);
/* Initializes each record. */
void ui_form_fields_free(u8 *p)
{
 s32 i; for(i=4;i>=0;i--,p+=8) ui_form_field_free(p);
}
