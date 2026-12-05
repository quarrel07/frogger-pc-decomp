#include "d3d_render2.h"

#define SET_RS(i, id, val) \
    do { \
        MRD3D_states[i] = (val); \
        MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, id, val); \
        MRCurrent_state[i] = (val); \
    } while (0)

void __fastcall MRRequestStateChanges(u32 prim_code, s32 tpage)
{
    MR_D3D_TPAGE *d3d_tpage;

    MROT_current_prim = prim_code;
    d3d_tpage = 0;
    if (MRPrim_state_textured) {
        MRPrim_current_tpage = tpage;
        MRPrim_current_clut = tpage >> 8;
        d3d_tpage = &MRD3DTPage[tpage & 0xff];
    }
    if (MRPrim_state_gouraud)
        SET_RS(0, 9, 2);
    else
        SET_RS(0, 9, 1);
    if (MROT_current_prim & 0x40000) {
        SET_RS(9, 0x1b, 1);
        switch (MRPrim_current_clut) {
        case 0:
            SET_RS(6, 0x13, 5);
            SET_RS(7, 0x14, 6);
            break;
        case 1:
            SET_RS(6, 0x13, 2);
            SET_RS(7, 0x14, 2);
            break;
        }
    } else {
        SET_RS(9, 0x1b, 0);
        SET_RS(6, 0x13, 2);
        SET_RS(7, 0x14, 1);
    }
    if (MRPrim_state_textured) {
        MRD3D_states[2] = d3d_tpage->tp_texture_handle;
        MRD3D_d3dDevice2->lpVtbl->SetRenderState(MRD3D_d3dDevice2, 1, d3d_tpage->tp_texture_handle);
        MRCurrent_state[2] = d3d_tpage->tp_texture_handle;
        if ((MROT_current_prim & 0x80000) || !(MRDisplay_ptr->di_active_caps & 0x4000)) {
            SET_RS(5, 0x11, 1);
            SET_RS(4, 0x12, 1);
        } else {
            SET_RS(5, 0x11, 2);
            SET_RS(4, 0x12, 2);
        }
        SET_RS(3, 0x15, 2);
        SET_RS(10, 0xf, 0);
        SET_RS(11, 0x1b, 1);
        if (d3d_tpage->tp_tpage.tp_flags & 2)
            SET_RS(1, 0x29, 1);
        else
            SET_RS(1, 0x29, 0);
    } else {
        SET_RS(2, 1, 0);
    }
}

void __fastcall MRD3DDrawF3(u32 *prim)
{
    MR_POLY_F3 *poly;
    u32 colour;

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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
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

extern int r2_pad_MRD3DDrawG3_0;
extern int r2_pad_MRD3DDrawG3_1;
extern int r2_pad_MRD3DDrawG3_2;
void __fastcall MRD3DDrawG3(u32 *prim)
{
    MR_POLY_G3 *poly;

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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = (poly->a0 << 24) | (poly->r1 << 16) | (poly->g1 << 8) | poly->b1;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = (poly->a0 << 24) | (poly->r2 << 16) | (poly->g2 << 8) | poly->b2;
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

void __fastcall MRD3DDrawG4(u32 *prim)
{
    MR_POLY_G4 *poly;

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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
    MRD3D_vertices[2].sx = (float)poly->x3;
    MRD3D_vertices[2].sy = (float)poly->y3;
    MRD3D_vertices[2].sz = (float)poly->z3;
    MRD3D_vertices[2].color = (poly->a0 << 24) | (poly->r3 << 16) | (poly->g3 << 8) | poly->b3;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = (poly->a0 << 24) | (poly->r1 << 16) | (poly->g1 << 8) | poly->b1;
    MRD3D_vertices[3].sx = (float)poly->x2;
    MRD3D_vertices[3].sy = (float)poly->y2;
    MRD3D_vertices[3].sz = (float)poly->z2;
    MRD3D_vertices[3].color = (poly->a0 << 24) | (poly->r2 << 16) | (poly->g2 << 8) | poly->b2;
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

void __fastcall MRD3DDrawFT3(u32 *prim)
{
    MR_POLY_FT3 *poly;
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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && poly->tpage != MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, poly->tpage);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = (poly->a0 << 24) | (MRColour_remap[poly->r0] << 16) | (MRColour_remap[poly->g0] << 8) | MRColour_remap[poly->b0];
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

void __fastcall MRD3DDrawFT4(u32 *prim)
{
    MR_POLY_FT4 *poly;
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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && poly->tpage != MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, poly->tpage);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = (poly->a0 << 24) | (MRColour_remap[poly->r0] << 16) | (MRColour_remap[poly->g0] << 8) | MRColour_remap[poly->b0];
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


void __fastcall MRD3DDrawGT3(u32 *prim)
{
    MR_POLY_GT3 *poly;

    poly = (MR_POLY_GT3 *)prim;
    switch (0) { }    /* stand-in, not in the debug build: no code at /O2, but it moves the register choice below */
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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && poly->tpage != MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, poly->tpage);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    MRD3D_vertices[0].color = (MRColour_remap[poly->g0] << 8) | (MRColour_remap[poly->r0] << 16) | MRColour_remap[poly->b0] | (poly->a0 << 24);
    MRD3D_vertices[0].tu = (float)poly->u0 * 0.00390625f;
    MRD3D_vertices[0].tv = (float)poly->v0 * 0.00390625f;
    MRD3D_vertices[0].rhw = MROne_over_z[poly->z0];
    MRD3D_vertices[1].rhw = MROne_over_z[poly->z1];
    MRD3D_vertices[2].rhw = MROne_over_z[poly->z2];
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = (MRColour_remap[poly->r1] << 16) | (MRColour_remap[poly->g1] << 8) | MRColour_remap[poly->b1] | (poly->a0 << 24);
    MRD3D_vertices[1].tu = (float)poly->u1 * 0.00390625f;
    MRD3D_vertices[1].tv = (float)poly->v1 * 0.00390625f;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = (MRColour_remap[poly->r2] << 16) | (MRColour_remap[poly->g2] << 8) | MRColour_remap[poly->b2] | (poly->a0 << 24);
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

void __fastcall MRD3DDrawGT4(u32 *prim)
{
    MR_POLY_GT4 *poly;

    poly = (MR_POLY_GT4 *)prim;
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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && poly->tpage != MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, poly->tpage);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    MRD3D_vertices[0].color = (poly->a0 << 24) | (MRColour_remap[poly->r0] << 16) | (MRColour_remap[poly->g0] << 8) | MRColour_remap[poly->b0];
    MRD3D_vertices[0].tu = (float)poly->u0 * 0.00390625f;
    MRD3D_vertices[0].tv = (float)poly->v0 * 0.00390625f;
    MRD3D_vertices[2].sx = (float)poly->x3;
    MRD3D_vertices[2].sy = (float)poly->y3;
    MRD3D_vertices[2].sz = (float)poly->z3;
    MRD3D_vertices[2].color = (poly->a0 << 24) | (MRColour_remap[poly->r3] << 16) | (MRColour_remap[poly->g3] << 8) | MRColour_remap[poly->b3];
    MRD3D_vertices[2].tu = (float)poly->u3 * 0.00390625f;
    MRD3D_vertices[2].tv = (float)poly->v3 * 0.00390625f;
    MRD3D_vertices[0].rhw = MROne_over_z[poly->z0];
    MRD3D_vertices[1].rhw = MROne_over_z[poly->z1];
    MRD3D_vertices[2].rhw = MROne_over_z[poly->z3];
    MRD3D_vertices[3].rhw = MROne_over_z[poly->z2];
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = (poly->a0 << 24) | (MRColour_remap[poly->r1] << 16) | (MRColour_remap[poly->g1] << 8) | MRColour_remap[poly->b1];
    MRD3D_vertices[1].tu = (float)poly->u1 * 0.00390625f;
    MRD3D_vertices[1].tv = (float)poly->v1 * 0.00390625f;
    MRD3D_vertices[3].sx = (float)poly->x2;
    MRD3D_vertices[3].sy = (float)poly->y2;
    MRD3D_vertices[3].sz = (float)poly->z2;
    MRD3D_vertices[3].color = (poly->a0 << 24) | (MRColour_remap[poly->r2] << 16) | (MRColour_remap[poly->g2] << 8) | MRColour_remap[poly->b2];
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

void __fastcall MRD3DDrawLF2(u32 *prim)
{
    MR_LINE_F2 *poly;
    u32 colour;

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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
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

extern int r2_pad_MRD3DDrawLG2_0;
extern int r2_pad_MRD3DDrawLG2_1;
extern int r2_pad_MRD3DDrawLG2_2;
void __fastcall MRD3DDrawLG2(u32 *prim)
{
    MR_LINE_G2 *poly;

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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = (poly->a0 << 24) | (poly->r1 << 16) | (poly->g1 << 8) | poly->b1;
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

extern int r2_pad_MRD3DDrawLG3_0;
extern int r2_pad_MRD3DDrawLG3_1;
extern int r2_pad_MRD3DDrawLG3_2;
extern int r2_pad_MRD3DDrawLG3_3;
void __fastcall MRD3DDrawLG3(u32 *prim)
{
    MR_LINE_G3 *poly;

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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = (poly->a0 << 24) | (poly->r1 << 16) | (poly->g1 << 8) | poly->b1;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = (poly->a0 << 24) | (poly->r2 << 16) | (poly->g2 << 8) | poly->b2;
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

void __fastcall MRD3DDrawLG4(u32 *prim)
{
    MR_LINE_G4 *poly;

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
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
    MRD3D_vertices[1].sx = (float)poly->x1;
    MRD3D_vertices[1].sy = (float)poly->y1;
    MRD3D_vertices[1].sz = (float)poly->z1;
    MRD3D_vertices[1].color = (poly->a0 << 24) | (poly->r1 << 16) | (poly->g1 << 8) | poly->b1;
    MRD3D_vertices[2].sx = (float)poly->x2;
    MRD3D_vertices[2].sy = (float)poly->y2;
    MRD3D_vertices[2].sz = (float)poly->z2;
    MRD3D_vertices[2].color = (poly->a0 << 24) | (poly->r2 << 16) | (poly->g2 << 8) | poly->b2;
    MRD3D_vertices[3].sx = (float)poly->x3;
    MRD3D_vertices[3].sy = (float)poly->y3;
    MRD3D_vertices[3].sz = (float)poly->z3;
    MRD3D_vertices[3].color = (poly->a0 << 24) | (poly->r3 << 16) | (poly->g3 << 8) | poly->b3;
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

    poly = (MR_TILE *)prim;
    if ((poly->prim & 0x200) == 0) {
        if (MRRectInViewport(&poly->prim, (u32 *)&poly->x0, (u32 *)&poly->w) == 0)
            return;
    }
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
        MRRequestStateChanges(poly->prim, 0);
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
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
        if (!(MRDisplay_ptr->di_device_caps & 1))
            poly->a0 = 0xff;
        MRPrim_state_gouraud = poly->prim & 0x10000;
        MRPrim_state_textured = poly->prim & 0x20000;
        if ((poly->prim & 0xffff0000) != MROT_current_prim || (MRPrim_state_textured && MRPrim_current_tpage))
            MRRequestStateChanges(poly->prim, 0);
        MRD3D_vertices[0].sx = (float)poly->x0 + MRREDraw_viewport->vp_draw_offset.off_x;
        MRD3D_vertices[0].sy = (float)poly->y0 + MRREDraw_viewport->vp_draw_offset.off_y;
        MRD3D_vertices[0].sz = (float)poly->z0;
        MRD3D_vertices[0].color = (poly->a0 << 24) | (poly->r0 << 16) | (poly->g0 << 8) | poly->b0;
        MRD3D_d3dDevice2->lpVtbl->DrawPrimitive(MRD3D_d3dDevice2, 1, 3, MRD3D_vertices, 1, 4);
    }
}

void __fastcall MRD3DDrawSPRT(u32 *prim)
{
    MR_SPRT *poly;
    u32 colour;

    poly = (MR_SPRT *)prim;
    if ((poly->prim & 0x200) == 0) {
        if (MRRectInViewport(&poly->prim, (u32 *)&poly->x0, (u32 *)&poly->w) == 0)
            return;
    }
    if (!(MRDisplay_ptr->di_device_caps & 1))
        poly->a0 = 0xff;
    MRPrim_state_gouraud = poly->prim & 0x10000;
    MRPrim_state_textured = poly->prim & 0x20000;
    if ((poly->prim & 0xffff0000) != MROT_current_prim)
        MRRequestStateChanges(poly->prim, MRPrim_current_tpage);
    MRD3D_vertices[0].rhw = MRD3D_vertices[1].rhw = MRD3D_vertices[2].rhw = MRD3D_vertices[3].rhw = MROne_over_z[poly->z0];
    MRD3D_vertices[0].sx = (float)poly->x0;
    MRD3D_vertices[0].sy = (float)poly->y0;
    MRD3D_vertices[0].sz = (float)poly->z0;
    colour = MRD3D_vertices[0].color = (poly->a0 << 24) | (MRColour_remap[poly->r0] << 16) | (MRColour_remap[poly->g0] << 8) | MRColour_remap[poly->b0];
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
