#include "common.h"
#include "pal/global_002234A4.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 p0[0x264];
    s32 mode;
    s32 identifier;
    u8 enabled;
} Type1;

typedef struct {
    u8 p0[0x3C];
    u32 *profile;
    u8 p40[8];
    u8 *entryList;
    u8 p4c[0x14];
    u8 *service;
} Type2;

extern u8 *func_L00_0076F548(u8 *, s32);
extern s32 *func_L00_0070C368(s32 *);
extern void func_L00_0070C8C0(s32, s32);
extern s32 func_L00_0070C410(s32);
extern s32 func_L00_0070C538(s32 *, s32);
extern void func_L00_0070C3E0(s32 *, s32);
extern void *mp_channel_get_info(u8 *, s32);
extern s32 func_L00_00778FF0(s32, u8 *, u32 *, u32 *);

void *mp_session = NULL;

/* Determine whether the selected entry allows the current profile. */
s32 func_L00_00750930(Type1 *object)
{
    s32 workspace[0x470 / sizeof(s32)];
    u32 first;
    u32 second;
    s32 result = 0;
    s32 identifier = object->identifier;
    Type2 *context = mp_session;

    if (identifier >= 0 && identifier != *(s32 *)context->service && object->enabled) {
        s32 selected = identifier;
        u8 *entry;

        if (object->mode == 3) {
            u8 *data = func_L00_0076F548(context->entryList, identifier);
            if (data) {
                func_L00_0070C368(workspace);
                func_L00_0070C8C0((s32)workspace, (s32)data);
                selected = func_L00_0070C538(workspace, func_L00_0070C410(7));
                func_L00_0070C3E0(workspace, 2);
            }
        }
        entry = mp_channel_get_info(context->service, selected);
        if (entry) {
            s32 type = func_L00_00778FF0((s32)context->service, entry + 0x1C, &first, &second);
            u32 *profile = context->profile;

            switch (type) {
                case 1:
                    result = 1;
                    break;
                case 2: {
                    u32 profileId = *profile;
                    s32 allowed = 0;

                    if (profileId == first || profileId == second) {
                        allowed = 1;
                    }
                    result = allowed;
                    break;
                }
                case 4:
                    result = *profile == first;
                    break;
            }
        }
    }

    return result;
}
