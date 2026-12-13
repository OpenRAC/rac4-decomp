/* cflags: @ee296 -O2 -G0 */
#include "pal/net_room.h"

typedef struct { u16 f0; u8 f2; } Msg;
typedef struct { u32 f0; u32 f4; char _p8[0xC]; void *f14; } Buf;

extern void *func_0011A518(void *, s32, s32);
extern void func_01ED3B08(void *);

s32 func_01ED1C78__pal(void *arg0, s32 arg1, s32 arg2, Msg *arg3) {
    NetRoom *obj;
    u16 *row;
    u16 *p;
    u8 *slot;
    u16 key;
    u32 i;
    u32 n;
    u32 j;
    Buf buf;

    obj = func_01ED2458(arg0);
    if (obj == NULL) {
        return 8;
    }
    row = func_01ED0BE0__pal(arg0, arg3->f2);
    if (row == NULL) return 8;
    {
        i = 0;
        n = obj->stride;
        if (n != 0) {
            key = arg3->f0;
            p = row;
            slot = obj->slots;
            do {
                if (key == *p || key == *(u16 *)(slot + 8)) {
                    *p = -2;
                    *(u16 *)(slot + 8) = -2;
                    func_01ED3B08(*(void **)(slot + 4));
                    if (obj->notify == NULL) {
                        return 8;
                    }
                    j = 0;
                    for (;;) {
                        if (j >= obj->lookupCount) {
                            return 8;
                        }
                        if (*(u16 *)((u8 *)obj->lookup + j * 2) == arg3->f0) {
                            break;
                        }
                        j++;
                    }
                    func_0011A518(&buf, 0, 0x18);
                    buf.f4 = j;
                    buf.f14 = obj->f4C;
                    (void)obj->notify(&buf);
                    return 8;
                }
                slot += 12;
                p++;
                i++;
            } while (i < n);
        }
    }
    return 8;
}
