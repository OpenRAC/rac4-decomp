/* SCES_532.85 near miss.
 * SIZE 440/436. The peer-slot index uses different multiply/address code, and the frame differs.
 * The GP definitions are standalone compilation placeholders. Integration
 * needs to retain existing storage owners. The positional audit is sensitive
 * to the shifted code. Raw PAL peer stride and initial GP values were checked.
 * Reproduce:
 * python3 tools/check_func.py --version pal func_L00_007125E0 nonmatching/pal/l00_multiplayer_menu/func_L00_007125E0.c --diff
 */
#include "common.h"
#include "pal/global_002234A4.h"

typedef struct {
    s32 id;
    u8 active;
    u8 pad05[3];
    s32 f08;
    s32 f0C;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} MenuPeerSlot;

extern MenuPeerSlot D_003B1738[5];

typedef struct {
    u8 pad0[0x1C];
    s32 id;
} ProfileMember;

typedef struct {
    s32 f0;
    s32 count;
    ProfileMember **members;
} ProfileMemberGroup;

typedef struct {
    u8 pad0[0x3D0];
    u8 groups_loaded;
    u8 pad3D1[3];
    s32 group_index;
    u8 pad3D8[0x10];
    ProfileMemberGroup groups[2];
} MenuProfile;

extern char D_002234B8[];
extern s32 D_L00_00220B08, D_L00_00220B04;
s32 D_L00_00220BD8 = 0;
u32 D_L00_00220BE0 = (u32)-1;
u32 D_L00_00220BE4 = (u32)-1;
u8 D_L00_00220BE8 = 0;

extern char *func_0011A9EC(char *destination, const char *source);
extern s32 func_L00_007121B8(s32 id);
extern s32 func_L00_00712568(s32 id, u32 first, u32 second, s32 with_text, const char *text);

static inline ProfileMemberGroup *current_group(MenuProfile *profile)
{
    ProfileMemberGroup *group = NULL;

    if (profile->groups_loaded && profile->group_index >= 0) {
        group = &profile->groups[profile->group_index];
    }
    return group;
}

static inline s32 contains_member(ProfileMemberGroup *group, s32 id)
{
    s32 found = 0;

    if (group != NULL) {
        s32 i;
        s32 count = group->count;
        ProfileMember **members;
        if (count < 1) return found;
        members = group->members;
        for (i = 0; i < count; i++) {
            if (members[i]->id == id) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

s32 func_L00_007125E0(u32 first, u32 second, s32 with_text, const char *text)
{
    s32 i;

    D_L00_00220BD8 = 2;
    D_L00_00220BE0 = first;
    D_L00_00220BE4 = second;
    D_L00_00220BE8 = with_text;
    if (with_text != 0) {
        func_0011A9EC(D_002234B8, text);
    } else {
        D_002234B8[0] = 0;
    }

    for (i = 1; i < 5; i++) {
        s32 id = *(s32 *)((s32)D_003B1738 + i * (s32)sizeof(MenuPeerSlot));
        if (id == -1) {
            continue;
        }
        if (first == D_L00_00220B08 && second == D_L00_00220B04) {
            MenuProfile *profile = *(MenuProfile **)((u8 *)D_002234A4 + 0x3C);
            if (profile != NULL) {
                s32 found = contains_member(current_group(profile), id);
                if (!found) {
                    func_L00_007121B8(id);
                }
            }
        }
        func_L00_00712568(id, first, second, with_text, text);
    }
    return 1;
}
