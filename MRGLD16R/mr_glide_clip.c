#include "glide.h"

static const float vertex_snap = 524288.0f;

/* declaration spacing (matches the original's numbering) */
extern int clip_decl_pad0;
extern int clip_decl_pad1;
extern int clip_decl_pad2;
extern int clip_decl_pad3;
extern int clip_decl_pad4;
extern int clip_decl_pad5;
extern int clip_decl_pad6;
extern int clip_decl_pad7;
extern int clip_decl_pad8;
extern int clip_decl_pad9;
extern int clip_decl_pad10;
extern int clip_decl_pad11;
extern int clip_decl_pad12;
extern int clip_decl_pad13;
extern int clip_decl_pad14;
extern int clip_decl_pad15;
extern int clip_decl_pad16;
extern int clip_decl_pad17;
extern int clip_decl_pad18;
extern int clip_decl_pad19;
extern int clip_decl_pad20;
extern int clip_decl_pad21;

s32 __fastcall MRRectInViewport(u32 *prim, u32 *xy, u32 *wh)
{
    s16 x;
    s16 y;
    s16 h;
    s16 w;

    x = ((s16 *)xy)[0];
    y = ((s16 *)xy)[1];
    w = ((s16 *)wh)[0];
    h = ((s16 *)wh)[1];
    if (y + h < 0 || MRViewport_clip_height < y || x + w < 0 || MRViewport_clip_width < x)
        return 0;
    *prim &= ~0x100;
    if (y < 0 || MRViewport_clip_height < y + h || x < 0 || MRViewport_clip_width < x + w)
        *prim |= 0x100;
    return 1;
}

void __fastcall cliptest_y0(MR_CLIP_VERT *clip_vert)
{
    if (*(u32 *)&clip_vert->cv_vertex->y > 0x80000000)
        clip_vert->cv_flags |= 8;
}

void __fastcall cliptest_y1(MR_CLIP_VERT *clip_vert)
{
    if (clip_vert->cv_vertex->y >= MRREDraw_viewport->vp_draw_offset.h)
        clip_vert->cv_flags |= 2;
}

void __fastcall cliptest_x0(MR_CLIP_VERT *clip_vert)
{
    if (*(u32 *)&clip_vert->cv_vertex->x > 0x80000000)
        clip_vert->cv_flags |= 1;
}

void __fastcall cliptest_x1(MR_CLIP_VERT *clip_vert)
{
    if (clip_vert->cv_vertex->x >= MRREDraw_viewport->vp_draw_offset.w)
        clip_vert->cv_flags |= 4;
}

/* declaration spacing */
extern int clip_decl_pad22;
extern int clip_decl_pad23;
extern int clip_decl_pad24;
extern int clip_decl_pad25;

MR_CLIP_VERT *__fastcall MRGenerateNewVertex(MR_CLIP_VERT *src0, MR_CLIP_VERT *src1, u32 edge)
{
    float zrat;
    GrVertex *vin;
    GrVertex *dest;
    float tmp;
    MR_CLIP_VERT *dest_vert;
    GrVertex *vout;
    float rat;

    MRClip_free_vert++;
    dest_vert = MRClip_free_vert;
    dest_vert->cv_next = src0->cv_next;
    src0->cv_next = dest_vert;
    dest_vert->cv_vertex = MRFree_grvertex;
    MRFree_grvertex++;
    vout = dest_vert->cv_vertex;
    if (edge & src0->cv_flags) {
        dest_vert->cv_flags = src0->cv_flags;
        vin = src0->cv_vertex;
        dest = src1->cv_vertex;
    } else {
        dest_vert->cv_flags = src1->cv_flags;
        vin = src1->cv_vertex;
        dest = src0->cv_vertex;
    }
    dest_vert->cv_flags |= 0x80000000;
    switch (edge) {
    case 1:
        rat = dest->x / (dest->x - vin->x);
        tmp = dest->z * dest->x;
        zrat = tmp / (tmp - vin->z * vin->x);
        vout->x = 0.0f;
        vout->y = dest->y + (vin->y - dest->y) * rat;
        vout->y += vertex_snap;
        vout->y -= vertex_snap;
        break;
    case 2:
        rat = (MRREDraw_viewport->vp_draw_offset.h - dest->y) / (vin->y - dest->y);
        tmp = (MRREDraw_viewport->vp_draw_offset.h - dest->y) * dest->z;
        zrat = tmp / (tmp - (MRREDraw_viewport->vp_draw_offset.h - vin->y) * vin->z);
        vout->y = MRREDraw_viewport->vp_draw_offset.h;
        vout->x = dest->x + (vin->x - dest->x) * rat;
        vout->x += vertex_snap;
        vout->x -= vertex_snap;
        break;
    case 4:
        rat = (MRREDraw_viewport->vp_draw_offset.w - dest->x) / (vin->x - dest->x);
        tmp = (MRREDraw_viewport->vp_draw_offset.w - dest->x) * dest->z;
        zrat = tmp / (tmp - (MRREDraw_viewport->vp_draw_offset.w - vin->x) * vin->z);
        vout->x = MRREDraw_viewport->vp_draw_offset.w;
        vout->y = dest->y + (vin->y - dest->y) * rat;
        vout->y += vertex_snap;
        vout->y -= vertex_snap;
        break;
    case 8:
        rat = dest->y / (dest->y - vin->y);
        tmp = dest->z * dest->y;
        zrat = tmp / (tmp - vin->z * vin->y);
        vout->x = dest->x + (vin->x - dest->x) * rat;
        vout->x += vertex_snap;
        vout->x -= vertex_snap;
        vout->y = 0.0f;
        break;
    }
    vout->z = dest->z + (vin->z - dest->z) * zrat;
    if (vout->z == 0.0f)
        vout->oow = 1.0f;
    else
        vout->oow = 1.0f / vout->z;
    if (MRPrim_state_textured) {
        vout->tmuvtx[1].sow = dest->tmuvtx[1].sow + (vin->tmuvtx[1].sow - dest->tmuvtx[1].sow) * zrat;
        vout->tmuvtx[1].tow = dest->tmuvtx[1].tow + (vin->tmuvtx[1].tow - dest->tmuvtx[1].tow) * zrat;
    }
    if (MRPrim_state_gouraud) {
        vout->r = dest->r + (vin->r - dest->r) * rat;
        vout->g = dest->g + (vin->g - dest->g) * rat;
        vout->b = dest->b + (vin->b - dest->b) * rat;
        vout->a = dest->a + (vin->a - dest->a) * rat;
    }
    return dest_vert;
}

/* declaration spacing */
extern int clip_decl_pad26;
extern int clip_decl_pad27;
extern int clip_decl_pad28;
extern int clip_decl_pad29;
extern int clip_decl_pad30;
extern int clip_decl_pad31;
extern int clip_decl_pad32;
extern int clip_decl_pad33;
extern int clip_decl_pad34;
extern int clip_decl_pad35;

s32 __fastcall MRPrimClip(u32 edge)
{
    MR_CLIP_VERT *clip_vert;
    MR_CLIP_VERT *new_head;
    MR_CLIP_VERT *new_vert;
    MR_CLIP_TEST clip_test;
    MR_CLIP_VERT *last_in_vert;
    MR_CLIP_VERT *prev_vert;

    for (;;) {
        if (!edge)
            return 1;
        prev_vert = MRClip_head;
        last_in_vert = 0;
        new_head = 0;
        clip_test = MRClip_test[edge];
        clip_test(prev_vert);
        for (clip_vert = prev_vert->cv_next; clip_vert; clip_vert = clip_vert->cv_next) {
            clip_test(clip_vert);
            if ((prev_vert->cv_flags ^ clip_vert->cv_flags) & edge) {
                new_vert = MRGenerateNewVertex(prev_vert, clip_vert, edge);
                if (clip_vert->cv_flags & edge) {
                    new_head = new_vert;
                } else if (new_head) {
                    new_head->cv_next = new_vert;
                    new_head = 0;
                }
                if (!last_in_vert && (MRClip_head->cv_flags & edge) && !(clip_vert->cv_flags & edge))
                    last_in_vert = new_vert;
            }
            prev_vert = clip_vert;
        }
        if (MRPrim_state_triangle && ((MRClip_head->cv_flags ^ prev_vert->cv_flags) & edge)) {
            new_vert = MRGenerateNewVertex(prev_vert, MRClip_head, edge);
            if (!(MRClip_head->cv_flags & edge)) {
                new_head->cv_next = new_vert;
                new_head = 0;
            }
        }
        if (new_head)
            new_head->cv_next = 0;
        if (last_in_vert) {
            MRClip_head = last_in_vert;
            edge >>= 1;
        } else {
            if (MRClip_head->cv_flags & edge) {
                MRClip_head = 0;
                return 0;
            }
            edge >>= 1;
        }
    }
}

#ifdef GAME_DATA    /* the values come from your own DLL: tools/dll_build.py */
MR_CLIP_TEST MRClip_test[9] = {
#include "1000e030.h"
};
#endif
