/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 *out_document; s32 f4; s32 f8; } XmlTreeBuilder;
extern void *xml_pool_create(s32);
extern XmlTreeBuilder *xml_pool_alloc(void *, s32);
extern void xml_dom_element(void);
extern void xml_dom_text(void);
extern void xml_dom_free(void);
extern void *xml_parser_create(void *, XmlTreeBuilder *, void *, void *, void *);
/* Creates an XML parser that builds a tree into *out; returns it, or null if out of memory. */
void *xml_dom_parser_create(s32 *out) {
    void *pool;
    XmlTreeBuilder *builder;
    *out = 0;
    pool = xml_pool_create(0x100);
    if (pool == 0) {
        return 0;
    }
    builder = xml_pool_alloc(pool, sizeof(XmlTreeBuilder));
    builder->out_document = out;
    builder->f8 = 0x1000;
    builder->f4 = 0;
    return xml_parser_create(pool, builder, xml_dom_element, xml_dom_text, xml_dom_free);
}
