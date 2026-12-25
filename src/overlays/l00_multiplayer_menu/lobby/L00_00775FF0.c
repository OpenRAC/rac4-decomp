#include "common.h"
#include "pal/global_002234A4.h"
#include "names/core.h"
#include "names/level_00.h"
extern void *mp_session;

typedef struct MenuRowList {
    u8 pad00[4];
    s32 f4;
    u32 f8;
} MenuRowList;

typedef struct InboxCommand {
    u8 pad00;
    u8 f1;
    u8 pad02[2];
    u32 state;
    MenuRowList *rows;
    u32 result;
} InboxCommand;

extern char D_004C1770[];
extern char D_004C17C0[];

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_0076CD18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 func_L00_0076CDB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_L00_0076CE28(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 func_L00_0076CED0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_L00_00775120(s32 *arg0);
extern s32 func_L00_00775530(u8 *request);
extern void func_L00_00775600(MenuRowList *arg0);
extern void *func_L00_007756B0(MenuRowList *arg0, u32 arg1);
extern void func_L00_007762B8(s32 a0, s32 a1, s32 arg2, InboxCommand *arg3);
extern s32 func_L00_007763A8(s32 a1, s32 a2, s32 a3, char *a4);
extern void func_L00_00776560(s32 unused0, s32 unused1, s32 flag, InboxCommand *ctx);
extern s32 func_L00_00776288(s32 unused0, void *result, s32 unused2, InboxCommand *context);
extern void func_L00_007763B8();

/* Steps the inbox command state machine: builds the message paths and queues each request. */
void func_L00_00775FF0(InboxCommand *cmd)
{
    s32 *user = *(s32 **)((u8 *)mp_session + 0x34);
    s32 service = *(s32 *)((u8 *)mp_session + 0x40);
    s32 id = *user;
    s8 path[0x80];

    switch (cmd->state) {
    case 0:
        libc_sprintf(path, D_004C17C0, id);
        cmd->f1 = 0;
        cmd->result = func_L00_0076CED0(service, (s32)path, (s32)func_L00_00776288, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 7;
        }
        break;
    case 1:
        func_L00_00775600(cmd->rows);
        cmd->state = 4;
        break;
    case 2:
        libc_sprintf(path, D_004C17C0, id);
        cmd->result = func_L00_0076CDB0(service, (s32)path, (s32)func_L00_007763A8, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 8;
        }
        break;
    case 3: {
        s32 count = cmd->rows->f4;

        libc_sprintf(path, D_004C17C0, *user);
        cmd->result = func_L00_0076CE28(service, (s32)path, id, (s32)cmd->rows, count,
                                        (s32)func_L00_007762B8, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 9;
        }
        break;
    }
    case 4:
        libc_sprintf(path, D_004C1770, *user);
        cmd->result = func_L00_0076CED0(service, (s32)path, (s32)func_L00_007763B8, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 10;
        }
        break;
    case 6: {
        u32 i = 0;

        if (cmd->rows->f8 != 0) {
            do {
                if (func_L00_00775530(func_L00_007756B0(cmd->rows, i))) {
                    cmd->state = 2;
                }
                i += 1;
            } while (i < cmd->rows->f8);
        }
        break;
    }
    case 5:
        libc_sprintf(path, D_004C17C0, *user);
        cmd->result = func_L00_0076CD18(service, (s32)path, (s32)cmd->rows, cmd->rows->f4,
                                        (s32)func_L00_00776560, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            u32 i = 0;
            s32 *row;

            if (cmd->rows->f8 != 0) {
                do {
                    row = func_L00_007756B0(cmd->rows, i);
                    if (*row & 2) {
                        func_L00_00775120(row);
                    }
                    i += 1;
                } while (i < cmd->rows->f8);
            }
            cmd->state = 11;
        }
        break;
    }
}
