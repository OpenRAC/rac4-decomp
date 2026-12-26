/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Group Group;
typedef struct {
    Group *group;
    u32 index, owner;
    s32 reserved;
    void *context;
} Event;

struct Group {
    u8 pad00[0x40C];
    void *table;
    u8 pad410[0x58];
    s32 mode;
    u8 pad46C[8];
    s32 handle;
    u8 pad478[0x20];
    void (*notify)(Event *);
    void *context;
    s32 active;
};

typedef struct {
    u8 pad00[0x84];
    s32 (*update)(s32, u16, u16, u8 *, u32, u32, s32);
} Operations;

extern Operations *net_transport_api;
extern s32 net_id_table_set(u32, u32, void *);
extern s32 net_id_table_set_masked(u8 *, u32, u32, u16 *, u32, void *);
extern void net_id_table_remove_id(u32, void *);
extern void *libc_memset(void *, s32, u32);

/* Update ownership for the selected entries and notify the group. */
void dme_apply_id_update(Group *group, u32 owner, u32 index, u8 *mask, u32 length, u32 base, u16 *owners, u32 count, u32 command)
{
    Event event;
    u32 pos, i, bit;
    u32 current;

    if (command < 7 || command > 15)
        return;
    if (group->active) {
        if (command == 7 || command == 8 || command == 10 || command == 9) {
            if (net_id_table_set(index, owner, group->table))
                return;
            if (group->mode == 2) {
                switch (command) {
                case 8:
                    if (net_transport_api->update(group->handle, owner, index, NULL, 0, 0, 1))
                        return;
                    break;
                case 10:
                    if (net_transport_api->update(group->handle, owner, index, NULL, 0, 0, 0))
                        return;
                    break;
                }
            }
        } else if (command == 11 || command == 12 || command == 14 || command == 13) {
            if (net_id_table_set_masked(mask, length, base, owners, count, group->table))
                return;
            if (group->mode == 2) {
                switch (command) {
                case 12:
                    if (net_transport_api->update(group->handle, owners[0], 0, mask, length, base, 1))
                        return;
                    break;
                case 14:
                    if (net_transport_api->update(group->handle, owners[0], 0, mask, length, base, 0))
                        return;
                    break;
                }
            }
        } else {
            net_id_table_remove_id(owner, group->table);
        }
    }
    if (!group->notify || command == 15 || !group)
        return;
    libc_memset(&event, 0, sizeof(event));
    event.context = group->context;
    if (command == 7 || command == 8 || command == 10 || command == 9) {
        event.owner = owner;
        event.index = index;
        event.group = group;
        group->notify(&event);
    } else {
        pos = 0;
        current = 0xFFFF;
        if (count == 1)
            current = owners[0];
        for (i = 0; i < length; i++) {
            for (bit = 0; bit < 8; bit++) {
                u8 flag = 1 << bit;
                if (flag & mask[i]) {
                    u32 offset = i * 8 + bit + base;
                    if (count > 1)
                        current = owners[pos];
                    event.index = offset;
                    event.group = group;
                    event.owner = current;
                    group->notify(&event);
                    pos++;
                }
            }
        }
    }
}
