/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/net.h"

extern s32 D_00167F40[];
extern s32 D_1B6800[];
extern void func_01EBD9F8(void);
extern void func_01EBDA08(void);
extern void func_01EBDCA8(void);
extern void func_01EBDDE8(void);
extern void func_01EBDE60(void);
extern void func_01EBDE78(void);
extern void func_01EBDED0(void);
extern void func_01EBDEF0(void);
extern void net_endpoint_start_address_lookup(void);
extern void net_endpoint_get_public_address(void);
extern void func_01EBE188(void);
extern void net_connection_get_address(void);
extern void func_01EBE220(void);
extern void func_01EBE248(void);
extern void net_connection_set_user_data(void);
extern void func_01EBE618(void);
extern void func_01EBE908(void);
extern void func_01EBECA0(void);
extern void net_endpoint_broadcast(void);
extern void func_01EBF088(void);
extern void func_01EBF100(void);
extern void net_endpoint_connect(void);
extern void net_endpoint_flush(void);
extern void net_endpoint_update(void);
extern void func_01EC22E0(void);
extern void func_01EC2310(void);
extern void func_01EC2388(void);
extern void func_01EC23C8(void);
extern void func_01EC24C0(void);
extern void func_01EC2558(void);

/* Fills the handler table at D_1B6800 and publishes it through D_00167F40. */
void func_01EBD7B8(void) {
u32 *t = (u32 *)D_1B6800;

    t[0] = (u32)func_01EBD9F8;
    t[1] = (u32)func_01EBDA08;
    t[2] = (u32)func_01EBDCA8;
    t[3] = (u32)func_01EBDDE8;
    t[4] = (u32)func_01EBDE60;
    t[5] = (u32)func_01EBDE78;
    t[6] = (u32)func_01EBDED0;
    t[7] = (u32)func_01EBDEF0;
    t[8] = (u32)net_connection_get_queue_stats;
    t[9] = (u32)net_endpoint_start_address_lookup;
    t[10] = (u32)net_endpoint_get_public_address;
    t[11] = (u32)func_01EBE188;
    t[12] = (u32)net_connection_get_address;
    t[13] = (u32)func_01EBE220;
    t[14] = (u32)func_01EBE248;
    t[15] = (u32)func_01EBE4D8;
    t[16] = (u32)net_connection_set_user_data;
    t[17] = (u32)func_01EBE618;
    t[18] = (u32)func_01EBE908;
    t[19] = (u32)func_01EBECA0;
    t[20] = (u32)net_endpoint_broadcast;
    t[21] = (u32)func_01EBF088;
    t[23] = (u32)func_01EBF100;
    t[24] = (u32)net_endpoint_connect;
    t[25] = (u32)net_endpoint_flush;
    t[26] = (u32)net_endpoint_update;
    t[27] = (u32)func_01EC2310;
    t[28] = (u32)func_01EC2388;
    t[29] = (u32)func_01EC23C8;
    t[30] = (u32)func_01EC24C0;
    t[31] = (u32)func_01EC2558;
    t[32] = (u32)func_01EC22E0;
    t[33] = 0xE4A;
    t[34] = 0;
    D_00167F40[0] = (s32)t;
    t[35] = 0x10000;
    t[36] = 0;
}
