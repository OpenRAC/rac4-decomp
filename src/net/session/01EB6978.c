/* cflags: @ee296 -O2 -G0 */
#include "pal/net_peers.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { void *f[35]; } T1;
extern void *net_transport_api[];
extern T1 net_peer_group_ops[];
extern void func_01EB6B80(void);
extern void func_01EB6F70(void);
extern void func_01EB70F0(void);
extern void func_01EB7160(void);
extern void func_01EB7220(void);
extern void func_01EB7288(void);
extern void func_01EB72B0(void);
extern void func_01EB72D8(void);
extern void func_01EB7770(void);
extern void func_01EB7798(void);
extern void func_01EB7868(void);
extern void func_01EB7B68(void);
extern void func_01EB7DB8(void);
extern void func_01EB7ED0(void);
extern void func_01EB7EE0(void);
extern void func_01EB7F88(void);
extern void func_01EB81C0(void);
extern void net_session_set_local_value(void);
extern void net_session_send_datagram(void);
extern void func_01EB84B8(void);
extern void func_01EB84E0(void);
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
extern void func_01EBCE60(void);

/* Fills the 35-entry peer group operation table and publishes it through `net_transport_api`. */
void func_01EB6978(void)
{
    void **g = net_transport_api;
    T1 *table = net_peer_group_ops;
    table->f[0] = (void *)func_01EB6B80;
    table->f[1] = (void *)func_01EB6F70;
    table->f[2] = (void *)func_01EB70F0;
    table->f[3] = (void *)func_01EB7160;
    table->f[4] = (void *)func_01EB7220;
    table->f[5] = (void *)func_01EB7288;
    table->f[6] = (void *)func_01EB72B0;
    table->f[7] = (void *)func_01EB72D8;
    table->f[8] = (void *)func_01EB7300;
    table->f[9] = (void *)func_01EB7560;
    table->f[10] = (void *)func_01EB7770;
    table->f[11] = (void *)func_01EB7798;
    table->f[12] = (void *)func_01EB7868;
    table->f[13] = (void *)func_01EB7B68;
    table->f[14] = (void *)func_01EB7DB8;
    table->f[15] = (void *)func_01EB7ED0;
    table->f[16] = (void *)func_01EB7EE0;
    table->f[17] = (void *)func_01EB7F88;
    table->f[18] = (void *)func_01EB81C0;
    table->f[19] = (void *)net_session_set_local_value;
    table->f[20] = (void *)net_session_send_datagram;
    table->f[21] = (void *)func_01EB84B8;
    table->f[22] = (void *)func_01EB84E0;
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
    table->f[34] = (void *)func_01EBCE60;
    g[0] = (void *)table;
}
