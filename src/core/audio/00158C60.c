#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s64 f8;
} Record;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_printf(const char *fmt,...);
extern void func_00126E20(s32);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);
extern s32 sce_sif_check_stat_rpc(void *p);
extern s32 func_00157F98(void);
extern void snd_prepare_reply_buffer(u8 *arg0, s32 arg1);
extern void snd_commit_queued_command(void);

extern char D_001A47F0[];
extern char D_001A4C10[];
extern char D_001A4C38[];
extern char D_001A4C98[];
extern s32 D_001BD700[], D_001BE700[];
extern Record D_001BF700[], D_001C0700[];
extern u8 D_001BD480[];
extern u8 D_001BD4C0[];

u32 *snd_reply_buffer = 0;
s32 *D_0021DCC8[2] = { D_001BD700, D_001BE700 };
s32 D_0021DCD0[2] = { 0xFFC, 0xFFC };
Record *D_0021DCD8[2] = { D_001BF700, D_001C0700 };
s32 D_0021DCE8 = 0;
s32 D_0021DCEC = 0;
s32 D_0021DD20 = 0;

/* Appends a message (id, size, payload) to the active send buffer, waiting for D_0021DCD0; with nothing queued it sends an empty request instead. */
void func_00158C60(s32 id, s32 size, void *data, s32 value, s64 extra) {
    s32 restore = 0;
    s32 len;
    s32 waits;
    s32 i;
    u8 *p;

    if (!D_0021DCEC && !snd_reply_buffer && !size && !value) {
        snd_prepare_reply_buffer(D_001BD4C0, 1);
        while (sce_sif_check_stat_rpc(D_001BD480) != 0) {
            if (!D_0021DD20)
                libc_printf(D_001A47F0);
            func_00157F98();
            func_00126E20(0);
        }
        sce_sif_call_rpc(D_001BD480, id, 1, 0, 0, D_001BD4C0, 0xC, 0, 0);
        return;
    }
    len = size + 4;
    waits = 0;
    if (len & 3)
        len += 4 - len % 4;
    if (len > 0x200) {
        libc_printf(D_001A4C10);
        for (;;) {}
    }
    while (*D_0021DCC8[D_0021DCE8] == 0x100 || D_0021DCD0[D_0021DCE8] < len) {
        if (D_0021DCEC) {
            D_0021DCEC = 0;
            restore = 1;
        }
        func_00157F98();
        if (waits == 1 && !D_0021DD20)
            libc_printf(D_001A4C38, D_0021DCE8, *D_0021DCC8[D_0021DCE8]);
        waits++;
    }
    if (waits && !D_0021DD20)
        libc_printf(D_001A4C98, waits);
    if (restore)
        D_0021DCEC = 1;
    p = (u8 *)D_0021DCC8[D_0021DCE8] - (D_0021DCD0[D_0021DCE8] - 0x1000);
    *(s16 *)p = id;
    p += 2;
    *(s16 *)p = size;
    p += 2;
    if (id != 0x68) {
        for (i = 0; i < size; i++)
            p[i] = ((u8 *)data)[i];
    } else {
        for (i = 0; i < 0xC; i++)
            p[i] = ((u8 *)data)[i];
        libc_memcpy(p + 0xC, *(u8 **)((u8 *)data + 0xC), *(s32 *)((u8 *)data + 8));
    }
    D_0021DCD0[D_0021DCE8] -= len;
    *(s32 *)(*D_0021DCC8[D_0021DCE8] * 16 + (s32)D_0021DCD8[D_0021DCE8]) = value;
    D_0021DCD8[D_0021DCE8][*D_0021DCC8[D_0021DCE8]].f8 = extra;
    snd_commit_queued_command();
}
