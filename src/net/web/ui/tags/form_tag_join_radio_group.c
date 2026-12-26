/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls -fno-inline */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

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
} RadioGroupRegistry;

extern s32 libc_strcmp(const char *, const char *);
extern void assert_fail(const char *, s32);
extern char str_form_tag_cpp[];
extern char str_unset[];

/* Copies a string.
 * FAKEMATCH: only the declaration as an inline function counts here, the calls go to `libc_strcpy` itself. GCC 2.96 marks a
 * call of a function whose body it has read as one that does not throw, and only behind such a call does it fill the
 * slot of the branch in front of the search's next step as the disc has it (bne, not bnel). */
extern inline char *libc_strcpy(char *to, const char *from)
{
    char *start = to;

    while ((*to++ = *from++) != '\0') {
    }
    return start;
}

/* Adds a radio button to the group with its name, creating the group in the first free place
   when there is none. */
s32 form_tag_join_radio_group(RadioGroupRegistry *registry, Player *player) {
    char *name;
    s32 i;
    s32 j;

    if (player == 0) {
        assert_fail(str_form_tag_cpp, 0xC7);
    }
    name = player->methods->name(player);
    if (name == 0) {
        assert_fail(str_form_tag_cpp, 0xCA);
    }
    for (i = 0; i < 64; i++) {
        if (libc_strcmp(name, registry->table.groups[i].name) == 0) {
            for (j = 0; j < 64; j++) {
                if (registry->table.groups[i].members[j] == 0) {
                    registry->table.groups[i].members[j] = player;
                    registry->table.groups[i].count++;
                    return;
                }
            }
            assert_fail(str_form_tag_cpp, 0xDE);
        } else if (libc_strcmp(registry->table.groups[i].name, str_unset) == 0) {
            libc_strcpy(registry->table.groups[i].name, name);
            registry->table.groups[i].members[0] = player;
            registry->table.groups[i].count++;
            *(s32 *)((u8 *)registry + 0xB4) += 1;
            return;
        }
    }
    assert_fail(str_form_tag_cpp, 0xEE);
}
