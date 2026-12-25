/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 func_01EA7538(void);
extern void net_clock_elapsed_ms(void *arg0, void *arg1);
extern s32 func_01EC49F0(void);
extern s32 func_01EC4AB8(void *arg0, void *arg1);
extern s32 net_link_process_received(void *arg0, void *arg1);
extern s32 func_01EC7140(void *arg0);

typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0x88];
    void *unk94[2];
    void *unk9C;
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

    state = session->unk8;
    if (state == 2) {
        result = func_01EC49F0();
        if (result != 0) {
            return result;
        }
        if (session->unk8 == state) {
            return 0;
        }
    }

    for (i = 0; i < 2; i++) {
        link = session->unk94[i];
        if (link != 0 && link->unk4 != 0) {
            result = func_01EC4AB8(session, link);
            if (result != 0) {
                return result;
            }
        }
    }

    func_01EA7538();

    for (i = 0; i < 2; i++) {
        link = session->unk94[i];
        if (link != 0 && link->unk4 != 0) {
            result = func_01EC7140(link);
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

    if (session->unk8 == 8) {
        main_link = session->unk9C;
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
