/* cflags: -fmove-all-movables */
#include "common.h"

typedef struct PlayerSlot {
    s32 id;
    u8 pad4[0x28];
} PlayerSlot;

typedef struct Member {
    u8 pad0[0x1C];
    s32 id;
} Member;

typedef struct MemberList {
    s32 f0;
    s32 count;
    Member **members;
} MemberList;

typedef struct Room {
    u8 pad0[0x3D0];
    u8 open;
    u8 pad3D1[3];
    s32 current;
    u8 pad3D8[0x10];
    MemberList lists[1];
} Room;

typedef struct Session {
    u8 pad0[0x3C];
    Room *room;
} Session;

s32 D_00220B18 = 0;
s32 D_00220B20 = 0xffffffff;
s32 D_00220B24 = 0xffffffff;
u8 D_00220B28 = 0;
extern s32 D_00220A54;
extern s32 D_00220A58;
extern Session *D_002233A4;
extern char D_002233B8;
extern PlayerSlot D_003B1738[];
extern char *func_0011A9EC(char *, const char *);
extern void func_L00_0070E398(s32);
extern void func_L00_0070E748(s32, s32, s32, s32, const char *);

static __inline__ u8 is_member(s32 id) {
    Room *room = D_002233A4->room;
    MemberList *list;
    s32 found = 0;
    s32 i;

    if (room != NULL) {
        list = NULL;
        if (room->open != 0 && room->current >= 0) {
            list = &room->lists[room->current];
        }
        if (list != NULL) {
            for (i = 0; i < list->count; i++) {
                if (list->members[i]->id == id) {
                    found = 1;
                    break;
                }
            }
        }
    }
    return found;
}

/* Records the message being sent with its sender's name and passes it on to every occupied slot after
   the first, adding slots not yet in the current list when the sender is the local player. */
s32 func_L00_0070E7C0(s32 sender, s32 target, s32 kind, const char *name) {
    s32 i;

    D_00220B18 = 2;
    D_00220B20 = sender;
    D_00220B24 = target;
    D_00220B28 = kind;
    if (kind != 0) {
        func_0011A9EC(&D_002233B8, name);
    } else {
        D_002233B8 = 0;
    }
    for (i = 1; i < 5; i++) {
        s32 id = D_003B1738[i].id;

        if (id == -1) {
            continue;
        }
        if (sender == D_00220A58 && target == D_00220A54 && D_002233A4->room != NULL && !is_member(id)) {
            func_L00_0070E398(id);
        }
        func_L00_0070E748(id, sender, target, kind, name);
    }
    return 1;
}
