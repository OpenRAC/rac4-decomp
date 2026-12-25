/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 pad00[0x28];
    void *value;
} LookupValue;

typedef struct {
    u8 pad00[8];
    LookupValue *link;
} LookupEntry;

extern void *xml_node_find_child(void **object, const u8 *name);

/* Returns the text value of the first child of the named child element, or null. */
void *xml_node_child_text(void **element, const u8 *name)
{
    LookupEntry *child = xml_node_find_child(element, name);
    LookupValue *link;

    if (child == NULL) {
        return child;
    }
    link = child->link;
    if (link == NULL) {
        return link;
    }
    return link->value;
}
