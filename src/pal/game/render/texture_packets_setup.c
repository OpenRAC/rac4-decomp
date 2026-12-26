/* Reference: OpenRAC/rac3-decomp@cd0e7c20fd8a93116566ba2e024fa2f3536bd30c
 * src/frontbin/397D48.c func_00399810.
 * Independently reconstructed from RAC4 PAL retail. */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 *data;
    s32 packed_count;
    s32 reserved[2];
} Group;
extern void texture_packet_set(void *, const void *, s32, s32, s32, s32, s32);
extern void texture_packet_set_streamed(void *, s32, s32, s32, s32, s32);
/* Fills in the texture register packets of `count` groups, remapping each entry's texture index
   through `mapping`. Without a texture table, the streamed texture words are used. */
void texture_packets_setup(Group *groups, const u8 *textures, const u8 *mapping, s32 count)
{
    s32 i, j, group_count, offset, index;
    s32 *entry;
    Group *group = groups;
    Group *next;
    for (i = 0; i < count; i++) {
        next = group + 1;
        group_count = group->packed_count >> 16;
        offset = group->packed_count & 0xFFFF;
        group->packed_count = offset;
        entry = (s32 *)((u32)group->data + (u32)((offset - group_count) * 16));
        for (j = 0; j < group_count; j += 4) {
            index = entry[8];
            if (index >= 0)
                index = mapping[index];
            if (textures) {
                texture_packet_set(entry, (const void *)((u32)textures + (u32)(index * 16)),
                              entry[0], entry[1], entry[4], entry[5], index);
            } else {
                texture_packet_set_streamed(entry, entry[0], entry[1], entry[4], entry[5], index);
            }
            entry += 16;
        }
        group = next;
    }
}
