/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
extern void web_response_handler_construct(void **a0);
extern char D_00170ED0[];

// Calls `web_response_handler_construct` on a0, then stores the address of D_00170ED0 through a0.
void svml_page_handler_construct(void **a0) {
    web_response_handler_construct(a0);
    *a0 = &D_00170ED0;
}
