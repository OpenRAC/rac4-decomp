/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { void *pool; void *context; void *element_callback; void *text_callback; void *end_callback; char _p14[0x50]; } XmlParser;
extern XmlParser *xml_pool_alloc(void *, u32);
extern void *libc_memset(void *, s32, u32);
/* Allocates a cleared XML parser from the pool with a context pointer and the element, text and
   cleanup callbacks. */
XmlParser *xml_parser_create(void *pool, void *context, void *element_callback, void *text_callback, void *end_callback) {
    XmlParser *parser = xml_pool_alloc(pool, sizeof(XmlParser));
    if (parser == 0) {
        return 0;
    }
    libc_memset(parser, 0, sizeof(XmlParser));
    parser->pool = pool;
    parser->context = context;
    parser->element_callback = element_callback;
    parser->text_callback = text_callback;
    parser->end_callback = end_callback;
    return parser;
}
