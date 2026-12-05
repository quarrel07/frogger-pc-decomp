#include "d3d_ramprender.h"

void __fastcall MRRequestStateChanges(u32 prim_code, s32 tpage)
{
    MR_D3D_TPAGE *d3d_tpage;

    MROT_current_prim = prim_code & 0xffff0000;
    MRD3D_states[1] = 0;
    if (MRPrim_state_gouraud)
        MRD3D_states[0] = 2;
    else
        MRD3D_states[0] = 1;
    if (MRPrim_state_textured) {
        MRPrim_current_tpage = tpage;
        d3d_tpage = &MRD3DTPage[tpage & 0xff];
        if (MROT_current_prim & 0x100000) {
            if (MRDisplay_ptr->di_disp_data->dd_bitdepth == 8)
                MRD3D_states[3] = 7;
            else
                MRD3D_states[3] = 1;
        } else {
            MRD3D_states[3] = 2;
        }
        if (d3d_tpage->tp_tpage.tp_flags & 2)
            MRD3D_states[1] = 1;
        if ((MROT_current_prim & 0x80000) || !(MRDisplay_ptr->di_active_caps & 0x4000)) {
            MRD3D_states[4] = 1;
            MRD3D_states[5] = 1;
        } else {
            MRD3D_states[4] = 2;
            MRD3D_states[5] = 2;
        }
    } else {
        d3d_tpage = &MRD3D_palette_tpage;
        if (MRDisplay_ptr->di_disp_data->dd_bitdepth == 8)
            MRD3D_states[3] = 7;
        else
            MRD3D_states[3] = 1;
        MRD3D_states[4] = 1;
        MRD3D_states[5] = 1;
    }
    MRD3D_states[2] = d3d_tpage->tp_texture_handle;
    MRD3D_states[8] = d3d_tpage->tp_material_handle;
    MRStateChange();
}

void __fastcall MRStateChange(void)
{
    if (MRCurrent_state[8] != MRD3D_states[8]) {
        MRD3D_d3dDevice2->lpVtbl->SetLightState(MRD3D_d3dDevice2, 1, MRD3D_states[8]);
        MRCurrent_state[8] = MRD3D_states[8];
    }
    if (MRCurrent_state[0] != MRD3D_states[0]) {
        MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 9, MRD3D_states[0]);
        MRCurrent_state[0] = MRD3D_states[0];
    }
    if (MRCurrent_state[2] != MRD3D_states[2]) {
        MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 1, MRD3D_states[2]);
        MRCurrent_state[2] = MRD3D_states[2];
    }
    if (MRCurrent_state[1] != MRD3D_states[1]) {
        MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x29, MRD3D_states[1]);
        MRCurrent_state[1] = MRD3D_states[1];
    }
    if (MRCurrent_state[3] != MRD3D_states[3]) {
        MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x15, MRD3D_states[3]);
        MRCurrent_state[3] = MRD3D_states[3];
    }
    if (MRCurrent_state[5] != MRD3D_states[5]) {
        MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x11, MRD3D_states[5]);
        MRCurrent_state[5] = MRD3D_states[5];
    }
    if (MRCurrent_state[4] != MRD3D_states[4]) {
        MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 0x12, MRD3D_states[4]);
        MRCurrent_state[4] = MRD3D_states[4];
    }
}

void __fastcall MRD3DDrawF3(u32 *prim)
{
    MR_POLY_F3 *poly;
    u32 colour;
    float v;
    float u;

    poly = (MR_POLY_F3 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 12)
            poly->prim |= 0x100;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3DCalculateUVs(poly->r0, poly->g0, poly->b0, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = MRD3D_vertices[2].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = MRD3D_vertices[2].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedTriangle(MRD3D_vertices);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 6, 3, MRD3D_vertices, 3, 4);
}

void __fastcall MRD3DDrawF4(u32 *prim)
{
    MR_POLY_F4 *poly;
    u32 colour;
    float v;
    float u;

    poly = (MR_POLY_F4 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        edgel += (poly->x3 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        edget += (poly->y3 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        edger += (poly->x3 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        edgeb += (poly->y3 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 16)
            poly->prim |= 0x100;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3DCalculateUVs(poly->r0, poly->g0, poly->b0, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = MRD3D_vertices[2].tu = MRD3D_vertices[3].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = MRD3D_vertices[2].tv = MRD3D_vertices[3].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[2].sx = (float)poly->x3;
    MRD3D_vertices[2].sy = (float)poly->y3;
    MRD3D_vertices[2].sz = (float)poly->z3;
    MRD3D_vertices[2].color = colour;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[3].sx = (float)poly->x2;
    MRD3D_vertices[3].sy = (float)poly->y2;
    MRD3D_vertices[3].sz = (float)poly->z2;
    MRD3D_vertices[3].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedQuad(MRD3D_vertices);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[3].sx = MRD3D_vertices[3].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[3].sy = MRD3D_vertices[3].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 6, 3, MRD3D_vertices, 4, 4);
}

extern int pr_pad_MRD3DDrawG3_0;
extern int pr_pad_MRD3DDrawG3_1;
extern int pr_pad_MRD3DDrawG3_2;
extern int pr_pad_MRD3DDrawG3_3;
extern int pr_pad_MRD3DDrawG3_4;
extern int pr_pad_MRD3DDrawG3_5;
extern int pr_pad_MRD3DDrawG3_6;
extern int pr_pad_MRD3DDrawG3_7;
extern int pr_pad_MRD3DDrawG3_8;
extern int pr_pad_MRD3DDrawG3_9;
extern int pr_pad_MRD3DDrawG3_10;
extern int pr_pad_MRD3DDrawG3_11;
extern int pr_pad_MRD3DDrawG3_12;
extern int pr_pad_MRD3DDrawG3_13;
void __fastcall MRD3DDrawG3(u32 *prim)
{
    MR_POLY_G3 *poly;
    u32 colour;
    s32 g;
    float v;
    float u;
    s32 r;
    s32 b;

    poly = (MR_POLY_G3 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 12)
            poly->prim |= 0x100;
    }
    poly->prim &= ~0x10000;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    r = ((poly->r2 + poly->r0 + poly->r1) * 21845) >> 16;
    g = ((poly->g0 + poly->g2 + poly->g1) * 21845) >> 16;
    b = ((poly->b2 + poly->b0 + poly->b1) * 21845) >> 16;
    MRD3DCalculateUVs(r, g, b, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = MRD3D_vertices[2].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = MRD3D_vertices[2].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedTriangle(MRD3D_vertices);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 6, 3, MRD3D_vertices, 3, 4);
}

extern int pr_pad_MRD3DDrawG4_0;
void __fastcall MRD3DDrawG4(u32 *prim)
{
    MR_POLY_G4 *poly;
    u32 colour;
    s32 g;
    float v;
    float u;
    s32 r;
    s32 b;

    poly = (MR_POLY_G4 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        edgel += (poly->x3 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        edget += (poly->y3 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        edger += (poly->x3 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        edgeb += (poly->y3 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 16)
            poly->prim |= 0x100;
    }
    poly->prim &= ~0x10000;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    r = (poly->r2 + poly->r0 + poly->r3 + poly->r1) >> 2;
    g = (poly->g2 + poly->g0 + poly->g3 + poly->g1) >> 2;
    b = (poly->b2 + poly->b0 + poly->b3 + poly->b1) >> 2;
    MRD3DCalculateUVs(r, g, b, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = MRD3D_vertices[2].tu = MRD3D_vertices[3].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = MRD3D_vertices[2].tv = MRD3D_vertices[3].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[2].sx = (float)poly->x3;
    MRD3D_vertices[2].sy = (float)poly->y3;
    MRD3D_vertices[2].sz = (float)poly->z3;
    MRD3D_vertices[2].color = colour;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[3].sx = (float)poly->x2;
    MRD3D_vertices[3].sy = (float)poly->y2;
    MRD3D_vertices[3].sz = (float)poly->z2;
    MRD3D_vertices[3].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedQuadUsing2Tris(MRD3D_vertices);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[3].sx = MRD3D_vertices[3].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[3].sy = MRD3D_vertices[3].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 6, 3, MRD3D_vertices, 4, 4);
}

extern int pr_pad_MRD3DDrawFT3_x0;
extern int pr_pad_MRD3DDrawFT3_x1;
extern int pr_pad_MRD3DDrawFT3_x2;
void __fastcall MRD3DDrawFT3(u32 *prim)
{
    MR_POLY_FT3 *poly;
    u8 intensity;
    u32 colour;

    poly = (MR_POLY_FT3 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 12)
            poly->prim |= 0x100;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && poly->tpage != MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, poly->tpage);
    intensity = (poly->r0 > poly->g0) ? poly->r0 : poly->g0;
    intensity = (intensity > poly->b0) ? intensity : poly->b0;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = MRColour_remap[intensity] | (MRColour_remap[0] << 8) | (MRColour_remap[0] << 16) | 0xff000000;
    MRD3D_vertices[0].tu = (float)poly->u0 * 0.00390625f;
    MRD3D_vertices[0].tv = (float)poly->v0 * 0.00390625f;
    MRD3D_vertices[0].rhw = MROne_over_z[poly->z0];
    MRD3D_vertices[1].rhw = MROne_over_z[poly->z1];
    MRD3D_vertices[2].rhw = MROne_over_z[poly->z2];
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[1].tu = (float)poly->u1 * 0.00390625f;
    MRD3D_vertices[1].tv = (float)poly->v1 * 0.00390625f;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = colour;
    MRD3D_vertices[2].tu = (float)poly->u2 * 0.00390625f;
    MRD3D_vertices[2].tv = (float)poly->v2 * 0.00390625f;
    if (poly->prim & 0x100) {
        MRDrawClippedTriangle(MRD3D_vertices);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 6, 3, MRD3D_vertices, 3, 4);
}

extern int pr_pad_MRD3DDrawFT4_x0;
extern int pr_pad_MRD3DDrawFT4_x1;
extern int pr_pad_MRD3DDrawFT4_x2;
extern int pr_pad_MRD3DDrawFT4_x3;
extern int pr_pad_MRD3DDrawFT4_x4;
extern int pr_pad_MRD3DDrawFT4_x5;
extern int pr_pad_MRD3DDrawFT4_x6;
extern int pr_pad_MRD3DDrawFT4_x7;
extern int pr_pad_MRD3DDrawFT4_x8;
extern int pr_pad_MRD3DDrawFT4_x9;
extern int pr_pad_MRD3DDrawFT4_x10;
extern int pr_pad_MRD3DDrawFT4_x11;
extern int pr_pad_MRD3DDrawFT4_x12;
extern int pr_pad_MRD3DDrawFT4_x13;
extern int pr_pad_MRD3DDrawFT4_x14;
extern int pr_pad_MRD3DDrawFT4_x15;
extern int pr_pad_MRD3DDrawFT4_x16;
void __fastcall MRD3DDrawFT4(u32 *prim)
{
    MR_POLY_FT4 *poly;
    u8 intensity;
    u32 colour;

    poly = (MR_POLY_FT4 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        edgel += (poly->x3 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        edget += (poly->y3 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        edger += (poly->x3 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        edgeb += (poly->y3 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 16)
            poly->prim |= 0x100;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && poly->tpage != MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, poly->tpage);
    intensity = (poly->r0 > poly->g0) ? poly->r0 : poly->g0;
    intensity = (intensity > poly->b0) ? intensity : poly->b0;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = MRColour_remap[intensity] | (MRColour_remap[0] << 8) | (MRColour_remap[0] << 16) | 0xff000000;
    MRD3D_vertices[0].tu = (float)poly->u0 * 0.00390625f;
    MRD3D_vertices[0].tv = (float)poly->v0 * 0.00390625f;
    MRD3D_vertices[2].sx = (float)poly->x3;
    MRD3D_vertices[2].sy = (float)poly->y3;
    MRD3D_vertices[2].sz = (float)poly->z3;
    MRD3D_vertices[2].color = colour;
    MRD3D_vertices[2].tu = (float)poly->u3 * 0.00390625f;
    MRD3D_vertices[2].tv = (float)poly->v3 * 0.00390625f;
    MRD3D_vertices[0].rhw = MROne_over_z[poly->z0];
    MRD3D_vertices[1].rhw = MROne_over_z[poly->z1];
    MRD3D_vertices[2].rhw = MROne_over_z[poly->z3];
    MRD3D_vertices[3].rhw = MROne_over_z[poly->z2];
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[1].tu = (float)poly->u1 * 0.00390625f;
    MRD3D_vertices[1].tv = (float)poly->v1 * 0.00390625f;
    MRD3D_vertices[3].sx = (float)poly->x2;
    MRD3D_vertices[3].sy = (float)poly->y2;
    MRD3D_vertices[3].sz = (float)poly->z2;
    MRD3D_vertices[3].color = colour;
    MRD3D_vertices[3].tu = (float)poly->u2 * 0.00390625f;
    MRD3D_vertices[3].tv = (float)poly->v2 * 0.00390625f;
    if (poly->prim & 0x100) {
        MRDrawClippedQuadUsing2Tris(MRD3D_vertices);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[3].sx = MRD3D_vertices[3].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[3].sy = MRD3D_vertices[3].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 6, 3, MRD3D_vertices, 4, 4);
}

void __fastcall MRD3DDrawBlitFT4(u32 *prim)
{
    MR_POLY_FT4 *poly;
    struct tagRECT srcrect;
    struct _DDBLTFX bltfx;
    s32 vy;
    s32 vx;
    MR_D3D_TPAGE *d3d_tpage;
    struct tagRECT destrect;
    u32 flags;

    poly = (MR_POLY_FT4 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        edgel += (poly->x3 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        edget += (poly->y3 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        edger += (poly->x3 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        edgeb += (poly->y3 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 16)
            poly->prim |= 0x100;
    }
    if ((poly->prim & 0x100) || ((*(u32 *)&poly->r0 & 0xffffff) != 0x808080 && !(poly->prim & 0x100000))) {
        MRD3DDrawFT4(prim);
        return;
    }
    d3d_tpage = &MRD3DTPage[poly->tpage & 0xff];
    vx = (s32)MRREDraw_viewport->vp_draw_offset.off_x;
    vy = (s32)MRREDraw_viewport->vp_draw_offset.off_y;
    destrect.top = poly->y0 + vy;
    destrect.left = poly->x0 + vx;
    destrect.right = poly->x1 + vx;
    destrect.bottom = poly->y3 + vy;
    flags = 0x1000000;
    if (d3d_tpage->tp_tpage.tp_flags & 2)
        flags |= 0x8000;
    memset(&bltfx, 0, sizeof(bltfx));
    bltfx.dwSize = sizeof(bltfx);
    if (poly->v0 < poly->v3) {
        srcrect.top = poly->v0;
        srcrect.bottom = poly->v3;
    } else {
        srcrect.top = poly->v3 + 1;
        srcrect.bottom = poly->v0 + 1;
        flags |= 0x800;
        bltfx.dwDDFX |= 4;
    }
    if (poly->u0 < poly->u1) {
        srcrect.left = poly->u0;
        srcrect.right = poly->u1;
    } else {
        srcrect.left = poly->u1 + 1;
        srcrect.right = poly->u0 + 1;
        flags |= 0x800;
        bltfx.dwDDFX |= 2;
    }
    MRD3D_ddSBack->lpVtbl->Blt(MRD3D_ddSBack, &destrect, d3d_tpage->tp_surface, &srcrect, flags, &bltfx);
}

void __fastcall MRD3DDrawGT3(u32 *prim)
{
    MR_POLY_GT3 *poly;
    u8 intensity;

    poly = (MR_POLY_GT3 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 12)
            poly->prim |= 0x100;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && poly->tpage != MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, poly->tpage);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    intensity = (poly->r0 > poly->g0) ? poly->r0 : poly->g0;
    intensity = (poly->b0 > intensity) ? poly->b0 : intensity;
    MRD3D_vertices[0].color = MRColour_remap[intensity] | (MRColour_remap[0] << 8) | (MRColour_remap[0] << 16) | 0xff000000;
    MRD3D_vertices[0].tu = (float)poly->u0 * 0.00390625f;
    MRD3D_vertices[0].tv = (float)poly->v0 * 0.00390625f;
    MRD3D_vertices[0].rhw = MROne_over_z[poly->z0];
    MRD3D_vertices[1].rhw = MROne_over_z[poly->z1];
    MRD3D_vertices[2].rhw = MROne_over_z[poly->z2];
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    intensity = (poly->r1 > poly->g1) ? poly->r1 : poly->g1;
    intensity = (poly->b1 > intensity) ? poly->b1 : intensity;
    MRD3D_vertices[1].color = MRColour_remap[intensity] | (MRColour_remap[0] << 8) | (MRColour_remap[0] << 16) | 0xff000000;
    MRD3D_vertices[1].tu = (float)poly->u1 * 0.00390625f;
    MRD3D_vertices[1].tv = (float)poly->v1 * 0.00390625f;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    intensity = (poly->r2 > poly->g2) ? poly->r2 : poly->g2;
    intensity = (poly->b2 > intensity) ? poly->b2 : intensity;
    MRD3D_vertices[2].color = MRColour_remap[intensity] | (MRColour_remap[0] << 8) | (MRColour_remap[0] << 16) | 0xff000000;
    MRD3D_vertices[2].tu = (float)poly->u2 * 0.00390625f;
    MRD3D_vertices[2].tv = (float)poly->v2 * 0.00390625f;
    if (poly->prim & 0x100) {
        MRDrawClippedTriangle(MRD3D_vertices);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 6, 3, MRD3D_vertices, 3, 4);
}

extern int pr_pad_MRD3DDrawGT4_x0;
extern int pr_pad_MRD3DDrawGT4_x1;
extern int pr_pad_MRD3DDrawGT4_x2;
extern int pr_pad_MRD3DDrawGT4_x3;
extern int pr_pad_MRD3DDrawGT4_x4;
extern int pr_pad_MRD3DDrawGT4_x5;
extern int pr_pad_MRD3DDrawGT4_x6;
extern int pr_pad_MRD3DDrawGT4_x7;
extern int pr_pad_MRD3DDrawGT4_x8;
extern int pr_pad_MRD3DDrawGT4_x9;
extern int pr_pad_MRD3DDrawGT4_x10;
extern int pr_pad_MRD3DDrawGT4_x11;
extern int pr_pad_MRD3DDrawGT4_x12;
extern int pr_pad_MRD3DDrawGT4_x13;
extern int pr_pad_MRD3DDrawGT4_x14;
extern int pr_pad_MRD3DDrawGT4_x15;
extern int pr_pad_MRD3DDrawGT4_x16;
extern int pr_pad_MRD3DDrawGT4_x17;
void __fastcall MRD3DDrawGT4(u32 *prim)
{
    MR_POLY_GT4 *poly;
    u8 intensity;

    poly = (MR_POLY_GT4 *)prim;
    switch (0) { }    /* stand-in, not in the debug build: no code at /O2, but it moves the register choice below */
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        edgel += (poly->x3 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        edget += (poly->y3 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        edger += (poly->x3 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        edgeb += (poly->y3 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 16)
            poly->prim |= 0x100;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && poly->tpage != MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, poly->tpage);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    intensity = (poly->r0 > poly->g0) ? poly->r0 : poly->g0;
    intensity = (poly->b0 > intensity) ? poly->b0 : intensity;
    MRD3D_vertices[0].color = MRColour_remap[intensity] | (MRColour_remap[0] << 8) | (MRColour_remap[0] << 16) | 0xff000000;
    MRD3D_vertices[0].tu = (float)poly->u0 * 0.00390625f;
    MRD3D_vertices[0].tv = (float)poly->v0 * 0.00390625f;
    MRD3D_vertices[2].sx = (float)poly->x3;
    MRD3D_vertices[2].sy = (float)poly->y3;
    MRD3D_vertices[2].sz = (float)poly->z3;
    intensity = (poly->r3 > poly->g3) ? poly->r3 : poly->g3;
    intensity = (poly->b3 > intensity) ? poly->b3 : intensity;
    MRD3D_vertices[2].color = MRColour_remap[intensity] | (MRColour_remap[0] << 8) | (MRColour_remap[0] << 16) | 0xff000000;
    MRD3D_vertices[2].tu = (float)poly->u3 * 0.00390625f;
    MRD3D_vertices[2].tv = (float)poly->v3 * 0.00390625f;
    MRD3D_vertices[0].rhw = MROne_over_z[poly->z0];
    MRD3D_vertices[1].rhw = MROne_over_z[poly->z1];
    MRD3D_vertices[2].rhw = MROne_over_z[poly->z3];
    MRD3D_vertices[3].rhw = MROne_over_z[poly->z2];
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    intensity = (poly->r1 > poly->g1) ? poly->r1 : poly->g1;
    intensity = (poly->b1 > intensity) ? poly->b1 : intensity;
    MRD3D_vertices[1].color = MRColour_remap[intensity] | (MRColour_remap[0] << 8) | (MRColour_remap[0] << 16) | 0xff000000;
    MRD3D_vertices[1].tu = (float)poly->u1 * 0.00390625f;
    MRD3D_vertices[1].tv = (float)poly->v1 * 0.00390625f;
    MRD3D_vertices[3].sx = (float)poly->x2;
    MRD3D_vertices[3].sy = (float)poly->y2;
    MRD3D_vertices[3].sz = (float)poly->z2;
    intensity = (poly->r2 > poly->g2) ? poly->r2 : poly->g2;
    intensity = (poly->b2 > intensity) ? poly->b2 : intensity;
    MRD3D_vertices[3].color = MRColour_remap[intensity] | (MRColour_remap[0] << 8) | (MRColour_remap[0] << 16) | 0xff000000;
    MRD3D_vertices[3].tu = (float)poly->u2 * 0.00390625f;
    MRD3D_vertices[3].tv = (float)poly->v2 * 0.00390625f;
    if (poly->prim & 0x100) {
        MRDrawClippedQuadUsing2Tris(MRD3D_vertices);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[3].sx = MRD3D_vertices[3].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[3].sy = MRD3D_vertices[3].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 6, 3, MRD3D_vertices, 4, 4);
}

extern int pr_pad_MRD3DDrawLF2_x0;
extern int pr_pad_MRD3DDrawLF2_x1;
extern int pr_pad_MRD3DDrawLF2_x2;
extern int pr_pad_MRD3DDrawLF2_x3;
extern int pr_pad_MRD3DDrawLF2_x4;
extern int pr_pad_MRD3DDrawLF2_x5;
extern int pr_pad_MRD3DDrawLF2_x6;
extern int pr_pad_MRD3DDrawLF2_x7;
extern int pr_pad_MRD3DDrawLF2_x8;
extern int pr_pad_MRD3DDrawLF2_x9;
extern int pr_pad_MRD3DDrawLF2_x10;
extern int pr_pad_MRD3DDrawLF2_x11;
extern int pr_pad_MRD3DDrawLF2_x12;
extern int pr_pad_MRD3DDrawLF2_x13;
extern int pr_pad_MRD3DDrawLF2_x14;
void __fastcall MRD3DDrawLF2(u32 *prim)
{
    MR_LINE_F2 *poly;
    u32 colour;
    float v;
    float u;

    poly = (MR_LINE_F2 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 8)
            poly->prim |= 0x100;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3DCalculateUVs(poly->r0, poly->g0, poly->b0, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedLineN(MRD3D_vertices, 2);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 3, 3, MRD3D_vertices, 2, 4);
}

void __fastcall MRD3DDrawLF3(u32 *prim)
{
    MR_LINE_F3 *poly;
    u32 colour;
    float v;
    float u;

    poly = (MR_LINE_F3 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 12)
            poly->prim |= 0x100;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3DCalculateUVs(poly->r0, poly->g0, poly->b0, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = MRD3D_vertices[2].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = MRD3D_vertices[2].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedLineN(MRD3D_vertices, 3);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 3, 3, MRD3D_vertices, 3, 4);
}

void __fastcall MRD3DDrawLF4(u32 *prim)
{
    MR_LINE_F4 *poly;
    u32 colour;
    float v;
    float u;

    poly = (MR_LINE_F4 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        edgel += (poly->x3 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        edget += (poly->y3 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        edger += (poly->x3 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        edgeb += (poly->y3 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 16)
            poly->prim |= 0x100;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3DCalculateUVs(poly->r0, poly->g0, poly->b0, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = MRD3D_vertices[2].tu = MRD3D_vertices[3].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = MRD3D_vertices[2].tv = MRD3D_vertices[3].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = colour;
    MRD3D_vertices[3].sx = (float)poly->x3;
    MRD3D_vertices[3].sy = (float)poly->y3;
    MRD3D_vertices[3].sz = (float)poly->z3;
    MRD3D_vertices[3].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedLineN(MRD3D_vertices, 4);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[3].sx = MRD3D_vertices[3].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[3].sy = MRD3D_vertices[3].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 3, 3, MRD3D_vertices, 4, 4);
}

void __fastcall MRD3DDrawLG2(u32 *prim)
{
    MR_LINE_G2 *poly;
    u32 colour;
    s32 g;
    float v;
    float u;
    s32 r;
    s32 b;

    poly = (MR_LINE_G2 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 8)
            poly->prim |= 0x100;
    }
    poly->prim &= ~0x10000;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    r = (poly->r0 + poly->r1) >> 1;
    g = (poly->g0 + poly->g1) >> 1;
    b = (poly->b0 + poly->b1) >> 1;
    MRD3DCalculateUVs(r, g, b, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedLineN(MRD3D_vertices, 2);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 3, 3, MRD3D_vertices, 2, 4);
}

void __fastcall MRD3DDrawLG3(u32 *prim)
{
    MR_LINE_G3 *poly;
    u32 colour;
    s32 g;
    float v;
    float u;
    s32 r;
    s32 b;

    poly = (MR_LINE_G3 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 12)
            poly->prim |= 0x100;
    }
    poly->prim &= ~0x10000;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    r = (poly->r2 + poly->r0 + poly->r1 + poly->r1) >> 2;
    g = (poly->g2 + poly->g0 + poly->g1 + poly->g1) >> 2;
    b = (poly->b2 + poly->b0 + poly->b1 + poly->b1) >> 2;
    MRD3DCalculateUVs(r, g, b, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = MRD3D_vertices[2].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = MRD3D_vertices[2].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedLineN(MRD3D_vertices, 3);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 3, 3, MRD3D_vertices, 3, 4);
}

extern int pr_pad_MRD3DDrawLG4_0;
extern int pr_pad_MRD3DDrawLG4_1;
extern int pr_pad_MRD3DDrawLG4_2;
extern int pr_pad_MRD3DDrawLG4_3;
void __fastcall MRD3DDrawLG4(u32 *prim)
{
    MR_LINE_G4 *poly;
    u32 colour;
    s32 g;
    float v;
    float u;
    s32 r;
    s32 b;

    poly = (MR_LINE_G4 *)prim;
    if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
        edgel += (poly->x1 >= 0);
        edgel += (poly->x2 >= 0);
        edgel += (poly->x3 >= 0);
        if (edgel == 0)
            return;
        edget = (poly->y0 >= 0);
        edget += (poly->y1 >= 0);
        edget += (poly->y2 >= 0);
        edget += (poly->y3 >= 0);
        if (edget == 0)
            return;
        edger = (poly->x0 <= MRViewport_clip_width);
        edger += (poly->x1 <= MRViewport_clip_width);
        edger += (poly->x2 <= MRViewport_clip_width);
        edger += (poly->x3 <= MRViewport_clip_width);
        if (edger == 0)
            return;
        edgeb = (poly->y0 <= MRViewport_clip_height);
        edgeb += (poly->y1 <= MRViewport_clip_height);
        edgeb += (poly->y2 <= MRViewport_clip_height);
        edgeb += (poly->y3 <= MRViewport_clip_height);
        if (edgeb == 0)
            return;
        poly->prim &= ~0x100;
        if (edgeb + edget + edger + edgel != 16)
            poly->prim |= 0x100;
    }
    poly->prim &= ~0x10000;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    r = (poly->r0 + poly->r2 + poly->r3 + poly->r1) >> 2;
    g = (poly->g0 + poly->g2 + poly->g3 + poly->g1) >> 2;
    b = (poly->b0 + poly->b2 + poly->b3 + poly->b1) >> 2;
    MRD3DCalculateUVs(r, g, b, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = MRD3D_vertices[2].tu = MRD3D_vertices[3].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = MRD3D_vertices[2].tv = MRD3D_vertices[3].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = colour;
    MRD3D_vertices[3].sx = (float)poly->x3;
    MRD3D_vertices[3].sy = (float)poly->y3;
    MRD3D_vertices[3].sz = (float)poly->z3;
    MRD3D_vertices[3].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedLineN(MRD3D_vertices, 4);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[3].sx = MRD3D_vertices[3].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[3].sy = MRD3D_vertices[3].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 3, 3, MRD3D_vertices, 4, 4);
}

void __fastcall MRD3DDrawTILE(u32 *prim)
{
    MR_TILE *poly;
    u32 colour;
    float v;
    float u;

    poly = (MR_TILE *)prim;
    if ((poly->prim & 0x200) == 0) {
        if (MRRectInViewport(&poly->prim, (u32 *)&poly->x0, (u32 *)&poly->w) == 0)
            return;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3DCalculateUVs(poly->r0, poly->g0, poly->b0, &u, &v);
    MRD3D_vertices[0].tu = MRD3D_vertices[1].tu = MRD3D_vertices[2].tu = MRD3D_vertices[3].tu = u;
    MRD3D_vertices[0].tv = MRD3D_vertices[1].tv = MRD3D_vertices[2].tv = MRD3D_vertices[3].tv = v;
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = 0xff0000ff;
    MRD3D_vertices[1].sx = (float)(poly->x0 + poly->w);
    MRD3D_vertices[1].sy = (float)poly->y0;
    MRD3D_vertices[1].sz = (float)poly->z0;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[2].sx = (float)(poly->x0 + poly->w);
    MRD3D_vertices[2].sy = (float)(poly->y0 + poly->h);
    MRD3D_vertices[2].sz = (float)poly->z0;
    MRD3D_vertices[2].color = colour;
    MRD3D_vertices[3].sx = (float)poly->x0;
    MRD3D_vertices[3].sy = (float)(poly->y0 + poly->h);
    MRD3D_vertices[3].sz = (float)poly->z0;
    MRD3D_vertices[3].color = colour;
    if (poly->prim & 0x100) {
        MRDrawClippedQuad(MRD3D_vertices);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[3].sx = MRD3D_vertices[3].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[3].sy = MRD3D_vertices[3].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 6, 3, MRD3D_vertices, 4, 4);
}

void __fastcall MRD3DDrawTILE1(u32 *prim)
{
    MR_TILE_1 *poly;

    poly = (MR_TILE_1 *)prim;
    if (poly->x0 >= 0 && poly->x0 < MRREDraw_viewport->vp_disp_inf.w && poly->y0 >= 0 && poly->y0 < MRREDraw_viewport->vp_disp_inf.h) {
        MRPrim_state_gouraud = poly->prim & 0x10000;
        MRPrim_state_textured = poly->prim & 0x20000;
        if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
            MRRequestStateChanges(poly->prim, 0);
        MRD3DCalculateUVs(poly->r0, poly->g0, poly->b0, &MRD3D_vertices[0].tu, &MRD3D_vertices[0].tv);
        MRD3D_vertices[0].sx = (float)poly->x0 + MRREDraw_viewport->vp_draw_offset.off_x;
        MRD3D_vertices[0].sy = (float)poly->y0 + MRREDraw_viewport->vp_draw_offset.off_y;
        MRD3D_vertices[0].sz = (float)poly->z0;
        MRD3D_vertices[0].color = 0xff0000ff;
        MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 1, 3, MRD3D_vertices, 1, 4);
    }
}

void __fastcall MRD3DDrawSPRT(u32 *prim)
{
    MR_SPRT *poly;
    struct tagRECT srcrect;
    u8 intensity;
    u32 colour;
    s32 vy;
    s32 vx;
    MR_D3D_TPAGE *d3d_tpage;
    s32 result;
    u32 flags;

    poly = (MR_SPRT *)prim;
    if ((poly->prim & 0x200) == 0) {
        if (MRRectInViewport(&poly->prim, (u32 *)&poly->x0, (u32 *)&poly->w) == 0)
            return;
    }
    if ((poly->prim & 0x400) && !(poly->prim & 0x100) && (*(u32 *)&poly->r0 & 0xffffff) == 0x808080) {
        d3d_tpage = &MRD3DTPage[MRPrim_current_tpage & 0xff];
        vx = (s32)MRREDraw_viewport->vp_draw_offset.off_x;
        vy = (s32)MRREDraw_viewport->vp_draw_offset.off_y;
        srcrect.top = poly->v0;
        srcrect.left = poly->u0;
        srcrect.right = poly->u0 + poly->w;
        srcrect.bottom = poly->v0 + poly->h;
        flags = 0x10;
        if (d3d_tpage->tp_tpage.tp_flags & 2)
            flags |= 1;
        result = MRD3D_ddSBack->lpVtbl->BltFast(MRD3D_ddSBack, poly->x0 + vx, poly->y0 + vy, d3d_tpage->tp_surface, &srcrect, flags);
        if (result == 0)
            return;
    }
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage != MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, MRPrim_current_tpage);
    intensity = (poly->r0 > poly->g0) ? poly->r0 : poly->g0;
    intensity = (intensity > poly->b0) ? intensity : poly->b0;
    MRD3D_vertices[0].rhw = MRD3D_vertices[1].rhw = MRD3D_vertices[2].rhw = MRD3D_vertices[3].rhw = MROne_over_z[poly->z0];
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = MRColour_remap[intensity] | (MRColour_remap[0] << 8) | (MRColour_remap[0] << 16) | 0xff000000;
    MRD3D_vertices[0].tu = (float)poly->u0 * 0.00390625f;
    MRD3D_vertices[0].tv = (float)poly->v0 * 0.00390625f;
    MRD3D_vertices[1].sx = (float)(poly->w + poly->x0);
    MRD3D_vertices[1].sy = (float)poly->y0;
    MRD3D_vertices[1].sz = (float)poly->z0;
    MRD3D_vertices[1].color = colour;
    MRD3D_vertices[1].tu = (float)(poly->u0 + poly->w) * 0.00390625f;
    MRD3D_vertices[1].tv = (float)poly->v0 * 0.00390625f;
    MRD3D_vertices[2].sx = (float)(poly->w + poly->x0);
    MRD3D_vertices[2].sy = (float)(poly->h + poly->y0);
    MRD3D_vertices[2].sz = (float)poly->z0;
    MRD3D_vertices[2].color = colour;
    MRD3D_vertices[2].tu = (float)(poly->u0 + poly->w) * 0.00390625f;
    MRD3D_vertices[2].tv = (float)(poly->v0 + poly->h) * 0.00390625f;
    MRD3D_vertices[3].sx = (float)poly->x0;
    MRD3D_vertices[3].sy = (float)(poly->h + poly->y0);
    MRD3D_vertices[3].sz = (float)poly->z0;
    MRD3D_vertices[3].color = colour;
    MRD3D_vertices[3].tu = (float)poly->u0 * 0.00390625f;
    MRD3D_vertices[3].tv = (float)(poly->v0 + poly->h) * 0.00390625f;
    if (poly->prim & 0x100) {
        MRDrawClippedQuadUsing2Tris(MRD3D_vertices);
        return;
    }
    MRD3D_vertices[0].sx = MRD3D_vertices[0].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[0].sy = MRD3D_vertices[0].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[1].sx = MRD3D_vertices[1].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[1].sy = MRD3D_vertices[1].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[2].sx = MRD3D_vertices[2].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[2].sy = MRD3D_vertices[2].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_vertices[3].sx = MRD3D_vertices[3].sx + MRREDraw_viewport->vp_draw_offset.off_x;
    MRD3D_vertices[3].sy = MRD3D_vertices[3].sy + MRREDraw_viewport->vp_draw_offset.off_y;
    MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 6, 3, MRD3D_vertices, 4, 4);
}

void __fastcall MRD3DTPageChange(u32 *prim)
{
    MR_POLY_FT3 *poly;

    poly = (MR_POLY_FT3 *)prim;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && poly->tpage != MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, poly->tpage);
}

void __fastcall MRDrawClippedTriangle(D3DTLVERTEX *vtx)
{
    MRPrim_state_triangle = 1;
    MRClip_head = MRClip_free_vert = MRClip_vertices;
    MRFree_vertex = MRClip_vertex_block;
    MRClip_free_vert->cv_vertex = vtx++;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_vertex = vtx++;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_vertex = vtx++;
    MRClip_free_vert->cv_flags = 0;
    MRD3DDrawNTris();
}

void __fastcall MRDrawClippedQuad(D3DTLVERTEX *vtx)
{
    MRPrim_state_triangle = 1;
    MRClip_head = MRClip_free_vert = MRClip_vertices;
    MRFree_vertex = MRClip_vertex_block;
    MRClip_free_vert->cv_vertex = vtx++;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_vertex = vtx++;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_vertex = vtx++;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_vertex = vtx++;
    MRClip_free_vert->cv_flags = 0;
    MRD3DDrawNTris();
}

void __fastcall MRDrawClippedLineN(D3DTLVERTEX *vtx, s32 n)
{
    s32 i;

    MRPrim_state_triangle = 0;
    MRClip_head = MRClip_free_vert = MRClip_vertices;
    MRFree_vertex = MRClip_vertex_block;
    MRClip_free_vert->cv_vertex = vtx++;
    MRClip_free_vert->cv_flags = 0;
    for (i = n - 1; i != 0; i--) {
        MRClip_free_vert->cv_next = MRClip_free_vert + 1;
        MRClip_free_vert++;
        MRClip_free_vert->cv_next = 0;
        MRClip_free_vert->cv_vertex = vtx++;
        MRClip_free_vert->cv_flags = 0;
    }
    MRD3DDrawNLines();
}

void __fastcall MRDrawClippedQuadUsing2Tris(D3DTLVERTEX *vtx)
{
    D3DTLVERTEX v0;
    D3DTLVERTEX v2;

    v0 = vtx[0];
    v2 = vtx[2];
    MRPrim_state_triangle = 1;
    MRClip_head = MRClip_free_vert = MRClip_vertices;
    MRFree_vertex = MRClip_vertex_block;
    MRClip_free_vert->cv_vertex = &vtx[0];
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = &vtx[1];
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = &vtx[2];
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRD3DDrawNTris();
    MRPrim_state_triangle = 1;
    MRClip_head = MRClip_free_vert = MRClip_vertices;
    MRFree_vertex = MRClip_vertex_block;
    MRClip_free_vert->cv_vertex = &v0;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = &v2;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = &vtx[3];
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRD3DDrawNTris();
}

void __fastcall MRD3DDrawNTris(void)
{
    MR_CLIP_VERT *clip_vert;
    s32 result;

    if (MRPrimClip(8) != 0) {
        result = MRD3D_d3dDevice2->lpVtbl->Begin(MRD3D_d3dDevice2, 6, 3, 4);
        if (result != 0)
            return;
        for (clip_vert = MRClip_head; clip_vert; clip_vert = clip_vert->cv_next) {
            clip_vert->cv_vertex->sx = MRREDraw_viewport->vp_draw_offset.off_x + clip_vert->cv_vertex->sx;
            clip_vert->cv_vertex->sy = MRREDraw_viewport->vp_draw_offset.off_y + clip_vert->cv_vertex->sy;
            result = MRD3D_d3dDevice2->lpVtbl->Vertex(MRD3D_d3dDevice2, clip_vert->cv_vertex);
        }
        result = MRD3D_d3dDevice2->lpVtbl->End(MRD3D_d3dDevice2, 0);
    }
}

void __fastcall MRD3DDrawNLines(void)
{
    MR_CLIP_VERT *clip_vert;
    MR_CLIP_VERT *prev_vert;
    s32 result;

    if (MRPrimClip(8) != 0) {
        clip_vert = MRClip_head;
        prev_vert = 0;
        do {
            clip_vert->cv_vertex->sx = MRREDraw_viewport->vp_draw_offset.off_x + clip_vert->cv_vertex->sx;
            clip_vert->cv_vertex->sy = MRREDraw_viewport->vp_draw_offset.off_y + clip_vert->cv_vertex->sy;
            if (prev_vert != 0 && ((prev_vert->cv_flags & clip_vert->cv_flags & 0x80000000) == 0 || (prev_vert->cv_flags & clip_vert->cv_flags & 0x7fffffff) == 0)) {
                result = MRD3D_d3dDevice2->lpVtbl->Begin(MRD3D_d3dDevice2, 2, 3, 4);
                result = MRD3D_d3dDevice2->lpVtbl->Vertex(MRD3D_d3dDevice2, prev_vert->cv_vertex);
                result = MRD3D_d3dDevice2->lpVtbl->Vertex(MRD3D_d3dDevice2, clip_vert->cv_vertex);
                result = MRD3D_d3dDevice2->lpVtbl->End(MRD3D_d3dDevice2, 0);
            }
            prev_vert = clip_vert;
            clip_vert = clip_vert->cv_next;
        } while (clip_vert != 0);
    }
}

void MRD3DBeginScene(void)
{
    MRD3D_d3dDevice2->lpVtbl->BeginScene(MRD3D_d3dDevice2);
}

void MRD3DEndScene(void)
{
    MRD3D_d3dDevice2->lpVtbl->EndScene(MRD3D_d3dDevice2);
}
