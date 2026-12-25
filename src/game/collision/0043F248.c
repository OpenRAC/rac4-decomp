/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    u8 plane[0x20];
    vu0_q *points;
    u8 pad34[0x25];
    u8 indices[3];
    u8 count;
} Contacts;

typedef struct {
    u8 pad0[0xAC];
    Contacts *contacts;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

extern void func_0043F308(Moby *, s32, void *);
extern void func_0043F8B8(Moby *, u8 *, vu0_q *);

/* v turned by the three rows of m. */
static __inline__ vu0_q vu0_rotate(vu0_q v, const vu0_q *m) {
    vu0_q result;
    __asm__("vmulax.xyzw ACC, %1, %0x" : "+j"(v) : "j"(m[0]));
    __asm__("vmadday.xyzw ACC, %1, %0y" : "+j"(v) : "j"(m[1]));
    __asm__("vmaddaz.xyzw ACC, %1, %0z" : "+j"(v) : "j"(m[2]));
    __asm__("vmaddw.xyzw %0, $vf0, %1w" : "=&j"(result) : "j"(v));
    return result;
}

/* Adds a contact point; from the second on, passes the first pair's difference, turned by the matrix, to
 * func_0043F8B8. Returns the count. */
u32 func_0043F248(Moby *moby, s32 index, void *contact_data) {
    Contacts *contacts = moby->contacts;

    contacts->indices[contacts->count] = index;
    contacts->count++;
    func_0043F308(moby, contacts->count - 1, contact_data);
    if (contacts->count != 1) {
        vu0_q second = contacts->points[contacts->indices[1]];
        vu0_q offset = vu0_sub_xyz(contacts->points[contacts->indices[0]], second);
        vu0_q v;

        v = offset;
        v = vu0_rotate(v, moby->matrix);
        func_0043F8B8(moby, contacts->plane, &v);
    }
    return contacts->count;
}
