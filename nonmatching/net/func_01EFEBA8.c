/* Not matching yet: BYTES 1/412 (1 words differ) (tools/try_func.py func_01EFEBA8 --diff). Not part of the build. */
/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

typedef struct Player Player;
typedef struct {
    u8 pad00[0x3C];
    char *(*name)(Player *);
} PlayerMethods;
struct Player {
    u8 pad00[0xB0];
    PlayerMethods *methods;
};
typedef struct {
    Player *members[64];
    char name[0x80];
    s32 count;
} Group;
typedef struct {
    u8 pad00[0x2E0];
    Group groups[64];
} Groups;
typedef struct {
    s32 f0;
    Groups table;
} Registry;

extern s32 func_0011A8A0(const char *, const char *);
extern void func_0011A9EC(char *, const char *);
extern void func_01F0C090(const char *, s32);
extern char D_0019D9E8[];
extern char D_0019DA58[];

/* Adds a player to the group with its name, creating the group in the first free place when there is none. */
s32 func_01EFEBA8(Registry *registry, Player *player) {
    char *name;
    s32 i;
    s32 j;

    if (player == 0) {
        func_01F0C090(D_0019D9E8, 0xC7);
    }
    name = player->methods->name(player);
    if (name == 0) {
        func_01F0C090(D_0019D9E8, 0xCA);
    }
    for (i = 0; i < 64; i++) {
        if (func_0011A8A0(name, registry->table.groups[i].name) == 0) {
            for (j = 0; j < 64; j++) {
                if (registry->table.groups[i].members[j] == 0) {
                    registry->table.groups[i].members[j] = player;
                    registry->table.groups[i].count++;
                    return;
                }
            }
            func_01F0C090(D_0019D9E8, 0xDE);
        } else if (func_0011A8A0(registry->table.groups[i].name, D_0019DA58) == 0) {
            func_0011A9EC(registry->table.groups[i].name, name);
            registry->table.groups[i].members[0] = player;
            registry->table.groups[i].count++;
            *(s32 *)((u8 *)registry + 0xB4) += 1;
            return;
        }
    }
    func_01F0C090(D_0019D9E8, 0xEE);
}
