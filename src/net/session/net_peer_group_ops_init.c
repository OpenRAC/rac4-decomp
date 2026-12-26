/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { void *f[35]; } PeerGroupOps;
extern void *net_transport_api[];
extern PeerGroupOps net_peer_group_ops[];
extern void net_peer_group_create(void);
extern void net_peer_group_destroy(void);
extern void net_peer_get_transport_kind(void);
extern void net_peer_get_address(void);
extern void net_peer_group_get_endpoint_address(void);
extern void net_peer_group_get_local_index(void);
extern void net_peer_group_get_host_index(void);
extern void net_peer_group_get_id(void);
extern void net_peer_group_set_send_interval(void);
extern void net_peer_group_start_as_host(void);
extern void net_peer_group_add_peer(void);
extern void net_peer_group_join_host(void);
extern void net_peer_group_close_transports(void);
extern void func_01EB7ED0(void);
extern void net_peer_group_update(void);
extern void net_peer_group_send(void);
extern void net_peer_group_send_masked(void);
extern void net_session_set_local_value(void);
extern void net_session_send_datagram(void);
extern void net_peer_group_get_capacity(void);
extern void net_peer_group_set_capacity(void);
extern void net_group_set_mode(void);
extern void net_group_join(void);
extern void net_group_leave(void);
extern void net_groups_leave_all(void);
extern void net_group_set_member_value(void);
extern void net_group_get_member_count(void);
extern void net_group_has_member(void);
extern void net_group_send(void);
extern void net_session_send_game_message_kind5(void);
extern void net_session_send_game_message(void);
extern void net_session_broadcast_game_message(void);
extern void net_peer_get_round_trip_times(void);

/* Fills the 35-entry peer group operation table and publishes it through `net_transport_api`. */
void net_peer_group_ops_init(void)
{
    void **g = net_transport_api;
    PeerGroupOps *table = net_peer_group_ops;
    table->f[0] = (void *)net_peer_group_create;
    table->f[1] = (void *)net_peer_group_destroy;
    table->f[2] = (void *)net_peer_get_transport_kind;
    table->f[3] = (void *)net_peer_get_address;
    table->f[4] = (void *)net_peer_group_get_endpoint_address;
    table->f[5] = (void *)net_peer_group_get_local_index;
    table->f[6] = (void *)net_peer_group_get_host_index;
    table->f[7] = (void *)net_peer_group_get_id;
    table->f[8] = (void *)net_peer_group_get_progress;
    table->f[9] = (void *)net_peer_get_transfer_counts;
    table->f[10] = (void *)net_peer_group_set_send_interval;
    table->f[11] = (void *)net_peer_group_start_as_host;
    table->f[12] = (void *)net_peer_group_add_peer;
    table->f[13] = (void *)net_peer_group_join_host;
    table->f[14] = (void *)net_peer_group_close_transports;
    table->f[15] = (void *)func_01EB7ED0;
    table->f[16] = (void *)net_peer_group_update;
    table->f[17] = (void *)net_peer_group_send;
    table->f[18] = (void *)net_peer_group_send_masked;
    table->f[19] = (void *)net_session_set_local_value;
    table->f[20] = (void *)net_session_send_datagram;
    table->f[21] = (void *)net_peer_group_get_capacity;
    table->f[22] = (void *)net_peer_group_set_capacity;
    table->f[23] = (void *)net_group_set_mode;
    table->f[24] = (void *)net_group_join;
    table->f[25] = (void *)net_group_leave;
    table->f[26] = (void *)net_groups_leave_all;
    table->f[27] = (void *)net_group_set_member_value;
    table->f[29] = (void *)net_group_has_member;
    table->f[28] = (void *)net_group_get_member_count;
    table->f[30] = (void *)net_group_send;
    table->f[31] = (void *)net_session_send_game_message_kind5;
    table->f[32] = (void *)net_session_send_game_message;
    table->f[33] = (void *)net_session_broadcast_game_message;
    table->f[34] = (void *)net_peer_get_round_trip_times;
    g[0] = (void *)table;
}
