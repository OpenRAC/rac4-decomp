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

typedef struct MessageCommand {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[3];
    s32 f14;
    s32 f18;
    u32 state;
    MenuRowList *rows;
    u32 result;
    u32 index;
    u8 f2C;
    u8 pad2D[3];
    s32 f30;
} MessageCommand;

extern char D_004C17E8[];
extern char D_004C1808[];
extern char D_00221860[];

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_0076CD18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 func_L00_0076CDB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_L00_0076CE28(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 func_L00_0076CED0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_L00_00775120(s32 *arg0);
extern void func_L00_00775200(s32 *arg0, u8 *arg1);
extern s32 func_L00_00775530(u8 *request);
extern void func_L00_00775600(MenuRowList *arg0);
extern void *func_L00_007756B0(MenuRowList *arg0, u32 arg1);
extern void func_L00_00775C40(s32 unused0, u8 *arg1, s32 unused2, u8 *arg3);
extern void func_L00_00775CF0(s32 a0, s32 a1, s32 arg2, void *arg3);
extern void func_L00_00775E00(s32 u0, s32 u1, s32 u2, u8 *a3);
extern void func_L00_00775E10(s32 unused, void *source, s32 skip, u8 *record);
extern void func_L00_00775EE0(s32 unused0, s32 unused1, s32 flag, void *ctx);

/* Steps the outbox command state machine: builds the message paths and queues each request. */
void func_L00_007758F8(MessageCommand *cmd)
{
    s32 *user = *(s32 **)((u8 *)mp_session + 0x34);
    s32 service = *(s32 *)((u8 *)mp_session + 0x40);
    s32 id = *user;
    s8 path[0x80];

    switch (cmd->state) {
    case 0:
        libc_sprintf(path, D_004C17E8, id);
        cmd->f14 = -1;
        cmd->f10 = 0;
        cmd->f30 = 0;
        cmd->result = func_L00_0076CED0(service, (s32)D_00221860, (s32)func_L00_00775C40, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 7;
        }
        break;
    case 1:
        func_L00_00775600(cmd->rows);
        cmd->f18 = 0;
        cmd->state = 2;
        break;
    case 2:
        libc_sprintf(path, D_004C1808, id, cmd->f18);
        cmd->result = func_L00_0076CDB0(service, (s32)path, (s32)func_L00_00775E00, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 8;
        }
        break;
    case 3: {
        s32 count = cmd->rows->f4;

        libc_sprintf(path, D_004C1808, id, cmd->f14);
        cmd->result = func_L00_0076CE28(service, (s32)path, id, (s32)cmd->rows, count,
                                        (s32)func_L00_00775CF0, (s32)cmd);
        if (cmd->result != 0xFFFFFFFF) {
            cmd->state = 9;
        }
        break;
    }
    case 4: {
        s32 *row = 0;
        s32 found = 0;

        if (cmd->index < cmd->rows->f8) {
            do {
                row = func_L00_007756B0(cmd->rows, cmd->index);
                if (*row == 0) {
                    cmd->index++;
                } else {
                    found = 1;
                }
            } while (!found && cmd->index < cmd->rows->f8);
        }
        if (found) {
            func_L00_00775200(row, (u8 *)path);
            cmd->f2C = 0;
            cmd->result = func_L00_0076CED0(service, (s32)path, (s32)func_L00_00775E10, (s32)cmd);
            if (cmd->result != 0xFFFFFFFF) {
                cmd->state = 10;
            }
        } else {
            cmd->state = 6;
        }
        break;
    }
    case 6: {
        u32 i = 0;
        s32 *row;

        if (cmd->rows->f8 != 0) {
            do {
                row = func_L00_007756B0(cmd->rows, i);
                if (*row != 0 && func_L00_00775530((u8 *)row)) {
                    cmd->state = 2;
                    cmd->f18 = cmd->f14 ^ 1;
                }
                i += 1;
            } while (i < cmd->rows->f8);
        }
        break;
    }
    case 5: {
        s32 count = cmd->rows->f4;

        cmd->f14 = cmd->f18;
        libc_sprintf(path, D_004C1808, *user, cmd->f18);
        cmd->result = func_L00_0076CD18(service, (s32)path, (s32)cmd->rows, count,
                                        (s32)func_L00_00775EE0, (s32)cmd);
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
}
