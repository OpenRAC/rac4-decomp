/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 D_00167F40[];
extern s32 net_udp_api_table[];
extern void net_udp_get_version(void);
extern void net_endpoint_create(void);
extern void net_endpoint_destroy(void);
extern void net_connection_set_queue_size(void);
extern void net_endpoint_set_send_interval(void);
extern void net_connection_get_queue_size(void);
extern void net_endpoint_get_send_interval(void);
extern void func_01EBDEF0(void);
extern void net_endpoint_start_address_lookup(void);
extern void net_endpoint_get_public_address(void);
extern void net_endpoint_get_local_address(void);
extern void net_connection_get_address(void);
extern void net_endpoint_enable_address_keep_alive(void);
extern void net_endpoint_open_connection(void);
extern void net_connection_set_user_data(void);
extern void net_conn_send_message(void);
extern void net_conn_send_to_many(void);
extern void net_endpoint_send_datagram(void);
extern void net_endpoint_broadcast(void);
extern void func_01EBF088(void);
extern void net_conn_reject(void);
extern void net_endpoint_connect(void);
extern void net_endpoint_flush(void);
extern void net_endpoint_update(void);
extern void net_connection_get_send_queue_used(void);
extern void net_endpoint_create_in_table(void);
extern void net_id_table_reset(void);
extern void net_id_table_add(void);
extern void net_id_table_remove(void);
extern void net_id_table_find(void);

/* Fills the handler table at `net_udp_api_table` and publishes it through D_00167F40. */
void net_udp_api_init(void) {
u32 *t = (u32 *)net_udp_api_table;

    t[0] = (u32)net_udp_get_version;
    t[1] = (u32)net_endpoint_create;
    t[2] = (u32)net_endpoint_destroy;
    t[3] = (u32)net_connection_set_queue_size;
    t[4] = (u32)net_endpoint_set_send_interval;
    t[5] = (u32)net_connection_get_queue_size;
    t[6] = (u32)net_endpoint_get_send_interval;
    t[7] = (u32)func_01EBDEF0;
    t[8] = (u32)net_connection_get_queue_stats;
    t[9] = (u32)net_endpoint_start_address_lookup;
    t[10] = (u32)net_endpoint_get_public_address;
    t[11] = (u32)net_endpoint_get_local_address;
    t[12] = (u32)net_connection_get_address;
    t[13] = (u32)net_endpoint_enable_address_keep_alive;
    t[14] = (u32)net_endpoint_open_connection;
    t[15] = (u32)net_conn_disconnect;
    t[16] = (u32)net_connection_set_user_data;
    t[17] = (u32)net_conn_send_message;
    t[18] = (u32)net_conn_send_to_many;
    t[19] = (u32)net_endpoint_send_datagram;
    t[20] = (u32)net_endpoint_broadcast;
    t[21] = (u32)func_01EBF088;
    t[23] = (u32)net_conn_reject;
    t[24] = (u32)net_endpoint_connect;
    t[25] = (u32)net_endpoint_flush;
    t[26] = (u32)net_endpoint_update;
    t[27] = (u32)net_endpoint_create_in_table;
    t[28] = (u32)net_id_table_reset;
    t[29] = (u32)net_id_table_add;
    t[30] = (u32)net_id_table_remove;
    t[31] = (u32)net_id_table_find;
    t[32] = (u32)net_connection_get_send_queue_used;
    t[33] = 0xE4A;
    t[34] = 0;
    D_00167F40[0] = (s32)t;
    t[35] = 0x10000;
    t[36] = 0;
}
