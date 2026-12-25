/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_strcmp(void *, const u8 *);
extern s32 libc_strlen(u8 *);
extern s32 *xml_node_create(void *, s32);
extern s32 *xml_pool_alloc(s32, s32);

/* Finds the attribute with the given name, creating it if missing; stores a copy of the value,
   or unlinks the attribute when the value is null. */
s32 *xml_node_set_attribute(s32 *element, void *name, u8 *value) {
    s32 *attribute;
    s32 *p;
    s32 *temp_v0;
    s32 *temp_v1;
    s32 *temp_v1_2;
    s32 temp_s2;
    s32 pool;

    if (element == NULL) {
        return NULL;
    }
    attribute = (s32 *)element[4];
    while (attribute != NULL && libc_strcmp(name, (const u8 *)attribute[9]) != 0) {
        attribute = (s32 *)attribute[0];
    }
    if (attribute == NULL) {
        attribute = xml_node_create(name, element[8]);
        if (attribute == NULL) {
            return attribute;
        }
        attribute[6] = (s32)element;
        if (element[4] == 0) {
            element[4] = (s32)attribute;
        }
        temp_v0 = (s32 *)element[5];
        if (temp_v0 != NULL) {
            temp_v0[0] = (s32)attribute;
            attribute[1] = element[5];
        }
        element[5] = (s32)attribute;
    }
    if (value != NULL) {
        temp_s2 = libc_strlen(value);
        pool = element[8];
        attribute[7] = 2;
        p = xml_pool_alloc(pool, temp_s2 + 1);
        attribute[10] = (s32)p;
        if (p == NULL) {
            return p;
        }
        libc_memcpy((u8 *)p, value, temp_s2);
        *((u8 *)attribute[10] + temp_s2) = 0;
        attribute[11] = temp_s2;
    } else {
        temp_v1 = (s32 *)attribute[0];
        if (temp_v1 != NULL) {
            temp_v1[1] = attribute[1];
        }
        temp_v1_2 = (s32 *)attribute[1];
        if (temp_v1_2 != NULL) {
            temp_v1_2[0] = attribute[0];
        }
        if (element[4] == (s32)attribute) {
            element[4] = attribute[0];
        }
        if (element[5] == (s32)attribute) {
            element[5] = attribute[1];
        }
    }
    return attribute;
}
