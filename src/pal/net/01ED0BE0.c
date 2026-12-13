/* cflags: @ee296 -O2 -G0 */
#include "pal/net_room.h"

u16 *func_01ED0BE0__pal(void *session, u32 index)
{
    NetRoom *room = func_01ED2458(session);

    if (room == NULL) {
        return (u16 *)room;
    }
    if (room->id == 255 || index >= room->count || room->keys == NULL) {
        return NULL;
    }
    return room->keys + index * room->stride;
}
