/* cflags: @ee296 -O2 -G0 */
/* NTSC-U port of OpenRAC's PAL room channel-ID table lookup. */
#include "common.h"

typedef struct {
    u32 lookupCount;
    s32 active;
    u8 pad08[8];
    u32 count;
    u32 stride;
    u8 pad18[0x30];
    s32 (*notify)(void *);
    void *f4C;
    u8 pad50[0x28];
    u8 id;
    u8 pad79[0x0F];
    u16 *channelIds;
    u16 *lookup;
    u8 *slots;
} NetRoom;

extern NetRoom *func_01ED2458(void *);

u16 *func_01ED0BE0(void *session, u32 index)
{
    NetRoom *room = func_01ED2458(session);

    if (room == NULL) {
        return (u16 *)room;
    }
    if (room->id == 255 || index >= room->count || room->channelIds == NULL) {
        return NULL;
    }
    return room->channelIds + index * room->stride;
}
