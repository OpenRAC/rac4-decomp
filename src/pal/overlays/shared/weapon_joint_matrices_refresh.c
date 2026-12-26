/* cflags: -G16 */
#include "common.h"
#include "vu0.h"
#include "pal/category_record.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef union {
    vu0_q aligned[11];
    struct {
        u8 pad00[0x2D];
        s8 index;
    } fields;
} Descriptor;

typedef struct {
    u8 pad00[0x1C];
    u8 **table;
} Model;

typedef struct {
    u8 pad00[0x24];
    Model *model;
} Object;

typedef struct {
    vu0_q basis[3];
    vu0_q origin;
} Matrix;

typedef struct {
    u8 pad00[0x660];
    Matrix matrices[5];
    u8 pad7A0[0x2318 - 0x7A0];
    s32 selection;
    u8 pad231C[0x24D0 - 0x231C];
    vu0_q origin;
    u8 pad24E0[0x2EF0 - 0x24E0];
    Object *parent;
} Owner;

s32 weapon_matrix_joint_ids[4] = {0, 2, 3, -1};
extern s32 D_L00_00223260[4];
extern void moby_joint_world_matrix_pal(void *, s32, vu0_q *);

/* Refresh four joint matrices and the fixed reference matrix. */
void weapon_joint_matrices_refresh(Owner *p, Object *obj)
{
    s32 i, j;
    u8 **table;
    Matrix *m;
    if (!obj) obj = p->parent;
    if (p->selection) {
        Descriptor desc = *(Descriptor *)weapon_def_get(p->selection, 0);
        if (desc.fields.index != weapon_matrix_joint_ids[0]) {
            weapon_matrix_joint_ids[0] = desc.fields.index;
        }
    }
    weapon_matrix_joint_ids[3] = 19;
    table = obj->model->table + 1;
    for (j = 0; j < 4; j++) {
        u8 *record = table[weapon_matrix_joint_ids[j]];
        D_L00_00223260[j] = record[record[0] + 4];
    }
    for (i = 0; i < 4; i++) {
        s32 active = D_L00_00223260[i];
        m = &p->matrices[i];
        if (!active) p->origin = m->origin;
        moby_joint_world_matrix_pal(p->parent, weapon_matrix_joint_ids[i], (vu0_q *)m);
    }
    p->origin = 0;
    moby_joint_world_matrix_pal(p->parent, 5, (vu0_q *)&p->matrices[4]);
}
