/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_object_context[];
extern u32 net_class_field_count[];
extern s32 *net_class_field_indices_short[];
extern char *libc_strncpy(char *, char *, s32);
extern s32 dme_heap_free(s32*);
extern void net_class_flatten_fields(u8 *arg0, u8 *arg1, s32 arg2);

/* Finishes the class being built: stores its size and name, copies in the pending fields
   (expanding embedded classes), returns the class index through `arg0` and frees the pending
   list. */
s32 net_class_end(u32 *out_class, char *class_name, s32 size) {
    u32 element;
    u32 i;
    u32 temp_a2;
    u32 idx;
    u32 temp_a3;
    u8 *field;
    u8 *object_class;

    i = 0;
    if (out_class == NULL) {
        return 0x17;
    }
    if (class_name == NULL) {
        return 0x17;
    }
    if (size <= 0) {
        return 0x17;
    }
    {
        temp_a3 = *(u32 *)((u8 *)net_object_context[0] + 0x110);
        if (temp_a3 >= *(u32 *)((u8 *)net_object_context[0] + 0xF8)) {
            return 8;
        }
        {
            object_class = *(u8 **)((u8 *)net_object_context[0] + 0x16C) + temp_a3 * 0x30;
            if (object_class == NULL) {
                return 0xA;
            }
            {
                *(s32 *)object_class = size;
                *(u32 *)(object_class + 4) = 0;
                libc_strncpy(object_class + 8, class_name, 0x20);
                {
                    while (i < net_class_field_count[0]) {
                        temp_a2 = *(u32 *)(object_class + 4);
                        if (temp_a2 >= *(u32 *)((u8 *)net_object_context[0] + 0xFC)) {
                            return 8;
                        }
                        field = *(u8 **)((u8 *)net_object_context[0] + 0x168) + (net_class_field_indices_short[0][i] << 5);
                        if (field != NULL) {
                            if (*(s32 *)(field + 0xC) >= 0x10) {
                                element = 0;
                                if (*(s32 *)(field + 8) != 0) {
                                    do {
                                        element += 1;
                                        net_class_flatten_fields(object_class, *(u8 **)((u8 *)net_object_context[0] + 0x16C) + *(s32 *)(field + 0xC) * 0x30 - 0x300, *(s32 *)field);
                                    } while (element < (u32)*(s32 *)(field + 8));
                                }
                            } else {
                                ((s32 *)*(u8 **)(object_class + 0x2C))[temp_a2] = *(s32 *)field;
                                idx = *(u32 *)(object_class + 4);
                                *(u32 *)(object_class + 4) = idx + 1;
                                ((u8 **)*(u8 **)(object_class + 0x28))[idx] = field;
                            }
                        }
                        i += 1;
                    }
                }
                *out_class = *(u32 *)((u8 *)net_object_context[0] + 0x110);
                *(u32 *)((u8 *)net_object_context[0] + 0x110) += 1;
                dme_heap_free((s32 *)net_class_field_indices_short);
                return 0;
            }
        }
    }
}
