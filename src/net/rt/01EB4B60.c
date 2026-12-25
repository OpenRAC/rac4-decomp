/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 D_1B6700[];
extern s32 rt_socket_api[];
extern void func_01EB4E98(void);
extern void rt_stop_network(void);
extern void func_01EB4FF0(void);
extern void func_01EB4E10(void);
extern void func_01EB4E68(void);
extern void func_01EB4DB0(void);
extern void func_01EB4DE8(void);
extern void rt_open_platform_socket(void);
extern void rt_close_platform_socket(void);
extern void rt_send_platform_stream(void);
extern void rt_send_platform_datagram(void);
extern void func_01EB5540(void);
extern void func_01EB55C0(void);
extern void rt_query_platform_endpoint(void);
extern void rt_read_platform_stream(void);
extern void rt_read_platform_datagram(void);
extern void func_01EB58E8(void);
extern void rt_peek_platform_socket(void);
extern void func_01EB5A58(void);
extern void rt_resolve(void);
extern void rt_read_socket_address(void);
extern void func_01EB5B88(void);
extern void rt_check_platform_ready(void);
extern s32 func_01EB5EA0(s32 *, s32, s32 *);

/* Fills the entry table at D_1B6700, publishes it and returns it. */
s32 *func_01EB4B60(void)
{
    D_1B6700[0] = (s32)func_01EB4E98;
    D_1B6700[1] = (s32)rt_stop_network;
    D_1B6700[2] = (s32)rt_open_platform_socket;
    D_1B6700[3] = (s32)rt_close_platform_socket;
    D_1B6700[4] = (s32)rt_send_platform_stream;
    D_1B6700[5] = (s32)rt_send_platform_datagram;
    D_1B6700[6] = (s32)func_01EB5540;
    D_1B6700[7] = (s32)func_01EB55C0;
    D_1B6700[8] = (s32)rt_query_platform_endpoint;
    D_1B6700[9] = (s32)rt_read_platform_stream;
    D_1B6700[0xA] = (s32)rt_read_platform_datagram;
    D_1B6700[0xB] = (s32)func_01EB58E8;
    D_1B6700[0xD] = (s32)func_01EB5A28;
    D_1B6700[0xE] = (s32)func_01EB5A58;
    D_1B6700[0xF] = (s32)rt_resolve;
    D_1B6700[0xC] = (s32)rt_peek_platform_socket;
    D_1B6700[0x10] = (s32)rt_read_socket_address;
    D_1B6700[0x11] = (s32)func_01EB5B88;
    D_1B6700[0x12] = (s32)rt_check_platform_ready;
    D_1B6700[0x13] = (s32)func_01EB4FF0;
    D_1B6700[0x14] = (s32)func_01EB4DB0;
    D_1B6700[0x15] = (s32)func_01EB4DD0;
    D_1B6700[0x16] = (s32)func_01EB4DE8;
    D_1B6700[0x17] = (s32)func_01EB4E10;
    D_1B6700[0x18] = (s32)func_01EB4E40;
    D_1B6700[0x19] = (s32)func_01EB4E68;
    D_1B6700[0x1A] = (s32)func_01EB5EA0;
    rt_socket_api[0] = (s32)D_1B6700;
    return D_1B6700;
}
