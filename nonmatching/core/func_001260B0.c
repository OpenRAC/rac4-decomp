/* Not matching yet: BYTES 12/188 (tools/try_func.py func_001260B0 --diff). Not part of the build. */
/* cflags: -fno-opt-stack */
typedef struct mc {
    u32 prev_size;
    u32 size;
    struct mc *fd;
    struct mc *bk;
} *mchunkptr;

extern void func_0011A518(void *, s32, s32);
extern void *func_00124F98(s32, u32);

/* Allocate n * elem_size bytes with 00124F98 and clear them: small chunks inline, larger with 0011A518. */
void *func_001260B0(s32 reent_ptr, u32 n, u32 elem_size) {
    char *mem;
    u32 csz;
    u32 *d;

    mem = func_00124F98(reent_ptr, n * elem_size);
    if (mem == 0) {
        return 0;
    }
    csz = ((mchunkptr)(mem - 8))->size;
    csz &= ~3;
    csz -= 4;
    if (csz <= 36) {
        d = (u32 *)mem;
        if (csz >= 20) {
            *d++ = 0;
            *d++ = 0;
            if (csz >= 28) {
                *d++ = 0;
                *d++ = 0;
                if (csz >= 36) {
                    *d++ = 0;
                    *d++ = 0;
                }
            }
        }
        *d++ = 0;
        *d++ = 0;
        *d = 0;
    } else {
        func_0011A518(mem, 0, csz);
    }
    return mem;
}
