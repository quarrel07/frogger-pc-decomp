/* FROGGER.EXE, functions 0x41a090 to 0x41b000. */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "frogger.h"

typedef struct SVEC { s16 x, y, z, pad; } SVEC;

/* 3x3 fixed-point rotation (0x1000 = 1.0) plus translation. */
typedef struct MATRIX {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

#define INIT_MATRIX(mat) \
    (*(u32 *)&(mat)->m[0][0] = 0x1000, *(u32 *)&(mat)->m[0][2] = 0, \
     *(u32 *)&(mat)->m[1][1] = 0x1000, *(u32 *)&(mat)->m[2][0] = 0, (mat)->m[2][2] = 0x1000)

typedef struct VEC { s32 x, y, z, pad; } VEC;

/* 0x128-byte per-player camera. */
typedef struct CAM_128 {
    PTR32(MATRIX) matrix;
    PTR32(VEC) target;
    s32 mode;
    u32 flags;
    s32 player;
    PTR32(u8) entity;
    s32 count;
    SVEC off;
    SVEC look;
    SVEC off_to;
    SVEC look_to;
    s32 turn;
    s32 turn_steps;
    VEC pos;
    MATRIX rot;
    VEC field_74;
    VEC field_84;
    VEC field_94;
    VEC field_a4;
    VEC field_b4[4];
    u32 field_f4[4];
    s32 field_104;
    s32 field_108;
    s32 field_10c;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    s32 field_11c;
    s32 field_120;
    s32 field_124;
} CAM_128;

#define COPY_SVEC(a, b) \
    (*(u32 *)(a) = *(u32 *)(b), (a)->z = (b)->z)

typedef struct LIGHT {
    u32 field_00[6];
    SVEC field_18;
    SVEC field_20;
} LIGHT;

/* 0x2d4-byte per-player record. */
typedef struct PLAYER_2D4 {
    u32 flags;
    s32 field_04;
    u32 field_08[9];
    s32 field_2c;
    u32 field_30[7];
    s32 field_4c;
    u32 field_50[6];
    s32 field_68;
    u32 field_6c[7];
    u32 matrix;        /* +0x88 */
    u32 field_8c[22];
    PTR32(u8) field_e4;
    u32 field_e8;
    PTR32(u8) field_ec;
    u32 field_f0[4];
    u32 field_100;
    u32 field_104[116];
} PLAYER_2D4;

#define STEP_SVEC(c, n) \
    (     t = (c)->off.x, (c)->off.x = t + ((c)->off_to.x - t) / (n), \
     t = (c)->off.y, (c)->off.y = t + ((c)->off_to.y - t) / (n), \
     t = (c)->off.z, (c)->off.z = t + ((c)->off_to.z - t) / (n), \
     t = (c)->look.x, (c)->look.x = t + ((c)->look_to.x - t) / (n), \
     t = (c)->look.y, (c)->look.y = t + ((c)->look_to.y - t) / (n), \
     t = (c)->look.z, (c)->look.z = t + ((c)->look_to.z - t) / (n))

extern u32 g_multiplayer_494760;
extern s32 g_498610;
extern CAM_128 g_Cameras_497120[];
extern PTR32(u8) g_495080[];
extern MATRIX g_MRRot_matrix_X_e_4ab6a0;
extern MATRIX g_4ab6c0;
extern MATRIX g_4ab6e0;
extern u32 g_part_list_count_494764;
extern PTR32(LIGHT) g_Map_general_header_496fd8;
extern PLAYER_2D4 g_players_498650[];
extern PTR32(MATRIX) g_488720;
extern VEC g_Null_vector_475768;
extern s32 g_flag_4950a4;
extern MATRIX g_4ab600;
extern VEC g_Frog_fixed_vectors_46f158[];
extern PTR32(s16) g_499280;
extern u8 g_Game_y_axis_pos_478580[];

void ResetCamera_41a210(CAM_128 *block);
void InitialiseCamera_41a190(CAM_128 *block, u8 *object);
void UpdateCamera_41a370(CAM_128 *c);
void Func_447000(VEC *in, VEC *out);
s32 Func_446f00(s32 angle);
s32 Func_446ee0(s32 angle);
void Func_447660(SVEC *in, VEC *out);
void CreateCameraMatrix_41b000(CAM_128 *cam, VEC *pos);
void ProjectMatrixOntoWorldXZ_427bc0(void *src, MATRIX *out);
void Func_447c70(MATRIX *a, MATRIX *b, MATRIX *out);
s32 GetWorldYQuadrantFromMatrix_427b70(MATRIX *m);
void Func_447ab0(MATRIX *a, MATRIX *b);
void Func_447400(MATRIX *m, SVEC *in, VEC *out);
void Func_4472c0(VEC *a, VEC *b, VEC *out);
void __cdecl MRPointMatrixAtVector_4587d0(void *a, void *b, void *c);

/* FUNCTION 0x0041a090 */
void InitialiseCameras_41a090(void)
{
    u32 i;
    if (g_multiplayer_494760 != 0) {
        InitialiseCamera_41a190(&g_Cameras_497120[g_498610], g_495080[0]);
        i = g_498610;
        g_Cameras_497120[i].player = i;
        ResetCamera_41a210(&g_Cameras_497120[i]);
    } else {
        for (i = 0; i < g_part_list_count_494764; i++) {
            InitialiseCamera_41a190(&g_Cameras_497120[i], g_495080[i]);
            g_Cameras_497120[i].player = i;
            ResetCamera_41a210(&g_Cameras_497120[i]);
        }
    }
    INIT_MATRIX(&g_MRRot_matrix_X_e_4ab6a0);
    INIT_MATRIX(&g_4ab6e0);
    INIT_MATRIX(&g_4ab6c0);
}
/* FUNCTION 0x0041a190 */
void InitialiseCamera_41a190(CAM_128 *block, u8 *object)
{
    block->matrix = PTR_OF(MATRIX *, (*(u32 *)(object + 0x68) + 0xc));
}

/* FUNCTION 0x0041a1b0 */
void ResetCameras_41a1b0(void)
{
    u32 i;

    if (g_multiplayer_494760 != 0) {
        ResetCamera_41a210(&g_Cameras_497120[g_498610]);
    } else {
        for (i = 0; i < g_part_list_count_494764; i++)
            ResetCamera_41a210(&g_Cameras_497120[i]);
    }
}

/* FUNCTION 0x0041a210 */
void ResetCamera_41a210(CAM_128 *block)
{
    block->off.x = 200;
    block->off.y = -400;
    block->off.z = 400;
    block->look.x = 0;
    block->look.y = 100;
    block->look.z = 0;
    COPY_SVEC(&block->off_to, &g_Map_general_header_496fd8->field_18);
    COPY_SVEC(&block->look_to, &g_Map_general_header_496fd8->field_20);
    block->entity = NULL;
    block->turn = 0;
    block->pos.x = 0;
    block->pos.y = 0;
    block->pos.z = 0;
    block->flags = 0;
    block->field_104 = 0;
    block->count = 30;
    block->mode = 3;
    block->target = PTR_OF(VEC *, (g_players_498650[block->player].matrix + 0x14));
    INIT_MATRIX(&block->rot);
    block->field_74.x = 0;
    block->field_74.y = 0;
    block->field_74.z = 0x1000;
    block->field_84.x = 0x1000;
    block->field_84.y = 0;
    block->field_84.z = 0;
    block->field_94.x = 0;
    block->field_94.y = 0;
    block->field_94.z = -0x1000;
    block->field_a4.x = -0x1000;
    block->field_a4.y = 0;
    block->field_a4.z = 0;
}

/* FUNCTION 0x0041a310 */
void UpdateCameras_41a310(void)
{
    u32 i;

    if (g_multiplayer_494760 != 0) {
        UpdateCamera_41a370(&g_Cameras_497120[g_498610]);
    } else {
        for (i = 0; i < g_part_list_count_494764; i++)
            UpdateCamera_41a370(&g_Cameras_497120[i]);
    }
}

/* FUNCTION 0x0041a370 */
void UpdateCamera_41a370(CAM_128 *c)
{
    VEC v1;
    s32 sn;
    PLAYER_2D4 *pl;
    u8 *e;
    VEC look;
    s32 cur;
    MATRIX tmp;
    u32 want;
    MATRIX *m;
    s32 dz;
    s32 n;
    SVEC sv;
    s32 z;
    VEC v;
    u32 dir;
    s32 d;
    s32 dx;
    VEC *row;
    MATRIX tmp2;
    s32 k;
    MATRIX *rot;
    s32 lim;
    s32 rotated;
    s32 x;
    s32 angle;
    s32 a;
    s32 y;
    s32 steps;
    VEC v0;
    s16 t;
    s32 turned;

    pl = &g_players_498650[c->player];
    m = c->matrix;
    switch (c->mode) {
        s32 cs;

    case 0:
        if (pl->field_ec != NULL) {
            ProjectMatrixOntoWorldXZ_427bc0(*(PTR32(u8) *)(*(PTR32(u8) *)(pl->field_ec + 8) + 0x10), &g_4ab600);
            Func_447c70(&c->rot, &g_4ab600, &tmp2);
            rot = &tmp2;
        } else {
            rot = &c->rot;
        }
        e = c->entity;
        if (pl->field_e4 != e) {
            c->count = 0x1e;
            if (pl->field_e4 != NULL) {
                if (e != NULL && (*(u16 *)(e + 0x10) & 8))
                    c->pos.y = 0;
                e = pl->field_e4;
                c->entity = e;
                if (e != NULL && (*(u16 *)(e + 0x10) & 8))
                    c->pos.y = c->matrix->t[1];
                dir = GetWorldYQuadrantFromMatrix_427b70(rot);
                if (*(s16 *)(c->entity + 0x12) >= 0) {
                    want = *(s16 *)(c->entity + 0x12);
                    if (((dir + 1) & 3) == want) {
                        c->turn = 1;
                        c->turn_steps = 1;
                    } else if (((dir - 1) & 3) == want) {
                        c->turn = -1;
                        c->turn_steps = 1;
                    } else if (((dir + 2) & 3) == want) {
                        c->turn = 1;
                        c->turn_steps = 2;
                    }
                } else {
                    want = GetWorldYQuadrantFromMatrix_427b70(rot);
                }
                e = c->entity + want * 0x10;
                COPY_SVEC(&c->off_to, (SVEC *)(e + 0x14));
                COPY_SVEC(&c->look_to, (SVEC *)(e + 0x1c));
            } else {
                if (e != NULL && (*(u16 *)(e + 0x10) & 8)) {
                    c->pos.y = c->target->y;
                    COPY_SVEC(&c->off, &g_Map_general_header_496fd8->field_18);
                    COPY_SVEC(&c->look, &g_Map_general_header_496fd8->field_20);
                }
                c->entity = pl->field_e4;
                COPY_SVEC(&c->off_to, &g_Map_general_header_496fd8->field_18);
                COPY_SVEC(&c->look_to, &g_Map_general_header_496fd8->field_20);
            }
        }
        n = c->count;
        if (n != 0) {
            STEP_SVEC(c, n);
            c->count = n - 1;
        }
        if (!(pl->flags & 0x80) && pl->field_04 == 1) {
            y = pl->field_4c;
            if (pl->flags & 0x20)
                y += (pl->field_2c - y) * (0xf - pl->field_68) / 0xf;
            else
                y += (pl->field_2c - y) * (6 - pl->field_68) / 6;
        } else {
            y = c->target->y;
        }
        y = (y < 0) ? y : 0;
        turned = 0;
        rotated = 0;
        x = c->target->x;
        z = c->target->z;
        if (c->turn > 0) {
            turned = 1;
            angle = (c->turn * 0x400) / 8;
            cs = Func_446f00(angle);
            sn = Func_446ee0(angle);
            g_4ab6e0.m[0][0] = cs;
            g_4ab6e0.m[0][2] = sn;
            g_4ab6e0.m[2][0] = -g_4ab6e0.m[0][2];
            g_4ab6e0.m[2][2] = cs;
            steps = c->turn_steps;
            if (++c->turn > steps * 8) {
                c->turn = 0;
                rotated = 1;
                pl->field_100 = (pl->field_100 + steps) & 3;
            }
        } else if (c->turn < 0) {
            turned = 1;
            angle = (c->turn * 0x400) / 8;
            cs = Func_446f00(angle);
            sn = Func_446ee0(angle);
            g_4ab6e0.m[0][0] = cs;
            g_4ab6e0.m[0][2] = sn;
            g_4ab6e0.m[2][0] = -g_4ab6e0.m[0][2];
            g_4ab6e0.m[2][2] = cs;
            steps = c->turn_steps;
            if (--c->turn < -(steps * 8)) {
                c->turn = 0;
                rotated = 1;
                pl->field_100 = (pl->field_100 - steps) & 3;
            }
        }
        if ((d = c->field_104) != 0) {
            a = c->field_108 + d;
            lim = c->field_10c;
            c->field_108 = a;
            if (d > 0) {
                if (a >= lim)
                    goto stop;
            } else if (a <= lim) {
            stop:
                c->field_104 = 0;
                c->field_108 = lim;
            }
            cs = Func_446f00(c->field_108);
            sn = Func_446ee0(c->field_108);
            c->rot.m[0][0] = cs;
            c->rot.m[1][1] = 0x1000;
            c->rot.m[0][1] = 0;
            c->rot.m[0][2] = sn;
            c->rot.m[1][0] = 0;
            c->rot.m[1][2] = 0;
            c->rot.m[2][0] = -sn;
            c->rot.m[2][1] = 0;
            c->rot.m[2][2] = cs;
        }
        rot = &c->rot;
        if (rotated == 1) {
            Func_447ab0(&g_4ab6e0, rot);
        } else if (turned == 1) {
            Func_447c70(&g_4ab6e0, &c->rot, &tmp);
            rot = &tmp;
        }
        if (pl->field_ec != NULL) {
            ProjectMatrixOntoWorldXZ_427bc0(*(PTR32(u8) *)(*(PTR32(u8) *)(pl->field_ec + 8) + 0x10), &g_4ab600);
            Func_447c70(rot, &g_4ab600, &tmp);
            rot = &tmp;
        }
        ((u32 *)g_488720)[0] = ((u32 *)rot)[0];
        ((u32 *)g_488720)[1] = ((u32 *)rot)[1];
        ((u32 *)g_488720)[2] = ((u32 *)rot)[2];
        ((u32 *)g_488720)[3] = ((u32 *)rot)[3];
        ((u32 *)g_488720)[4] = ((u32 *)rot)[4];
        Func_447660(&c->off, &v0);
        Func_447660(&c->look, &v1);
        e = c->entity;
        if (e != NULL && (*(u16 *)(e + 0x10) & 8))
            y = c->off_to.y;
        if (!(c->flags & 2)) {
            cur = c->pos.y;
            if (y > cur) {
                if (y - cur < 0x18)
                    c->pos.y = y;
                else
                    c->pos.y = cur + 0x18;
            } else if (y < cur) {
                if (cur - y < 0x18)
                    c->pos.y = y;
                else
                    c->pos.y = cur - 0x18;
            }
        }
            cur = c->pos.x;
            if (x > cur) {
                if (x - cur < 5)
                    c->pos.x = x;
                else
                    c->pos.x = cur + ((x - cur) >> 1);
            } else if (x < cur) {
                if (cur - x < 5)
                    c->pos.x = x;
                else
                    c->pos.x = cur - ((cur - x) >> 1);
            }
            cur = c->pos.z;
            if (z > cur) {
                if (z - cur < 5)
                    c->pos.z = z;
                else
                    c->pos.z = cur + ((z - cur) >> 1);
            } else if (z < cur) {
                if (cur - z < 5)
                    c->pos.z = z;
                else
                    c->pos.z = cur - ((cur - z) >> 1);
            }
        if (e == NULL || !(*(u16 *)(e + 0x10) & 8)) {
            m->t[0] = c->pos.x + v0.x;
            m->t[1] = c->pos.y + v0.y;
            m->t[2] = c->pos.z + v0.z;
            look.x = c->pos.x + v1.x;
            look.y = c->pos.y + v1.y;
            look.z = c->pos.z + v1.z;
        } else {
            m->t[0] = c->pos.x + v0.x;
            m->t[1] = c->pos.y;
            m->t[2] = c->pos.z + v0.z;
            look.x = c->pos.x + v1.x;
            look.y = c->look.y;
            look.z = c->pos.z + v1.z;
        }
        CreateCameraMatrix_41b000(c, &look);

        v.x = m->m[0][1];
        v.y = 0;
        v.z = m->m[2][1];
        Func_447000(&v, &v);
        c->field_94.x = v.x;
        c->field_94.y = v.y;
        c->field_94.z = v.z;
        c->field_74.x = g_Null_vector_475768.x - v.x;
        c->field_74.y = g_Null_vector_475768.y - v.y;
        c->field_74.z = g_Null_vector_475768.z - v.z;
        v.x = m->m[0][0];
        v.y = 0;
        v.z = m->m[2][0];
        Func_447000(&v, &v);
        c->field_84.x = v.x;
        c->field_84.y = v.y;
        c->field_84.z = v.z;
        c->field_a4.x = g_Null_vector_475768.x - v.x;
        c->field_a4.y = g_Null_vector_475768.y - v.y;
        c->field_a4.z = g_Null_vector_475768.z - v.z;
        dx = c->field_74.x;
        dz = c->field_74.z;
        if (abs(dx) < abs(dz))
            dir = (dz > 0) ? 0 : 2;
        else
            dir = (dx > 0) ? 1 : 3;
        for (k = 0; k < 4; k++) {
            c->field_f4[k] = dir;
            c->field_b4[k].x = g_Frog_fixed_vectors_46f158[dir].x;
            c->field_b4[k].y = g_Frog_fixed_vectors_46f158[dir].y;
            c->field_b4[k].z = g_Frog_fixed_vectors_46f158[dir].z;
            dir = (dir + 1) & 3;
        }
        break;
    case 2:
        {
            n = --c->count;
            if (n == 0) {
                row = c->target;
                c->mode = 0;
                c->pos.x = row->x;
                c->pos.y = row->y;
                c->pos.z = row->z;
            } else {
                STEP_SVEC(c, n);
            }
        }
        goto common;
    case 3:
        {
            if (c->count >= g_flag_4950a4) {
                c->mode = 2;
                e = pl->field_e4;
                if (e != NULL) {
                    c->entity = e;
                    COPY_SVEC(&c->off_to, (SVEC *)(e + 0x14));
                    COPY_SVEC(&c->look_to, (SVEC *)(e + 0x1c));
                } else {
                    COPY_SVEC(&c->off_to, &g_Map_general_header_496fd8->field_18);
                    COPY_SVEC(&c->look_to, &g_Map_general_header_496fd8->field_20);
                }
            }
        }
    common:
        m->t[0] = c->off.x + c->target->x;
        m->t[1] = c->off.y + c->target->y;
        m->t[2] = c->off.z + c->target->z;
        row = c->target;
        look.x = c->look.x + row->x;
        look.y = c->look.y + row->y;
        look.z = c->look.z + row->z;
        CreateCameraMatrix_41b000(c, &look);
        break;
    }

    if (c->flags & 1) {
        n = Func_446ee0((c->field_118 - c->field_11c) * c->field_120 / c->field_118);
        a = c->field_11c;
        lim = c->field_118;
        sv.x = (c->field_110 * n * a / lim) >> 16;
        n = Func_446ee0((lim - a) * c->field_124 / lim);
        sv.z = 0;
        sv.y = (c->field_114 * c->field_11c * n / c->field_118) >> 16;
        Func_447400(m, &sv, &v);
        m->t[0] += v.x;
        m->t[1] += v.y;
        m->t[2] += v.z;
        if (--c->field_11c == 0)
            c->flags &= ~1;
    }
}

/* FUNCTION 0x0041ae30 */
void ShakeCamera_41ae30(CAM_128 *m, s32 speed, s32 time, s32 delay)
{
    s32 angle = (rand() & 0x1ff) - 0x100;
    m->field_114 = Func_446f00(angle) * speed >> 8;
    m->field_110 = Func_446ee0(angle) * speed >> 8;
    m->field_118 = time;
    m->field_11c = time;
    m->flags |= 1;
    m->field_120 = delay;
    m->field_124 = delay + rand() % (delay >> 3);
}

/* FUNCTION 0x0041aec0 */
void __cdecl SetupCameraYRotation_41aec0(CAM_128 *f)
{
    VEC v;
    s32 d;
    VEC out;
    s32 a;
    s32 b;
    s32 dir;
    MATRIX *m;

    m = &f->rot;
    if (m->m[2][2] > 0xb50) {
        a = 0;
        b = 0x1000;
        dir = 0;
    } else if (m->m[2][2] < -0xb50) {
        b = a = 0x800;
        dir = 2;
    } else if (m->m[0][2] > 0xb50) {
        b = a = 0x400;
        dir = 1;
    } else {
        b = a = 0xc00;
        dir = 3;
    }
    f->field_10c = 0;
    v.x = m->m[0][2];
    v.y = m->m[1][2];
    v.z = m->m[2][2];
    d = (g_Frog_fixed_vectors_46f158[dir].y * v.y + g_Frog_fixed_vectors_46f158[dir].z * v.z + g_Frog_fixed_vectors_46f158[dir].x * v.x) >> 12;
    d = (d > -0x1000) ? d : -0x1000;
    d = (d < 0x1000) ? d : 0x1000;
    d = g_499280[d + 0x1000];
    Func_4472c0(&g_Frog_fixed_vectors_46f158[dir], &v, &out);
    if (out.y > 0) {
        f->field_10c = a;
        f->field_104 = -0x20;
        f->field_108 = d + a;
    } else if (out.y < 0) {
        f->field_104 = 0x20;
        f->field_10c = b;
        f->field_108 = b - d;
    } else {
        f->field_104 = 0;
    }
}

/* FUNCTION 0x0041b000 */
void CreateCameraMatrix_41b000(CAM_128 *cam, VEC *pos)
{
    MRPointMatrixAtVector_4587d0(cam->matrix, pos, g_Game_y_axis_pos_478580);
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
CAM_128 g_Cameras_497120[4];
#endif
