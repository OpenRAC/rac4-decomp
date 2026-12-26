#ifndef RAC4_NET_SESSION_H
#define RAC4_NET_SESSION_H

#include "common.h"

typedef void (*NetSessionStateCallback)(u8 *context, s32 state, s32 peer,
                                        s32 slot, s32 reason);
typedef void (*NetSessionNoticeCallback)(u8 *context, s32 event);

typedef struct {
    u8 pad0[0x38];
    u8 *f38;
    NetSessionStateCallback f3C;
    u8 pad40[8];
    NetSessionNoticeCallback f48;
    u8 pad4C[0xC];
} NetSessionOptions;

typedef struct {
    u8 pad0[0x1C];
    s32 socket;
} NetSessionPeer;

typedef struct {
    u32 f0;
    u8 pad4[4];
    s32 f8;
    u8 padC[0x58];
    s32 f64;
    u8 pad68[4];
    u8 f6C;
    u8 pad6D[0xB];
    s32 f78;
    u8 pad7C[4];
    u32 f80;
    u32 f84;
    u8 pad88[0x14];
    NetSessionPeer *f9C;
    u8 *fA0;
    NetSessionStateCallback fA4;
    u8 padA8[8];
    NetSessionNoticeCallback fB0;
} NetSession;

void func_01EA23A8(u8 *context, s32 state, s32 peer, s32 slot, s32 reason);
void func_01EA26E8(u8 *context, s32 event);
s32 func_01EC36A8(u32 *out, const NetSessionOptions *options);
s32 func_01EC4318(u32 *out, const NetSessionOptions *options);
s32 func_01EC5248(u32 index);
s32 func_01EC5280(s32 index);
s32 func_01EC3E48(s32 index, u32 *out);
s32 func_01EC3E48__pal(s32 index, u32 *out);
s32 func_01EC4290(s32 index, s32 *out);
s32 func_01EC4290__pal(s32 index, s32 *out);
s32 func_01EC6150__pal(NetSession *session, s32 opcode, u8 *data, u32 size);
s32 func_01EC64C8(NetSession *session, s32 opcode, const u8 *data, u32 size);
s32 func_01EC64C8__pal(NetSession *session, s32 opcode, const u8 *data, u32 size);

#endif
