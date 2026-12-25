/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void kprintf(char *fmt, ...);
extern s32 sce_sif_call_rpc();
extern void net_status_format(s32, s32, void *, void *);
extern void net_status_decode(void *, void *, void *);
extern char D_001941B0[];
extern char D_00194218[];
extern char D_00194318[];
extern s32 D_1AD200;
extern s32 D_1AD380;
extern s32 D_1AD3AC;
extern s32 D_1AD3B0;
typedef struct { char b[0x38]; } Type1;

/* Reads the interface status (command 3), copies the 0x38-byte status record to status, decodes
   the detail payload and formats a message into the text buffer. Returns the service result, or
   -1 when the service is not ready. */
s32 ez_net_ctl_get_status(Type1 *status, s32 text, s32 text_size) {
    s32 *reply = &D_1AD200;
    if (D_1AD3AC == 0) {
        kprintf(D_001941B0, D_00194318);
        kprintf(D_00194218);
        return -1;
    }
    sce_sif_call_rpc(&D_1AD380, 3, 0, 0, 0, reply, 0x180, 0, 0);
    *status = *(Type1 *)((char *)reply + 0x110);
    net_status_decode((char *)reply + 0x10, status, &D_1AD3B0);
    net_status_format(text, text_size, status, &D_1AD3B0);
    return *reply;
}
