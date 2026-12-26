#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/net.h"

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    char f15[0x11];
    u8 f26[16];
    u8 pad36[10];
} PlayerMaskRequest;

extern void *mp_session;
extern u16 D_00221928[];
extern char *libc_strcpy(char *, char *);
extern void net_set_last_result(s32);
extern void net_forward_player_mask_change_reply(void);
extern s32 net_send_request_4_25(PlayerMaskRequest *, void (*)(void), s32);

/* Send the enable mask when the local state is disabled. */
s32 func_L00_0077C5C8(u8 *arg0)
{
    s32 result = 0;
    if (arg0[0x2F5C] == 0) {
        PlayerMaskRequest packet;
        s32 i;
        u8 *p;
        char *name = *(char **)((u8 *)mp_session + 0x64);
        packet.f0 = D_00221928[0];
        libc_strcpy(packet.f15, name);
        i = 15;
        p = &packet.f26[15];
        do {
            *p-- = 255;
        } while (--i >= 0);
        net_set_last_result(net_send_request_4_25(&packet, net_forward_player_mask_change_reply, 0));
        arg0[0x2F5C] = 1;
        result = 1;
    }
    return result;
}
