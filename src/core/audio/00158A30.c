#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

u32 *snd_reply_buffer = 0;
s32 D_0021DD20 = 0;
extern s32 D_001BD700[];
extern s32 D_001BE700[];
s32 *D_0021DCC8[2] = { D_001BD700, D_001BE700 };
s32 D_0021DCE8 = 0;
s32 D_0021DCEC = 0;
extern u8 D_001BD500[];
extern u8 D_001BD50C[];
extern s32 D_001BD4C0[];
extern u8 D_001BD480[];
extern char D_001A4BC8[];
extern char D_001A47F0[];

extern s32 libc_printf(const char *fmt, ...);
extern void libc_memcpy(void *, void *, s32);
extern s32 func_00157F98(void);
extern void func_00126E20(s32);
extern void snd_prepare_reply_buffer(void *, s32);
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_00158198(void);
extern void func_00158FF8(void);

/* Sends one sound server command and waits for its reply, which it returns. Command 0x68 copies
   a 12-byte header and then appends the block it points to; queued commands are sent afterwards. */
s32 func_00158A30(s32 cmd, s32 len, void *data) {
    s32 i;
    s32 result;

    if (cmd != 0x68) {
        for (i = 0; i < len; i++) D_001BD500[i] = ((u8 *)data)[i];
    } else {
        if ((u32)(((s32 *)data)[2] + 0xC) > 0x200) {
            libc_printf(D_001A4BC8);
            for (;;) ;
        }
        for (i = 0; i < 0xC; i++) D_001BD500[i] = ((u8 *)data)[i];
        libc_memcpy(D_001BD50C, ((void **)data)[3], ((s32 *)data)[2]);
    }
    while (snd_reply_buffer != 0) {
        func_00157F98();
        func_00126E20(0);
    }
    snd_prepare_reply_buffer(D_001BD4C0, 1);
    while (sce_sif_check_stat_rpc(D_001BD480) != 0) {
        if (D_0021DD20 == 0) libc_printf(D_001A47F0);
        func_00157F98();
        func_00126E20(0);
    }
    if (len != 0) {
        sce_sif_call_rpc(D_001BD480, cmd, 1, D_001BD500, len, D_001BD4C0, 0xC, 0, 0);
    } else {
        sce_sif_call_rpc(D_001BD480, cmd, 1, 0, 0, D_001BD4C0, 0xC, 0, 0);
    }
    do {} while (func_00158198() == 0);
    result = D_001BD4C0[1];
    if (*D_0021DCC8[D_0021DCE8] != 0 && D_0021DCEC == 0) func_00158FF8();
    return result;
}
