/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct XmlDomBuilder XmlDomBuilder;
struct XmlDomBuilder {
    char _p0[0x4];
    s32 f4;
};

void xml_node_free(void **);

/* Frees the builder's current tree and clears the pointer. */
void xml_dom_free(XmlDomBuilder *builder) {
    s32 temp_v0;

    temp_v0 = builder->f4;
    if (temp_v0 != 0) {
        xml_node_free((void **)temp_v0);
    }
    builder->f4 = 0;
}
