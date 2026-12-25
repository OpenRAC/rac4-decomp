/* Not matching yet: SIZE ours 460 / disc 464 (tools/try_func.py func_01EC61F0 --diff). Not part of the build. */
/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 b[8];
} __attribute__((aligned(8))) NetAddr;

typedef struct {
    u32 handle;
    u8 pad04[0x9C];
    u8 *context;
    u8 padA4[4];
    void (*notify)(s32, s32, s32, s32);
    void (*joined)(u8 *, s32, NetAddr, s32);
    u8 padB0[8];
    void (*left)(s32 , s32, s32, s32, s32, s32, s32, s32, s32);
} EventSession;

typedef struct {
    u8 pad00[0x18];
    void (*join)(u32, s32, u8 *);
    u8 pad1C[0x50 - 0x1C];
    void (*connect)(u32, s32);
} NetHooks;

extern NetHooks *D_001681A0;
extern void func_01EA9850(u8 *, u16 *);
extern void func_01EA98C0(u8 *, u32 *);
extern void func_01EA8C68(NetAddr *, u8 *);
extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_01EC51F8(u32);

/* Reads a join packet (type 8 or 9), reports the peer to the registered hooks and callbacks. */
s32 func_01EC61F0(EventSession *session, s32 type, u8 *data, u32 len)
{
    NetAddr addr;
    u8 name[0x40];
    u16 id;
    u32 key;
    u32 handle;
    s32 source;
    s32 joining = 0;
    u32 one = 1;
    u8 *p;

    if (type == 8) {
        joining = 1;
    } else if (type != 9) {
        return 2;
    }
    if (!(one < len)) {
        return 0xCB20;
    }
    func_01EA9850(data, &id);
    p = data + 2;
    source = id;
    func_01EA98C0(p, &key);
    p = data + 6;
    if (joining) {
        if (len - 6 != 0x50) {
            return 0xCB20;
        }
    } else {
        if (len - 6 != 0x10) {
            return 0xCB20;
        }
    }
    func_01EA8C68(&addr, p);
    if (joining) {
        p += 0x10;
        func_0011A370(name, p, 0x40);
        if (D_001681A0 != NULL) {
            D_001681A0->join(session->handle & 0x7FFFFFFF, source, name);
        }
    } else {
        if (D_001681A0 != NULL) {
            D_001681A0->connect(session->handle & 0x7FFFFFFF, source);
        }
        if (session->left != NULL) {
            handle = session->handle;
            session->left((s32)session->context, source, 0, 0, 0, 0, 0, 0, 0xF);
            if (func_01EC51F8(handle) == 0) {
                return 0xCB23;
            }
        }
    }
    if (session->joined != NULL) {
        handle = session->handle;
        session->joined(session->context, source, addr, joining);
        if (func_01EC51F8(handle) == 0) {
            return 0xCB23;
        }
    }
    return 0;
}

/* Forward the remaining span to the registered callback. */
s32 func_01EC63C0(EventSession *session, s32 event, u8 *data, u32 size)
{
    u16 id;
    u32 handle;
    u32 used = 0;
    s32 source;
    u32 one = 1;
    u8 *remaining = data;

    if ((u32)event - 2 >= 3 && event != 50 && event != 51 && event != 52 && event != 10) {
        return 2;
    }
    source = 0xFFFF;
    if (event != 10) {
        if (!(one < size)) {
            return 0xCB20;
        }
        func_01EA9850(data, &id);
        source = id;
        remaining = data + 2;
        used = 2;
    }
    if (session->notify != NULL) {
        handle = session->handle;
        session->notify((s32)session->context, source, (s32)remaining, size - used);
        if (func_01EC51F8(handle) == 0) {
            return 0xCB23;
        }
    }
    return 0;
}
