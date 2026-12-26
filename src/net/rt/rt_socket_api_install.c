/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_socket_api_table[];
extern s32 rt_socket_api[];
extern void rt_start_network(void);
extern void rt_stop_network(void);
extern void rt_dispatch_platform_messages(void);
extern void rt_platform_address_to_string(void);
extern void rt_platform_address_parse(void);
extern void rt_platform_address_clear(void);
extern void rt_platform_addresses_equal(void);
extern void rt_open_platform_socket(void);
extern void rt_close_platform_socket(void);
extern void rt_send_platform_stream(void);
extern void rt_send_platform_datagram(void);
extern void rt_send_platform_stream_list(void);
extern void rt_send_platform_datagram_list(void);
extern void rt_query_platform_endpoint(void);
extern void rt_read_platform_stream(void);
extern void rt_read_platform_datagram(void);
extern void rt_read_platform_endpoint(void);
extern void rt_peek_platform_socket(void);
extern void rt_get_platform_interface_address(void);
extern void rt_resolve(void);
extern void rt_read_socket_address(void);
extern void rt_get_platform_status(void);
extern void rt_check_platform_ready(void);
extern s32 rt_list_platform_dns_servers(s32 *, s32, s32 *);

/* Fills the entry table at `rt_socket_api_table`, publishes it and returns it. */
s32 *rt_socket_api_install(void)
{
    rt_socket_api_table[0] = (s32)rt_start_network;
    rt_socket_api_table[1] = (s32)rt_stop_network;
    rt_socket_api_table[2] = (s32)rt_open_platform_socket;
    rt_socket_api_table[3] = (s32)rt_close_platform_socket;
    rt_socket_api_table[4] = (s32)rt_send_platform_stream;
    rt_socket_api_table[5] = (s32)rt_send_platform_datagram;
    rt_socket_api_table[6] = (s32)rt_send_platform_stream_list;
    rt_socket_api_table[7] = (s32)rt_send_platform_datagram_list;
    rt_socket_api_table[8] = (s32)rt_query_platform_endpoint;
    rt_socket_api_table[9] = (s32)rt_read_platform_stream;
    rt_socket_api_table[0xA] = (s32)rt_read_platform_datagram;
    rt_socket_api_table[0xB] = (s32)rt_read_platform_endpoint;
    rt_socket_api_table[0xD] = (s32)rt_get_platform_local_address;
    rt_socket_api_table[0xE] = (s32)rt_get_platform_interface_address;
    rt_socket_api_table[0xF] = (s32)rt_resolve;
    rt_socket_api_table[0xC] = (s32)rt_peek_platform_socket;
    rt_socket_api_table[0x10] = (s32)rt_read_socket_address;
    rt_socket_api_table[0x11] = (s32)rt_get_platform_status;
    rt_socket_api_table[0x12] = (s32)rt_check_platform_ready;
    rt_socket_api_table[0x13] = (s32)rt_dispatch_platform_messages;
    rt_socket_api_table[0x14] = (s32)rt_platform_address_clear;
    rt_socket_api_table[0x15] = (s32)rt_platform_address_is_empty;
    rt_socket_api_table[0x16] = (s32)rt_platform_addresses_equal;
    rt_socket_api_table[0x17] = (s32)rt_platform_address_to_string;
    rt_socket_api_table[0x18] = (s32)rt_platform_address_format;
    rt_socket_api_table[0x19] = (s32)rt_platform_address_parse;
    rt_socket_api_table[0x1A] = (s32)rt_list_platform_dns_servers;
    rt_socket_api[0] = (s32)rt_socket_api_table;
    return rt_socket_api_table;
}
