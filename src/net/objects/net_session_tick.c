/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 rt_socket_update(void);
extern void net_clock_elapsed_ms(void *arg0, void *arg1);
extern s32 net_session_check_connected(void);
extern s32 net_session_update_link(void *arg0, void *arg1);
extern s32 net_link_process_received(void *arg0, void *arg1);
extern s32 net_link_receive(void *arg0);

typedef struct {
    u8 pad0[8];
    s32 state;
    u8 padC[0x88];
    void *links[2];
    void *main_link;
} S1;

typedef struct {
    u8 pad[4];
    s32 unk4;
} S2;

typedef struct {
    u8 pad[0x30];
    s32 unk30;
} S3;

/* Runs one tick of a session: finishes a pending connect, services and flushes both links,
   processes received messages when asked, and returns 0xCB2E after 30 seconds of silence while
   connected. */
s32 net_session_tick(S1 *session, s32 process_incoming) {
    s32 state;
    u32 i;
    S2 *link;
    S3 *main_link;
    s32 result;
    u32 elapsed;

    state = session->state;
    if (state == 2) {
        result = net_session_check_connected();
        if (result != 0) {
            return result;
        }
        if (session->state == state) {
            return 0;
        }
    }

    for (i = 0; i < 2; i++) {
        link = session->links[i];
        if (link != 0 && link->unk4 != 0) {
            result = net_session_update_link(session, link);
            if (result != 0) {
                return result;
            }
        }
    }

    rt_socket_update();

    for (i = 0; i < 2; i++) {
        link = session->links[i];
        if (link != 0 && link->unk4 != 0) {
            result = net_link_receive(link);
            if (result != 0) {
                return result;
            }
            if (process_incoming != 0) {
                result = net_link_process_received(session, link);
                if (result != 0) {
                    return result;
                }
            }
        }
    }

    if (session->state == 8) {
        main_link = session->main_link;
        if (main_link->unk30 != 0) {
            elapsed = 0;
            net_clock_elapsed_ms((u8 *)main_link + 0x28, &elapsed);
            if (elapsed >= 0x7531) {
                return 0xCB2E;
            }
        }
    }
    return 0;
}
