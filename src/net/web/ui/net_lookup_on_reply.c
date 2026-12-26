/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

struct LookupReply {
    u8 raw[0x88];
};

extern struct LookupReply net_lookup_reply;
extern s32 net_id_lookup_done_flag;

/* Lookup callback: saves the 0x88-byte reply and marks the lookup as finished. */
void net_lookup_on_reply(struct LookupReply *reply) {
    net_lookup_reply = *reply;
    net_id_lookup_done_flag = 1;
}
