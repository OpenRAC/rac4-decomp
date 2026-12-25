#include "ui_object.h"
#include "names/core.h"

extern char D_00220B20[];
extern char D_00220B28[];
extern char D_00220B38[];
extern s32 libc_strncmp(char *, char *, s32);
extern void func_005024D0(char *arg0, s32 *arg1, u32 *arg2);
extern char *func_00502510(char *, s32, s32, s32, s32, s32);
extern char *func_00502DB8(char *, s32, s32, s32);
extern char *func_00502FE0(char *, s32, s32, s32);
extern char *func_005033D0(char *, s32, s32, s32);

/* Loads the sections that follow an element: groups, texts, sprites, models and text boxes,
   until an end marker or an action section (which it loads as actions). */
char *func_00503708(char *data, s32 stop_at_marker, s32 is_root, s32 id_base, s32 parent, s32 flags, s32 attach)
{
    s32 type;
    u32 count;
    u32 i;

    type = 0;
    count = 0;
    do {
        if (libc_strncmp(D_00220B20, data, 7) == 0)
            break;
        if (libc_strncmp(D_00220B28, data, 15) == 0)
            break;
        if (libc_strncmp(D_00220B38, data, 15) == 0)
            break;
        func_005024D0(data, &type, &count);
        if (type == 9)
            break;
        data += 4;
        if (type == 5 && stop_at_marker == 0)
            break;
        for (i = 0; i < count && data != 0; i++) {
            switch (type) {
            case 4:
            case 5:
                data = func_00502510(data, is_root, id_base, parent, flags, attach);
                break;
            case 1:
                data = (char *)func_005031D0((u8 *)data, id_base, parent, (u32)flags);
                break;
            case 2:
                data = func_00502FE0(data, id_base, parent, flags);
                break;
            case 3:
                data = (char *)func_00502A88((u8 *)data, id_base, parent, (u32)flags);
                break;
            case 9:
                data = func_005033D0(data - 4, id_base, parent, flags);
                break;
            case 10:
                data = func_00502DB8(data, id_base, parent, flags);
                break;
            default:
                data = 0;
                break;
            }
        }
    } while (data != 0);
    return data;
}
