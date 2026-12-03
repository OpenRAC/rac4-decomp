/* Not matching yet: BYTES 83/252 (tools/try_func.py func_L00_0052ACF0 --diff). Not part of the build. */
/* cflags: @ee29 -O2 -G0 */
typedef struct {
    s32 unk0;
    s32 *unk4;
    s32 unk8;
    s32 unkC;
} Type;

extern void *func_004FAD00(void *, s32, s32);

s32 func_L00_0052ACF0(Type *obj, s32 val, s32 idx) {
    s32 *p;
    s32 *arr;
    s32 i;

    if (obj->unk0 + 1 >= obj->unkC) {
        p = func_004FAD00(obj->unk4, obj->unkC * 8, obj->unkC * 4);
        if (p == 0) {
            return 0;
        }
        obj->unk4 = p;
        obj->unkC *= 2;
    }
    if (idx < obj->unk0) {
        arr = obj->unk4;
        if (idx >= 0) {
            for (i = obj->unk0; i > idx; i--) {
                arr[i] = arr[i - 1];
            }
            p = arr + idx;
        } else {
            p = arr + obj->unk0;
        }
    } else {
        p = obj->unk4 + obj->unk0;
    }
    *p = val;
    obj->unk8 = 0;
    obj->unk0++;
    return obj->unk0;
}
