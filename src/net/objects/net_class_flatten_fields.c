/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 *net_object_context;

/* Appends the fields of class `src_class` to class `dest_class` with their offsets shifted by `base_offset`; a
   field of type 0x10 or above stands for an embedded class and is expanded once per element. */
void net_class_flatten_fields(u8 *dest_class, u8 *src_class, s32 base_offset) {
    s32 i;
    s32 s2;
    s32 idx;
    u8 *field;

    if (dest_class != NULL) {
        if (src_class != NULL) {
            i = 0;
            if (*(s32 *)(src_class + 4) > 0) {
                do {
                    field = ((u8 **)*(u8 **)(src_class + 0x28))[i];
                    if (*(s32 *)(field + 0xC) >= 0x10) {
                        if (*(u32 *)(dest_class + 4) >= *(u32 *)(net_object_context + 0xFC)) {
                            return;
                        }
                        s2 = 0;
                        if (*(s32 *)(field + 8) > 0) {
                            do {
                                s2 += 1;
                                net_class_flatten_fields(dest_class, *(u8 **)(net_object_context + 0x16C) + *(s32 *)(field + 0xC) * 0x30 - 0x300, base_offset + *(s32 *)(field + 0));
                            } while (s2 < *(s32 *)(field + 8));
                        }
                    } else {
                        ((s32 *)*(u8 **)(dest_class + 0x2C))[*(s32 *)(dest_class + 4)] = base_offset + *(s32 *)(field + 0);
                        idx = *(s32 *)(dest_class + 4);
                        *(s32 *)(dest_class + 4) = idx + 1;
                        ((u8 **)*(u8 **)(dest_class + 0x28))[idx] = field;
                    }
                    i += 1;
                } while (i < *(s32 *)(src_class + 4));
            }
        }
    }
}
