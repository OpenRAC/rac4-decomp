/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xC];
    s32 state;
} Sub400;

typedef struct {
    u8 pad0[0x400];
    Sub400 *local_client;
    s32 local_index;
} Arg0;

typedef struct {
    u8 pad0[0x4];
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    char name[0xC];
} Info;

typedef struct {
    u8 pad0[0x460];
    s32 max_clients;
} Sub138;

typedef struct {
    u8 pad0[0x48];
    Info *(*get_client_info)(Arg0 *, s32);
    u8 pad4C[0xEC];
    Sub138 *group;
} ObjectContext;

typedef struct {
    u8 sender;
    u8 pad1[0x7];
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
    u16 f10;
    u8 pad12[0x4];
    char name[0xC];
    u8 pad22[0x2];
} Pkt24;

typedef struct {
    Sub138 *connection;
    u8 f4;
    u8 pad5[0x3];
    s32 message_type;
    s32 targets;
    u8 pad10[0x24];
    s32 max_clients;
    s32 payload_size;
    Pkt24 *payload;
} Req40;

typedef struct {
    u8 pad0[0x30];
} Res30;

extern void *libc_memset(void *, s32, s32);
extern char *libc_strncpy(char *, char *, s32);
extern s32 dme_route_message(void *q, void *res, s32 c);
extern s32 dme_client_byte(s32 arg0);

extern ObjectContext *net_object_context;

/* Sends this client's 0x24-byte info record (index, five limits and a 12-character name) to one
   client, or to all with -1. Returns 0x17 or 8 for bad arguments and 0x15 when not ready. */
s32 net_client_send_info(Arg0 *connection, s32 target) {
    Pkt24 packet;
    Req40 message;
    Res30 res;
    Info *info;
    Sub400 *sub;
    u16 v4, v8, vC, v10, v14;

    info = 0;
    if (target < -1 || target > 0xFF) {
        return 0x17;
    }
    if (connection == 0) {
        return 8;
    }
    sub = connection->local_client;
    if (sub == 0) {
        return 8;
    }
    if (net_object_context != 0) {
        info = net_object_context->get_client_info(connection, connection->local_index);
    }
    if (info != 0 && net_object_context != 0 && (sub->state == 4 || sub->state == 5)) {
        packet.sender = dme_client_byte(connection->local_index);
        v8 = info->f8;
        vC = info->fC;
        v10 = info->f10;
        v14 = info->f14;
        v4 = info->f4;
        packet.fA = v8;
        packet.fC = vC;
        packet.fE = v10;
        packet.f8 = v4;
        packet.f10 = v14;
        libc_strncpy(packet.name, info->name, 0xC);
        libc_memset(&message, 0, 0x40);
        message.f4 = 0x50;
        message.connection = net_object_context->group;
        message.targets = target;
        message.payload = &packet;
        message.max_clients = message.connection->max_clients;
        message.message_type = 0xF;
        message.payload_size = 0x24;
        dme_route_message(&message, &res, 0);
        return 0;
    }
    return 0x15;
}
