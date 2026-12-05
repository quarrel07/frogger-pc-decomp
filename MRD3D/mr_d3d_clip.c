#include "d3d.h"

s32 __fastcall MRRectInViewport(u32 *prim, u32 *xy, u32 *wh);

void __fastcall cliptest_y0(MR_CLIP_VERT *clip_vert)
{
    if (*(u32 *)&clip_vert->cv_vertex->sy > 0x80000000)
        clip_vert->cv_flags |= 8;
}

void __fastcall cliptest_y1(MR_CLIP_VERT *clip_vert)
{
    if (clip_vert->cv_vertex->sy >= MRREDraw_viewport->vp_disp_inf.h)
        clip_vert->cv_flags |= 2;
}

void __fastcall cliptest_x0(MR_CLIP_VERT *clip_vert)
{
    if (*(u32 *)&clip_vert->cv_vertex->sx > 0x80000000)
        clip_vert->cv_flags |= 1;
}

void __fastcall cliptest_x1(MR_CLIP_VERT *clip_vert)
{
    if (clip_vert->cv_vertex->sx >= MRREDraw_viewport->vp_disp_inf.w)
        clip_vert->cv_flags |= 4;
}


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

#ifdef D3D_RAMP
#else
extern int d3d_clip_B_0;
extern int d3d_clip_B_1;
#endif

MR_CLIP_VERT *__fastcall MRGenerateNewVertex(MR_CLIP_VERT *src0, MR_CLIP_VERT *src1, u32 edge)
{
#ifdef D3D_RAMP
    s32 irat;
    MR_CVEC *vocv;
    D3DTLVERTEX *vout;
    MR_CVEC *dcv;
    MR_CLIP_VERT *dest_vert;
    float rat;
    D3DTLVERTEX *vin;
    D3DTLVERTEX *dest;
    float tmp;
    float zrat;
    MR_CVEC *vicv;
#else
    float zrat;
    MR_CVEC *dcv;
    MR_CVEC *vocv;
    MR_CVEC *vicv;
    s32 irat;
    MR_CLIP_VERT *dest_vert;
    D3DTLVERTEX *vin;
    D3DTLVERTEX *vout;
    float tmp;
    float rat;
    D3DTLVERTEX *dest;
#endif

    MRClip_free_vert++;
    dest_vert = MRClip_free_vert;
    dest_vert->cv_next = src0->cv_next;
    src0->cv_next = dest_vert;
    dest_vert->cv_vertex = MRFree_vertex;
    MRFree_vertex++;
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
    if (dest->sz == 0.0f)
        dest->sz = 1.0f;
    if (vin->sz == 0.0f)
        vin->sz = 1.0f;
    dest_vert->cv_flags |= 0x80000000;
    switch (edge) {
    case 1:
        rat = dest->sx / (dest->sx - vin->sx);
        tmp = dest->sz * dest->sx;
        zrat = tmp / (tmp - vin->sz * vin->sx);
        vout->sx = 0.0f;
        vout->sy = dest->sy + (vin->sy - dest->sy) * rat;
        break;
    case 2:
        rat = (MRREDraw_viewport->vp_draw_offset.h - dest->sy) / (vin->sy - dest->sy);
        tmp = (MRREDraw_viewport->vp_draw_offset.h - dest->sy) * dest->sz;
        zrat = tmp / (tmp - (MRREDraw_viewport->vp_draw_offset.h - vin->sy) * vin->sz);
        vout->sy = MRREDraw_viewport->vp_draw_offset.h;
        vout->sx = dest->sx + (vin->sx - dest->sx) * rat;
        break;
    case 4:
        rat = (MRREDraw_viewport->vp_draw_offset.w - dest->sx) / (vin->sx - dest->sx);
        tmp = (MRREDraw_viewport->vp_draw_offset.w - dest->sx) * dest->sz;
        zrat = tmp / (tmp - (MRREDraw_viewport->vp_draw_offset.w - vin->sx) * vin->sz);
        vout->sx = MRREDraw_viewport->vp_draw_offset.w;
        vout->sy = dest->sy + (vin->sy - dest->sy) * rat;
        break;
    case 8:
        rat = dest->sy / (dest->sy - vin->sy);
        tmp = dest->sy * dest->sz;
        zrat = tmp / (tmp - vin->sy * vin->sz);
        vout->sx = dest->sx + (vin->sx - dest->sx) * rat;
        vout->sy = 0.0f;
        break;
    }
    vout->sz = dest->sz + (vin->sz - dest->sz) * zrat;
    if (MRPrim_state_textured) {
        if (!(*(u32 *)&vout->sz & 0x7fffffff))
            vout->rhw = 1.0f;
        else
            vout->rhw = 1.0f / vout->sz;
        vout->tu = dest->tu + (vin->tu - dest->tu) * zrat;
        vout->tv = dest->tv + (vin->tv - dest->tv) * zrat;
    }
#ifdef D3D_RAMP
    else {
        vout->tu = dest->tu;
        vout->tv = dest->tv;
    }
#endif
    if (MRPrim_state_gouraud) {
        vocv = (MR_CVEC *)&vout->color;
        irat = (s32)(rat * 65536.0f);
        dcv = (MR_CVEC *)&dest->color;
        vicv = (MR_CVEC *)&vin->color;
        vocv->r = (u8)((((s32)vicv->r - (s32)dcv->r) * irat >> 16) + dcv->r);
        vocv->g = (u8)((((s32)vicv->g - (s32)dcv->g) * irat >> 16) + dcv->g);
        vocv->b = (u8)((((s32)vicv->b - (s32)dcv->b) * irat >> 16) + dcv->b);
        vocv->a = (u8)((((s32)vicv->a - (s32)dcv->a) * irat >> 16) + dcv->a);
    } else {
        vout->color = dest->color;
    }
    return dest_vert;
}

s32 __fastcall MRPrimClip(u32 edge)
{
    MR_CLIP_VERT *prev_vert;
    MR_CLIP_VERT *last_in_vert;
    MR_CLIP_VERT *new_vert;
    MR_CLIP_VERT *new_head;
    MR_CLIP_VERT *clip_vert;

    for (;;) {
        if (!edge)
            return 1;
        prev_vert = MRClip_head;
        last_in_vert = 0;
        new_head = 0;
        MRClip_test[edge](prev_vert);
        for (clip_vert = prev_vert->cv_next; clip_vert; clip_vert = clip_vert->cv_next) {
            MRClip_test[edge](clip_vert);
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

MR_CLIP_TEST MRClip_test[9] = { 0, cliptest_x0, cliptest_y1, 0, cliptest_x1, 0, 0, 0, cliptest_y0 };
