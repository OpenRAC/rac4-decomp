/* cflags: @ee32-040921 -O2 -G0 -fno-schedule-insns */
#include "net_session.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_session_api_table[];
extern s32 net_session_api[];
extern s32 net_session_shutdown_entry[];
extern s32 net_session_send_masked_entry[];
extern s32 net_session_get_queue_usage_entry[];
extern s32 net_session_get_local_address_entry[];
extern s32 net_session_get_statistics_entry[];
extern s32 net_session_send_request_number_entry[];

extern void net_session_get_client_version();
extern void net_session_get_build_timestamp();
extern void net_session_init();
extern void net_session_destroy();
extern void net_session_destroy_all();
extern void net_session_update();
extern void net_session_update_all();
extern void net_session_send();
extern void net_session_get_interface_address();
extern void net_session_resolve_host();
extern void func_01EC3F58();
extern void net_session_set_flush_interval();
extern void net_session_send_message_0e();
extern void net_session_default_config();
extern void net_session_get_driver_status();
extern void net_session_send_message_35();
extern void net_session_send_message_27();
extern void net_session_send_message_29();
extern void net_session_send_message_2b();
extern void net_session_send_message_31();
extern void net_session_send_request_data();

/* Fills the table of networking entry points with their function addresses and publishes the
   table's address. */
void net_session_install_api(void) {

    net_session_api_table[0] = (s32)net_session_create;
    net_session_api[0] = (s32)net_session_api_table;
    net_session_api_table[1] = (s32)net_session_get_client_version;
    net_session_api_table[2] = (s32)net_session_get_build_timestamp;
    net_session_api_table[3] = (s32)net_session_init;
    net_session_api_table[4] = (s32)net_session_shutdown_entry;
    net_session_api_table[5] = (s32)net_session_destroy;
    net_session_api_table[6] = (s32)net_session_destroy_all;
    net_session_api_table[7] = (s32)net_session_update;
    net_session_api_table[8] = (s32)net_session_update_all;
    net_session_api_table[9] = (s32)net_session_send;
    net_session_api_table[10] = (s32)net_session_send_masked_entry;
    net_session_api_table[11] = (s32)net_session_get_queue_usage_entry;
    net_session_api_table[12] = (s32)net_session_get_local_address_entry;
    net_session_api_table[13] = (s32)net_session_get_interface_address;
    net_session_api_table[14] = (s32)net_session_resolve_host;
    net_session_api_table[15] = (s32)func_01EC3E48;
    net_session_api_table[16] = (s32)func_01EC3F58;
    net_session_api_table[17] = (s32)net_session_get_statistics_entry;
    net_session_api_table[18] = (s32)net_session_set_flush_interval;
    net_session_api_table[19] = (s32)net_session_send_message_0e;
    net_session_api_table[20] = (s32)net_session_default_config;
    net_session_api_table[21] = (s32)net_session_get_driver_status;
    net_session_api_table[22] = (s32)net_session_get_socket_handle;
    net_session_api_table[23] = (s32)net_session_send_message_35;
    net_session_api_table[24] = (s32)net_session_send_message_2b;
    net_session_api_table[25] = (s32)net_session_send_message_27;
    net_session_api_table[26] = (s32)net_session_send_message_29;
    net_session_api_table[27] = (s32)net_session_send_message_31;
    net_session_api_table[28] = (s32)net_session_send_request_number_entry;
    net_session_api_table[29] = (s32)net_session_send_request_data;
}
