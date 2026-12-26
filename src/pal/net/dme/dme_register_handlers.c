/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef s32 (*Handler)();

typedef struct {
    u8 pad00[0xAC];
    Handler fAC, fB0, fB4, fB8, fBC, fC0, fC4, fC8, fCC, fD0, fD4;
    u8 padD8[0x10];
    Handler fE8, fEC;
} Primary;

typedef struct {
    u8 pad00[0x48];
    Handler f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C;
} Secondary;

extern Primary *net_object_context;
extern Secondary *dme_stream_api;
extern s32 dme_bind_handler(u32, u32, Handler);
extern s32 dme_handle_name(char *, s32, s32, void *);
extern s32 dme_handle_ping();
extern s32 dme_handle_hello();
extern s32 dme_handle_address_query();
extern s32 dme_skip_control_20(void);
extern s32 dme_handle_client_status();
extern s32 dme_handle_lan_query();
extern s32 dme_handle_lan_reply();
extern s32 dme_handle_control_33(s32, s32, s32, u8 *);
extern s32 dme_handle_control_34(s32, s32, s32, u8 *);

/* Populate the callback table with built-in and optional handlers. */
void dme_register_handlers(void)
{
    dme_bind_handler(0, 0, dme_handle_name);
    dme_bind_handler(1, 0, dme_handle_ping);
    dme_bind_handler(16, 0, dme_handle_hello);
    dme_bind_handler(19, 0, dme_handle_address_query);
    dme_bind_handler(20, 0, dme_skip_control_20);
    dme_bind_handler(22, 0, dme_handle_client_status);
    dme_bind_handler(25, 0, dme_handle_lan_query);
    dme_bind_handler(26, 0, dme_handle_lan_reply);
    dme_bind_handler(33, 0, dme_handle_control_33);
    dme_bind_handler(34, 0, dme_handle_control_34);
    if (net_object_context) {
        dme_bind_handler(15, 0, net_object_context->fEC);
        dme_bind_handler(18, 0, net_object_context->fE8);
        dme_bind_handler(3, 0, net_object_context->fAC);
        dme_bind_handler(4, 0, net_object_context->fB0);
        dme_bind_handler(5, 0, net_object_context->fB4);
        dme_bind_handler(9, 0, net_object_context->fB8);
        dme_bind_handler(10, 0, net_object_context->fBC);
        dme_bind_handler(11, 0, net_object_context->fC0);
        dme_bind_handler(12, 0, net_object_context->fC4);
        dme_bind_handler(13, 0, net_object_context->fC8);
        dme_bind_handler(14, 0, net_object_context->fCC);
        dme_bind_handler(21, 0, net_object_context->fD0);
        dme_bind_handler(23, 0, net_object_context->fD4);
    }
    if (dme_stream_api) {
        dme_bind_handler(24, 0, dme_stream_api->f48);
        dme_bind_handler(27, 0, dme_stream_api->f4C);
        dme_bind_handler(28, 0, dme_stream_api->f50);
        dme_bind_handler(29, 0, dme_stream_api->f54);
        dme_bind_handler(30, 0, dme_stream_api->f58);
        dme_bind_handler(31, 0, dme_stream_api->f5C);
        dme_bind_handler(32, 0, dme_stream_api->f60);
        dme_bind_handler(35, 0, dme_stream_api->f68);
        dme_bind_handler(36, 0, dme_stream_api->f6C);
    }
}
