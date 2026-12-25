/* cflags: -mno-split-addresses */
#include "net_allocator.h"
#include "names/net.h"

s32 web_get_heap();
s32 func_01EF3CF0();

/* Runs the base widget cleanup and frees the widget to the default heap. */
void func_01EF3748(void *widget) {
    func_01EF3CF0();
    func_01EF0550(web_get_heap(), (s32)widget);
}
