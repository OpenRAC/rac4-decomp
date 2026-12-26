/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 *dme_stream_api;
extern u8 net_media_api_table[];
extern void net_media_join_channel(void);
extern void net_media_leave_channel(void);
extern void net_media_get_channel_member_count(void);
extern void net_media_find_client_channel(void);
extern void net_media_announce_membership(void);
extern void net_media_is_talk_available(void);
extern void net_media_set_member_mode(void);
extern void net_media_update(void);
extern void net_media_connect(void);
extern void net_media_shutdown(void);
extern void func_01ED1508(void);
extern void net_media_is_active(void);
extern void net_media_handle_member_info(void);
extern void net_media_handle_server_info(void);
extern void net_media_handle_hello(void);
extern void net_media_handle_hello_reply(void);
extern void net_media_handle_talk_request(void);
extern void net_media_handle_talk_grant(void);
extern void net_media_handle_talk_release(void);
extern void net_media_disconnect(void);
extern void net_media_send_info_if_server(void);
extern void net_media_remove_client_talker(void);
extern void net_media_send_hello(void);
extern void net_media_set_local_member_id(void);
extern void net_media_get_local_member_id(void);
extern void net_media_receive_packet(void);
extern void net_media_request_server_info(void);
extern void net_media_handle_info_request(void);
extern void net_media_handle_rejoin_order(void);

/* Fills the function table at `net_media_api_table` and points `dme_stream_api` at it. */
void net_media_api_install(void) {
    dme_stream_api = net_media_api_table;
    *(void **)(net_media_api_table + 0x4) = (void *)net_media_connect;
    *(void **)(net_media_api_table + 0x8) = (void *)net_media_shutdown;
    *(void **)(net_media_api_table + 0xC) = (void *)func_01ED1508;
    *(void **)(net_media_api_table + 0x18) = (void *)net_media_is_active;
    *(void **)(net_media_api_table + 0x10) = (void *)net_media_send_info_if_server;
    *(void **)(net_media_api_table + 0x14) = (void *)net_media_remove_client_talker;
    *(void **)(net_media_api_table + 0x1C) = (void *)net_media_send_hello;
    *(void **)(net_media_api_table + 0x20) = (void *)net_media_set_local_member_id;
    *(void **)(net_media_api_table + 0x24) = (void *)net_media_get_local_member_id;
    *(void **)(net_media_api_table + 0x2C) = (void *)net_media_join_channel;
    *(void **)(net_media_api_table + 0x30) = (void *)net_media_leave_channel;
    *(void **)(net_media_api_table + 0x34) = (void *)net_media_get_channel_member_count;
    *(void **)(net_media_api_table + 0x38) = (void *)net_media_find_client_channel;
    *(void **)(net_media_api_table + 0x3C) = (void *)net_media_announce_membership;
    *(void **)(net_media_api_table + 0x40) = (void *)net_media_is_talk_available;
    *(void **)(net_media_api_table + 0x44) = (void *)net_media_set_member_mode;
    *(void **)(net_media_api_table + 0x48) = (void *)net_media_handle_member_info;
    *(void **)(net_media_api_table + 0x4C) = (void *)net_media_handle_server_info;
    *(void **)(net_media_api_table + 0x50) = (void *)net_media_handle_hello;
    *(void **)(net_media_api_table + 0x54) = (void *)net_media_handle_hello_reply;
    *(void **)(net_media_api_table + 0x58) = (void *)net_media_handle_talk_request;
    *(void **)(net_media_api_table + 0x5C) = (void *)net_media_handle_talk_grant;
    *(void **)(net_media_api_table + 0x60) = (void *)net_media_handle_talk_release;
    *(void **)(net_media_api_table + 0x70) = (void *)net_media_receive_packet;
    *(void **)(net_media_api_table + 0x28) = (void *)net_media_disconnect;
    *(void **)(net_media_api_table + 0x64) = (void *)net_media_request_server_info;
    *(void **)(net_media_api_table + 0x68) = (void *)net_media_handle_info_request;
    *(void **)(net_media_api_table + 0x6C) = (void *)net_media_handle_rejoin_order;
    *(void **)(net_media_api_table + 0x0) = (void *)net_media_update;
}
