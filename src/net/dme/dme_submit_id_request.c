/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Session Session;
typedef struct {
    Session *session;
    u32 index, key, status;
    void *context;
} Event;
struct Session {
    u8 pad00[0x474];
    void *handle;
    u8 pad478[32];
    void (*notify)(Event *);
    void *context;
    s32 active;
};
typedef struct {
    u8 pad00[0x7C];
    s32 (*single)(void *, u32, u16, u32, u16);
    s32 (*multiple)(void *, u32, u8, u8 *, u32, u16 *, u32, u16);
} Transport;
extern Transport *net_transport_api;
extern void *libc_memset(void *, s32, u32);
extern s32 dme_resolve_id_request(Session *, u32, u16 *, u8 *, u32, u32, u16 *, u32 *, s32 *, u32);

/* Submit a prepared membership change and notify the owner for each selected bit. */
void dme_submit_id_request(Session *session, u32 index, u8 *mask, u32 size, u32 base, u32 mode, u32 flags)
{
    struct {
        u16 keys[1016];
        u16 key;
    } selected;
    Event event;
    u16 initialKey = 0xFFFF;
    s32 operation;
    u16 *keys = selected.keys;
    u32 count = 0;
    u32 i, bit, next;
    s32 status;

    operation = mode;
    selected.key = initialKey;
    if (!session->active)
        return;
    libc_memset(keys, 0, sizeof(selected.keys));
    status = dme_resolve_id_request(session, index, &selected.key, mask, size, base, keys, &count, &operation, flags);
    if (status)
        return;
    if (mode >= 1 && mode <= 3) {
        status = net_transport_api->single(session->handle, index, selected.key, operation, flags);
        if (status)
            return;
    } else {
        status = net_transport_api->multiple(session->handle, base, size, mask, operation,
                                          keys, count, flags);
        if (status)
            return;
    }
    if (!session->notify || !session)
        return;
    libc_memset(&event, 0, sizeof(event));
    event.context = session->context;
    if (operation == 7 || operation == 8 || operation == 10 || operation == 9) {
        event.session = session;
        event.index = index;
        event.key = selected.key;
        session->notify(&event);
    } else {
        next = 0;
        if (count == 1)
            selected.key = selected.keys[0];
        for (i = 0; i < size; ++i) {
            for (bit = 0; bit < 8; ++bit) {
                u8 flag = 1U << bit;
                if (flag & mask[i]) {
                    u32 entry = (i * 8 + bit) + base;
                    if (count > 1)
                        selected.key = selected.keys[next];
                    event.session = session;
                    event.index = entry;
                    event.key = selected.key;
                    session->notify(&event);
                    ++next;
                }
            }
        }
    }
}
