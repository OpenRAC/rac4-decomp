/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

typedef struct { char pad[0xa4]; void *fa4; void *fa8; } WebManager;
extern void web_page_step_load(void *);
/* Process both stored objects. */
void web_manager_step_page_loads(WebManager *p)
{
    web_page_step_load(p->fa4);
    web_page_step_load(p->fa8);
}
