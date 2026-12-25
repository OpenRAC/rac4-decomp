/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { void *f0; void *f4; void *f8; void *fC; void *f10; char _p14[0x50]; } Ctx;
extern Ctx *xml_pool_alloc(void *, u32);
extern void *libc_memset(void *, s32, u32);
/* Allocates a cleared XML parser from the pool with a context pointer and the element, text and
   cleanup callbacks. */
Ctx *xml_parser_create(void *pool, void *context, void *element_callback, void *text_callback, void *end_callback) {
    Ctx *parser = xml_pool_alloc(pool, sizeof(Ctx));
    if (parser == 0) {
        return 0;
    }
    libc_memset(parser, 0, sizeof(Ctx));
    parser->f0 = pool;
    parser->f4 = context;
    parser->f8 = element_callback;
    parser->fC = text_callback;
    parser->f10 = end_callback;
    return parser;
}
