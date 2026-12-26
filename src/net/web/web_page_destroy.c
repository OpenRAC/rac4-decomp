/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/net.h"
typedef struct Node Node;
typedef struct WebPageEntryVtable {
    char pad[8];
    void (*destroy)(Node *, s32);
} WebPageEntryVtable;

struct Node {
    char pad[0x264];
    WebPageEntryVtable *vtbl;
};

extern void web_page_shutdown(void *arg0);
extern void timer_delete(s32 arg0, s32 arg1);
extern void http_memory_sink_destruct(void **arg0, s32 arg1);
extern s32 web_page_heap_free(s32 arg0);

/* Destroys the three arrays of entries from the end, and frees the object when asked. */
void web_page_destroy(char *page, s32 flags) {
    char *base = page;
    char *s2;
    char *s0, *second;

    s2 = base + 0x3538;
    web_page_shutdown(base);
    http_memory_sink_destruct((void **)(base + 0x5B24), 2);
    timer_delete((s32)base + 0x5AFC, 2);

    if (s2 != (char *)0) {
        s0 = base + 0x3A08;
        if (s2 != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->destroy((Node *)s0, 2);
            } while (s2 != s0);
        }
    }

    second = base + 0x1A9C;
    if (second != (char *)0) {
        s0 = base + 0x3514;
        if (second != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->destroy((Node *)s0, 2);
            } while (second != s0);
        }
    }

    if (base != (char *)0) {
        s0 = base + 0x1A78;
        if (base != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->destroy((Node *)s0, 2);
            } while (base != s0);
        }
    }

    if ((flags & 1) != 0) {
        web_page_heap_free((s32)base);
    }
}
