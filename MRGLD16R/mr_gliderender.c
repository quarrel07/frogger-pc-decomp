#define GLIDE_RENDER
#include "glide.h"

void __fastcall MRGlideStateChange(u32 *param, u32 *colour, u32 tpage_id)
{
    u32 xorcode;
    s32 translucent;
    s32 transparent;
    u32 primcode;
    MR_GLIDE_TPAGE *tpage;

    primcode = param[1] & 0xffff0000;
    xorcode = MROT_current_prim ^ primcode;
    MROT_current_prim = primcode;
    MRPrim_state_gouraud = primcode & 0x10000;
    MRPrim_state_textured = primcode & 0x20000;
    transparent = primcode & 0x40000;
    if (!MRPrim_state_gouraud && MROT_current_colour != *colour) {
        GRConstantColorValue(*colour);
        MROT_current_colour = *colour;
    }
    if (!xorcode && (!MRPrim_state_textured || glide_prev_tpage == tpage_id))
        return;
    if (MRPrim_state_textured) {
        MRPrim_current_abr = tpage_id >> 8;
        if (MRPrim_state_gouraud)
            GRColorCombine(3, 1, 0, 1, 0);
        else
            GRColorCombine(3, 1, 1, 1, 0);
        tpage = &MRGlideTPage[tpage_id & 0xff];
        GRTexSource(0, tpage->gl_tpage.tp_address, 1, &tpage->gl_grtexinfo);
        translucent = tpage->gl_tpage.tp_flags & 2;
        MROT_current_tpage = tpage_id;
    } else {
        if (MRPrim_state_gouraud)
            GRColorCombine(1, 8, 0, 2, 0);
        else
            GRColorCombine(1, 8, 1, 2, 0);
        translucent = 0;
    }
    if (translucent) {
        if (transparent) {
            switch (MRPrim_current_abr) {
                case 0:
                    GRAlphaTestFunction(7);
                    GRAlphaBlendFunction(1, 5, 4, 0);
                    if (MRPrim_state_gouraud)
                        GRAlphaCombine(3, 1, 0, 1, 0);
                    else
                        GRAlphaCombine(3, 1, 1, 1, 0);
                    break;
                case 1:
                    GRAlphaTestFunction(7);
                    GRAlphaBlendFunction(1, 4, 4, 4);
                    GRAlphaCombine(3, 8, 1, 1, 0);
                    break;
            }
        } else {
            GRAlphaTestFunction(6);
            GRAlphaBlendFunction(4, 0, 4, 0);
            GRAlphaCombine(3, 8, 1, 1, 0);
        }
    } else {
        GRAlphaTestFunction(7);
        if (transparent) {
            switch (MRPrim_current_abr) {
                case 0:
                    GRAlphaBlendFunction(1, 5, 4, 0);
                    break;
                case 1:
                    GRAlphaBlendFunction(4, 4, 4, 0);
                    break;
                default:
                    GRAlphaBlendFunction(1, 5, 4, 0);
                    break;
            }
            if (MRPrim_state_gouraud)
                GRAlphaCombine(1, 0, 0, 2, 0);
            else
                GRAlphaCombine(1, 0, 1, 2, 0);
        } else {
            GRAlphaBlendFunction(4, 0, 4, 0);
        }
    }
    if ((xorcode & 0x80000) && (MRDisplay_ptr->di_active_caps & 0x4000)) {
        if (primcode & 0x80000)
            GRTexFilterMode(0, 0, 0);
        else
            GRTexFilterMode(0, 1, 1);
    }
}

/* declaration spacing (matches the original's numbering) */
extern int render_decl_pad0;
extern int render_decl_pad1;
extern int render_decl_pad2;
extern int render_decl_pad3;
extern int render_decl_pad4;
void __fastcall MRGlideDrawF3(u32 *param)
{
    MR_POLY_F3 *poly;
    GrVertex vtx0;
    GrVertex vtx1;
    GrVertex vtx2;

    poly = (MR_POLY_F3 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 12) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, (u32 *)&poly->r0, 0);
  vtx0.x = (float)poly->x0;
  vtx0.y = (float)poly->y0;
  vtx0.z = (float)poly->z0;
  vtx1.x = (float)poly->x1;
  vtx1.y = (float)poly->y1;
  vtx1.z = (float)poly->z1;
  vtx2.x = (float)poly->x2;
  vtx2.y = (float)poly->y2;
  vtx2.z = (float)poly->z2;
  vtx0.oow = MROne_over_z[poly->z0];
  vtx1.oow = MROne_over_z[poly->z1];
  vtx2.oow = MROne_over_z[poly->z2];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedTriangle(&vtx0,&vtx1,&vtx2);
    return;
  }
    vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  GRDrawTriangle(&vtx0,&vtx1,&vtx2);
}

void __fastcall MRGlideDrawF4(u32 *param)
{
    MR_POLY_F4 *poly;
    GrVertex vtx0;
    GrVertex vtx1;
    GrVertex vtx2;
    GrVertex vtx3;

    poly = (MR_POLY_F4 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    edgel += (poly->x3 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    edget += (poly->y3 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    edger += (poly->x3 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    edgeb += (poly->y3 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 0x10) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, (u32 *)&poly->r0, 0);
  vtx1.x = (float)poly->x0;
  vtx1.y = (float)poly->y0;
  vtx1.z = (float)poly->z0;
  vtx2.x = (float)poly->x1;
  vtx2.y = (float)poly->y1;
  vtx2.z = (float)poly->z1;
  vtx3.x = (float)poly->x2;
  vtx3.y = (float)poly->y2;
  vtx3.z = (float)poly->z2;
  vtx0.x = (float)poly->x3;
  vtx0.y = (float)poly->y3;
  vtx0.z = (float)poly->z3;
  vtx1.oow = MROne_over_z[poly->z0];
  vtx2.oow = MROne_over_z[poly->z1];
  vtx3.oow = MROne_over_z[poly->z2];
  vtx0.oow = MROne_over_z[poly->z3];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedQuad(&vtx1,&vtx2,&vtx0,&vtx3);
    return;
  }
    vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  vtx3.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx3.x;
  vtx3.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx3.y;
  vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  GRDrawTriangle(&vtx1,&vtx2,&vtx3);
  GRDrawTriangle(&vtx2,&vtx0,&vtx3);
}

void __fastcall MRGlideDrawG3(u32 *param)
{
    MR_POLY_G3 *poly;
    GrVertex vtx0;
    GrVertex vtx1;
    GrVertex vtx2;

    poly = (MR_POLY_G3 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 12) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, 0, 0);
  vtx0.x = (float)poly->x0;
  vtx0.y = (float)poly->y0;
  vtx0.z = (float)poly->z0;
  vtx0.r = (float)(u32)poly->r0;
  vtx0.g = (float)(u32)poly->g0;
  vtx0.b = (float)(u32)poly->b0;
  vtx0.a = (float)(u32)poly->a0;
  vtx1.x = (float)poly->x1;
  vtx1.y = (float)poly->y1;
  vtx1.z = (float)poly->z1;
  vtx1.r = (float)(u32)poly->r1;
  vtx1.g = (float)(u32)poly->g1;
  vtx1.b = (float)(u32)poly->b1;
  vtx1.a = (float)(u32)poly->a1;
  vtx2.x = (float)poly->x2;
  vtx2.y = (float)poly->y2;
  vtx2.z = (float)poly->z2;
  vtx2.r = (float)(u32)poly->r2;
  vtx2.g = (float)(u32)poly->g2;
  vtx2.b = (float)(u32)poly->b2;
  vtx2.a = (float)(u32)poly->a2;
  vtx0.oow = MROne_over_z[poly->z0];
  vtx1.oow = MROne_over_z[poly->z1];
  vtx2.oow = MROne_over_z[poly->z2];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedTriangle(&vtx0,&vtx1,&vtx2);
    return;
  }
    vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  GRDrawTriangle(&vtx0,&vtx1,&vtx2);
}

void __fastcall MRGlideDrawG4(u32 *param)
{
    MR_POLY_G4 *poly;
    GrVertex vtx0;
    GrVertex vtxa;
    GrVertex vtx1;
    GrVertex vtxb;
    GrVertex vtx2;
    GrVertex vtx3;

    poly = (MR_POLY_G4 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    edgel += (poly->x3 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    edget += (poly->y3 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    edger += (poly->x3 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    edgeb += (poly->y3 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 0x10) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, 0, 0);
  vtxb.x = (float)poly->x0;
  vtxb.y = (float)poly->y0;
  vtxb.z = (float)poly->z0;
  vtxb.r = (float)(u32)poly->r0;
  vtxb.g = (float)(u32)poly->g0;
  vtxb.b = (float)(u32)poly->b0;
  vtxb.a = (float)(u32)poly->a0;
  vtx2.x = (float)poly->x1;
  vtx2.y = (float)poly->y1;
  vtx2.z = (float)poly->z1;
  vtx2.r = (float)(u32)poly->r1;
  vtx2.g = (float)(u32)poly->g1;
  vtx2.b = (float)(u32)poly->b1;
  vtx2.a = (float)(u32)poly->a1;
  vtx3.x = (float)poly->x2;
  vtx3.y = (float)poly->y2;
  vtx3.z = (float)poly->z2;
  vtx3.r = (float)(u32)poly->r2;
  vtx3.g = (float)(u32)poly->g2;
  vtx3.b = (float)(u32)poly->b2;
  vtx3.a = (float)(u32)poly->a2;
  vtx1.x = (float)poly->x3;
  vtx1.y = (float)poly->y3;
  vtx1.z = (float)poly->z3;
  vtx1.r = (float)(u32)poly->r3;
  vtx1.g = (float)(u32)poly->g3;
  vtx1.b = (float)(u32)poly->b3;
  vtx1.a = (float)(u32)poly->a3;
  vtxb.oow = MROne_over_z[poly->z0];
  vtx2.oow = MROne_over_z[poly->z1];
  vtx3.oow = MROne_over_z[poly->z2];
  vtx1.oow = MROne_over_z[poly->z3];
  if (poly->prim & 0x100) {
    vtx0 = vtx2;
    vtxa = vtx3;
    MRGlideDrawClippedTriangle(&vtxb, &vtx2, &vtx3);
    MRGlideDrawClippedTriangle(&vtx0, &vtx1, &vtxa);
    return;
  }
  vtxb.x = MRREDraw_viewport->vp_draw_offset.off_x + vtxb.x;
  vtxb.y = MRREDraw_viewport->vp_draw_offset.off_y + vtxb.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  vtx3.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx3.x;
  vtx3.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx3.y;
  vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  GRDrawTriangle(&vtxb, &vtx2, &vtx3);
  GRDrawTriangle(&vtx2, &vtx1, &vtx3);
}

void __fastcall MRGlideDrawFT3(u32 *param)
{
    MR_POLY_FT3 *poly;
    GrVertex vtx0;
    GrVertex vtx1;
    GrVertex vtx2;
    u32 colour0;

    poly = (MR_POLY_FT3 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 12) {
      poly->prim |= 0x100;
    }
  }
  colour0 = ((MRColour_remap[poly->g0] | (poly->a0 << 16)) << 8) | (MRColour_remap[poly->b0] << 16) | MRColour_remap[poly->r0];
  MRGlideStateChange(param, &colour0, poly->tpage);
  vtx0.x = (float)poly->x0;
  vtx0.y = (float)poly->y0;
  vtx0.z = (float)poly->z0;
  vtx0.tmuvtx[1].sow = (float)(u32)poly->u0;
  vtx0.tmuvtx[1].tow = (float)(u32)poly->v0;
  vtx1.x = (float)poly->x1;
  vtx1.y = (float)poly->y1;
  vtx1.z = (float)poly->z1;
  vtx1.tmuvtx[1].sow = (float)(u32)poly->u1;
  vtx1.tmuvtx[1].tow = (float)(u32)poly->v1;
  vtx2.x = (float)poly->x2;
  vtx2.y = (float)poly->y2;
  vtx2.z = (float)poly->z2;
  vtx2.tmuvtx[1].sow = (float)(u32)poly->u2;
  vtx2.tmuvtx[1].tow = (float)(u32)poly->v2;
  vtx0.oow = MROne_over_z[poly->z0];
  vtx1.oow = MROne_over_z[poly->z1];
  vtx2.oow = MROne_over_z[poly->z2];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedTriangle(&vtx0,&vtx1,&vtx2);
    return;
  }
    vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  vtx0.tmuvtx[0].sow = vtx0.tmuvtx[1].sow * vtx0.oow;
  vtx0.tmuvtx[0].tow = vtx0.oow * vtx0.tmuvtx[1].tow;
  vtx1.tmuvtx[0].sow = vtx1.tmuvtx[1].sow * vtx1.oow;
  vtx1.tmuvtx[0].tow = vtx1.oow * vtx1.tmuvtx[1].tow;
  vtx2.tmuvtx[0].sow = vtx2.tmuvtx[1].sow * vtx2.oow;
  vtx2.tmuvtx[0].tow = vtx2.oow * vtx2.tmuvtx[1].tow;
  GRDrawTriangle(&vtx0,&vtx1,&vtx2);
}

void __fastcall MRGlideDrawFT4(u32 *param)
{
    MR_POLY_FT4 *poly;
    GrVertex vtx0;
    GrVertex vtxa;
    GrVertex vtx1;
    GrVertex vtxb;
    GrVertex vtx2;
    GrVertex vtx3;
    u32 colour0;

    poly = (MR_POLY_FT4 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    edgel += (poly->x3 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    edget += (poly->y3 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    edger += (poly->x3 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    edgeb += (poly->y3 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 0x10) {
      poly->prim |= 0x100;
    }
  }
  colour0 = ((MRColour_remap[poly->g0] | (poly->a0 << 16)) << 8) | (MRColour_remap[poly->b0] << 16) | MRColour_remap[poly->r0];
  MRGlideStateChange(param, &colour0, poly->tpage);
  vtxb.x = (float)poly->x0;
  vtxb.y = (float)poly->y0;
  vtxb.z = (float)poly->z0;
  vtxb.tmuvtx[1].sow = (float)(u32)poly->u0;
  vtxb.tmuvtx[1].tow = (float)(u32)poly->v0;
  vtx2.x = (float)poly->x1;
  vtx2.y = (float)poly->y1;
  vtx2.z = (float)poly->z1;
  vtx2.tmuvtx[1].sow = (float)(u32)poly->u1;
  vtx2.tmuvtx[1].tow = (float)(u32)poly->v1;
  vtx3.x = (float)poly->x2;
  vtx3.y = (float)poly->y2;
  vtx3.z = (float)poly->z2;
  vtx3.tmuvtx[1].sow = (float)(u32)poly->u2;
  vtx3.tmuvtx[1].tow = (float)(u32)poly->v2;
  vtx1.x = (float)poly->x3;
  vtx1.y = (float)poly->y3;
  vtx1.z = (float)poly->z3;
  vtx1.tmuvtx[1].sow = (float)(u32)poly->u3;
  vtx1.tmuvtx[1].tow = (float)(u32)poly->v3;
  vtxb.oow = MROne_over_z[poly->z0];
  vtx2.oow = MROne_over_z[poly->z1];
  vtx3.oow = MROne_over_z[poly->z2];
  vtx1.oow = MROne_over_z[poly->z3];
  if (poly->prim & 0x100) {
    vtx0 = vtx2;
    vtxa = vtx3;
    MRGlideDrawClippedTriangle(&vtxb, &vtx2, &vtx3);
    MRGlideDrawClippedTriangle(&vtx0, &vtx1, &vtxa);
    return;
  }
  vtxb.x = MRREDraw_viewport->vp_draw_offset.off_x + vtxb.x;
  vtxb.y = MRREDraw_viewport->vp_draw_offset.off_y + vtxb.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  vtx3.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx3.x;
  vtx3.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx3.y;
  vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtxb.tmuvtx[0].sow = vtxb.tmuvtx[1].sow * vtxb.oow;
  vtxb.tmuvtx[0].tow = vtxb.oow * vtxb.tmuvtx[1].tow;
  vtx2.tmuvtx[0].sow = vtx2.tmuvtx[1].sow * vtx2.oow;
  vtx2.tmuvtx[0].tow = vtx2.oow * vtx2.tmuvtx[1].tow;
  vtx3.tmuvtx[0].sow = vtx3.tmuvtx[1].sow * vtx3.oow;
  vtx3.tmuvtx[0].tow = vtx3.oow * vtx3.tmuvtx[1].tow;
  vtx1.tmuvtx[0].sow = vtx1.tmuvtx[1].sow * vtx1.oow;
  vtx1.tmuvtx[0].tow = vtx1.oow * vtx1.tmuvtx[1].tow;
  GRDrawTriangle(&vtxb, &vtx2, &vtx3);
  GRDrawTriangle(&vtx2, &vtx1, &vtx3);
}

void __fastcall MRGlideDrawGT3(u32 *param)
{
    MR_POLY_GT3 *poly;
    GrVertex vtx0;
    GrVertex vtx1;
    GrVertex vtx2;

    poly = (MR_POLY_GT3 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 12) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, 0, poly->tpage);
  vtx0.x = (float)poly->x0;
  vtx0.y = (float)poly->y0;
  vtx0.z = (float)poly->z0;
  vtx0.tmuvtx[1].sow = (float)(u32)poly->u0;
  vtx0.tmuvtx[1].tow = (float)(u32)poly->v0;
  vtx0.r = (float)MRColour_remap[poly->r0];
  vtx0.g = (float)MRColour_remap[poly->g0];
  vtx0.b = (float)MRColour_remap[poly->b0];
  vtx0.a = (float)(u32)poly->a0;
  vtx1.x = (float)poly->x1;
  vtx1.y = (float)poly->y1;
  vtx1.z = (float)poly->z1;
  vtx1.tmuvtx[1].sow = (float)(u32)poly->u1;
  vtx1.tmuvtx[1].tow = (float)(u32)poly->v1;
  vtx1.r = (float)MRColour_remap[poly->r1];
  vtx1.g = (float)MRColour_remap[poly->g1];
  vtx1.b = (float)MRColour_remap[poly->b1];
  vtx1.a = (float)(u32)poly->a1;
  vtx2.x = (float)poly->x2;
  vtx2.y = (float)poly->y2;
  vtx2.z = (float)poly->z2;
  vtx2.tmuvtx[1].sow = (float)(u32)poly->u2;
  vtx2.tmuvtx[1].tow = (float)(u32)poly->v2;
  vtx2.r = (float)MRColour_remap[poly->r2];
  vtx2.g = (float)MRColour_remap[poly->g2];
  vtx2.b = (float)MRColour_remap[poly->b2];
  vtx2.a = (float)(u32)poly->a2;
  vtx0.oow = MROne_over_z[poly->z0];
  vtx1.oow = MROne_over_z[poly->z1];
  vtx2.oow = MROne_over_z[poly->z2];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedTriangle(&vtx0,&vtx1,&vtx2);
    return;
  }
    vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  vtx0.tmuvtx[0].sow = vtx0.tmuvtx[1].sow * vtx0.oow;
  vtx0.tmuvtx[0].tow = vtx0.oow * vtx0.tmuvtx[1].tow;
  vtx1.tmuvtx[0].sow = vtx1.tmuvtx[1].sow * vtx1.oow;
  vtx1.tmuvtx[0].tow = vtx1.oow * vtx1.tmuvtx[1].tow;
  vtx2.tmuvtx[0].sow = vtx2.tmuvtx[1].sow * vtx2.oow;
  vtx2.tmuvtx[0].tow = vtx2.oow * vtx2.tmuvtx[1].tow;
  GRDrawTriangle(&vtx0,&vtx1,&vtx2);
}

void __fastcall MRGlideDrawGT4(u32 *param)
{
    MR_POLY_GT4 *poly;
    GrVertex vtx0;
    GrVertex vtxa;
    GrVertex vtx1;
    GrVertex vtxb;
    GrVertex vtx2;
    GrVertex vtx3;

    poly = (MR_POLY_GT4 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    edgel += (poly->x3 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    edget += (poly->y3 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    edger += (poly->x3 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    edgeb += (poly->y3 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 0x10) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, 0, poly->tpage);
  vtxb.x = (float)poly->x0;
  vtxb.y = (float)poly->y0;
  vtxb.z = (float)poly->z0;
  vtxb.tmuvtx[1].sow = (float)(u32)poly->u0;
  vtxb.tmuvtx[1].tow = (float)(u32)poly->v0;
  vtxb.r = (float)MRColour_remap[poly->r0];
  vtxb.g = (float)MRColour_remap[poly->g0];
  vtxb.b = (float)MRColour_remap[poly->b0];
  vtxb.a = (float)(u32)poly->a0;
  vtx2.x = (float)poly->x1;
  vtx2.y = (float)poly->y1;
  vtx2.z = (float)poly->z1;
  vtx2.tmuvtx[1].sow = (float)(u32)poly->u1;
  vtx2.tmuvtx[1].tow = (float)(u32)poly->v1;
  vtx2.r = (float)MRColour_remap[poly->r1];
  vtx2.g = (float)MRColour_remap[poly->g1];
  vtx2.b = (float)MRColour_remap[poly->b1];
  vtx2.a = (float)(u32)poly->a1;
  vtx3.x = (float)poly->x2;
  vtx3.y = (float)poly->y2;
  vtx3.z = (float)poly->z2;
  vtx3.tmuvtx[1].sow = (float)(u32)poly->u2;
  vtx3.tmuvtx[1].tow = (float)(u32)poly->v2;
  vtx3.r = (float)MRColour_remap[poly->r2];
  vtx3.g = (float)MRColour_remap[poly->g2];
  vtx3.b = (float)MRColour_remap[poly->b2];
  vtx3.a = (float)(u32)poly->a2;
  vtx1.x = (float)poly->x3;
  vtx1.y = (float)poly->y3;
  vtx1.z = (float)poly->z3;
  vtx1.tmuvtx[1].sow = (float)(u32)poly->u3;
  vtx1.tmuvtx[1].tow = (float)(u32)poly->v3;
  vtx1.r = (float)MRColour_remap[poly->r3];
  vtx1.g = (float)MRColour_remap[poly->g3];
  vtx1.b = (float)MRColour_remap[poly->b3];
  vtx1.a = (float)(u32)poly->a3;
  vtxb.oow = MROne_over_z[poly->z0];
  vtx2.oow = MROne_over_z[poly->z1];
  vtx3.oow = MROne_over_z[poly->z2];
  vtx1.oow = MROne_over_z[poly->z3];
  if (poly->prim & 0x100) {
    vtx0 = vtx2;
    vtxa = vtx3;
    MRGlideDrawClippedTriangle(&vtxb, &vtx2, &vtx3);
    MRGlideDrawClippedTriangle(&vtx0, &vtx1, &vtxa);
    return;
  }
  vtxb.x = MRREDraw_viewport->vp_draw_offset.off_x + vtxb.x;
  vtxb.y = MRREDraw_viewport->vp_draw_offset.off_y + vtxb.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  vtx3.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx3.x;
  vtx3.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx3.y;
  vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtxb.tmuvtx[0].sow = vtxb.tmuvtx[1].sow * vtxb.oow;
  vtxb.tmuvtx[0].tow = vtxb.oow * vtxb.tmuvtx[1].tow;
  vtx2.tmuvtx[0].sow = vtx2.tmuvtx[1].sow * vtx2.oow;
  vtx2.tmuvtx[0].tow = vtx2.oow * vtx2.tmuvtx[1].tow;
  vtx3.tmuvtx[0].sow = vtx3.tmuvtx[1].sow * vtx3.oow;
  vtx3.tmuvtx[0].tow = vtx3.oow * vtx3.tmuvtx[1].tow;
  vtx1.tmuvtx[0].sow = vtx1.tmuvtx[1].sow * vtx1.oow;
  vtx1.tmuvtx[0].tow = vtx1.oow * vtx1.tmuvtx[1].tow;
  GRDrawTriangle(&vtxb, &vtx2, &vtx3);
  GRDrawTriangle(&vtx2, &vtx1, &vtx3);
}

void __fastcall MRGlideDrawLF2(u32 *param)
{
    MR_LINE_F2 *poly;
    GrVertex vtx0;
    GrVertex vtx1;

    poly = (MR_LINE_F2 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 8) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, (u32 *)&poly->r0, 0);
  vtx0.x = (float)poly->x0;
  vtx0.y = (float)poly->y0;
  vtx0.z = (float)poly->z0;
  vtx1.x = (float)poly->x1;
  vtx1.y = (float)poly->y1;
  vtx1.z = (float)poly->z1;
  vtx0.oow = MROne_over_z[poly->z0];
  vtx1.oow = MROne_over_z[poly->z1];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedLine2(&vtx0,&vtx1);
    return;
  }
    vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  GRDrawLine(&vtx0,&vtx1);
}

void __fastcall MRGlideDrawLF3(u32 *param)
{
    MR_LINE_F3 *poly;
    GrVertex vtx0;
    GrVertex vtx1;
    GrVertex vtx2;

    poly = (MR_LINE_F3 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 12) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, (u32 *)&poly->r0, 0);
  vtx1.x = (float)poly->x0;
  vtx1.y = (float)poly->y0;
  vtx1.z = (float)poly->z0;
  vtx2.x = (float)poly->x1;
  vtx2.y = (float)poly->y1;
  vtx2.z = (float)poly->z1;
  vtx0.x = (float)poly->x2;
  vtx0.y = (float)poly->y2;
  vtx0.z = (float)poly->z2;
  vtx1.oow = MROne_over_z[poly->z0];
  vtx2.oow = MROne_over_z[poly->z1];
  vtx0.oow = MROne_over_z[poly->z2];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedLine3(&vtx1,&vtx2,&vtx0);
    return;
  }
    vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  GRDrawLine(&vtx1,&vtx2);
  GRDrawLine(&vtx2,&vtx0);
}

void __fastcall MRGlideDrawLF4(u32 *param)
{
    MR_LINE_F4 *poly;
    GrVertex vtx0;
    GrVertex vtx1;
    GrVertex vtx2;
    GrVertex vtx3;

    poly = (MR_LINE_F4 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    edgel += (poly->x3 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    edget += (poly->y3 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    edger += (poly->x3 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    edgeb += (poly->y3 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 0x10) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, (u32 *)&poly->r0, 0);
  vtx1.x = (float)poly->x0;
  vtx1.y = (float)poly->y0;
  vtx1.z = (float)poly->z0;
  vtx3.x = (float)poly->x1;
  vtx3.y = (float)poly->y1;
  vtx3.z = (float)poly->z1;
  vtx2.x = (float)poly->x2;
  vtx2.y = (float)poly->y2;
  vtx2.z = (float)poly->z2;
  vtx0.x = (float)poly->x3;
  vtx0.y = (float)poly->y3;
  vtx0.z = (float)poly->z3;
  vtx1.oow = MROne_over_z[poly->z0];
  vtx3.oow = MROne_over_z[poly->z1];
  vtx2.oow = MROne_over_z[poly->z2];
  vtx0.oow = MROne_over_z[poly->z3];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedLine4(&vtx1,&vtx3,&vtx2,&vtx0);
    return;
  }
    vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtx3.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx3.x;
  vtx3.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx3.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  GRDrawLine(&vtx1,&vtx3);
  GRDrawLine(&vtx3,&vtx2);
  GRDrawLine(&vtx2,&vtx0);
}

void __fastcall MRGlideDrawLG2(u32 *param)
{
    MR_LINE_G2 *poly;
    GrVertex vtx0;
    GrVertex vtx1;

    poly = (MR_LINE_G2 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 8) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, 0, 0);
  vtx0.x = (float)poly->x0;
  vtx0.y = (float)poly->y0;
  vtx0.z = (float)poly->z0;
  vtx0.r = (float)(u32)poly->r0;
  vtx0.g = (float)(u32)poly->g0;
  vtx0.b = (float)(u32)poly->b0;
  vtx0.a = (float)(u32)poly->a0;
  vtx1.x = (float)poly->x1;
  vtx1.y = (float)poly->y1;
  vtx1.z = (float)poly->z1;
  vtx1.r = (float)(u32)poly->r1;
  vtx1.g = (float)(u32)poly->g1;
  vtx1.b = (float)(u32)poly->b1;
  vtx1.a = (float)(u32)poly->a1;
  vtx0.oow = MROne_over_z[poly->z0];
  vtx1.oow = MROne_over_z[poly->z1];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedLine2(&vtx0,&vtx1);
    return;
  }
    vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  GRDrawLine(&vtx0,&vtx1);
}

void __fastcall MRGlideDrawLG3(u32 *param)
{
    MR_LINE_G3 *poly;
    GrVertex vtx0;
    GrVertex vtx1;
    GrVertex vtx2;

    poly = (MR_LINE_G3 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 12) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, 0, 0);
  vtx1.x = (float)poly->x0;
  vtx1.y = (float)poly->y0;
  vtx1.z = (float)poly->z0;
  vtx1.r = (float)(u32)poly->r0;
  vtx1.g = (float)(u32)poly->g0;
  vtx1.b = (float)(u32)poly->b0;
  vtx1.a = (float)(u32)poly->a0;
  vtx2.x = (float)poly->x1;
  vtx2.y = (float)poly->y1;
  vtx2.z = (float)poly->z1;
  vtx2.r = (float)(u32)poly->r1;
  vtx2.g = (float)(u32)poly->g1;
  vtx2.b = (float)(u32)poly->b1;
  vtx2.a = (float)(u32)poly->a1;
  vtx0.x = (float)poly->x2;
  vtx0.y = (float)poly->y2;
  vtx0.z = (float)poly->z2;
  vtx0.r = (float)(u32)poly->r2;
  vtx0.g = (float)(u32)poly->g2;
  vtx0.b = (float)(u32)poly->b2;
  vtx0.a = (float)(u32)poly->a2;
  vtx1.oow = MROne_over_z[poly->z0];
  vtx2.oow = MROne_over_z[poly->z1];
  vtx0.oow = MROne_over_z[poly->z2];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedLine3(&vtx1,&vtx2,&vtx0);
    return;
  }
    vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  GRDrawLine(&vtx1,&vtx2);
  GRDrawLine(&vtx2,&vtx0);
}

void __fastcall MRGlideDrawLG4(u32 *param)
{
    MR_LINE_G4 *poly;
    GrVertex vtx0;
    GrVertex vtx1;
    GrVertex vtx2;
    GrVertex vtx3;

    poly = (MR_LINE_G4 *)param;
  if ((poly->prim & 0x200) == 0) {
        edgel = (poly->x0 >= 0);
    edgel += (poly->x1 >= 0);
    edgel += (poly->x2 >= 0);
    edgel += (poly->x3 >= 0);
    if (edgel == 0) {
      return;
    }
        edget = (poly->y0 >= 0);
    edget += (poly->y1 >= 0);
    edget += (poly->y2 >= 0);
    edget += (poly->y3 >= 0);
    if (edget == 0) {
      return;
    }
        edger = (poly->x0 <= MRViewport_clip_width);
    edger += (poly->x1 <= MRViewport_clip_width);
    edger += (poly->x2 <= MRViewport_clip_width);
    edger += (poly->x3 <= MRViewport_clip_width);
    if (edger == 0) {
      return;
    }
        edgeb = (poly->y0 <= MRViewport_clip_height);
    edgeb += (poly->y1 <= MRViewport_clip_height);
    edgeb += (poly->y2 <= MRViewport_clip_height);
    edgeb += (poly->y3 <= MRViewport_clip_height);
    if (edgeb == 0) {
      return;
    }
    poly->prim &= ~0x100;
    if (edgeb + edger + edget + edgel != 0x10) {
      poly->prim |= 0x100;
    }
  }
  MRGlideStateChange(param, 0, 0);
  vtx1.x = (float)poly->x0;
  vtx1.y = (float)poly->y0;
  vtx1.z = (float)poly->z0;
  vtx1.r = (float)(u32)poly->r0;
  vtx1.g = (float)(u32)poly->g0;
  vtx1.b = (float)(u32)poly->b0;
  vtx1.a = (float)(u32)poly->a0;
  vtx3.x = (float)poly->x1;
  vtx3.y = (float)poly->y1;
  vtx3.z = (float)poly->z1;
  vtx3.r = (float)(u32)poly->r1;
  vtx3.g = (float)(u32)poly->g1;
  vtx3.b = (float)(u32)poly->b1;
  vtx3.a = (float)(u32)poly->a1;
  vtx2.x = (float)poly->x2;
  vtx2.y = (float)poly->y2;
  vtx2.z = (float)poly->z2;
  vtx2.r = (float)(u32)poly->r2;
  vtx2.g = (float)(u32)poly->g2;
  vtx2.b = (float)(u32)poly->b2;
  vtx2.a = (float)(u32)poly->a2;
  vtx0.x = (float)poly->x3;
  vtx0.y = (float)poly->y3;
  vtx0.z = (float)poly->z3;
  vtx0.r = (float)(u32)poly->r3;
  vtx0.g = (float)(u32)poly->g3;
  vtx0.b = (float)(u32)poly->b3;
  vtx0.a = (float)(u32)poly->a3;
  vtx1.oow = MROne_over_z[poly->z0];
  vtx3.oow = MROne_over_z[poly->z1];
  vtx2.oow = MROne_over_z[poly->z2];
  vtx0.oow = MROne_over_z[poly->z2];
  if (poly->prim & 0x100) {
    MRGlideDrawClippedLine4(&vtx1,&vtx3,&vtx2,&vtx0);
    return;
  }
    vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
  vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
  vtx3.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx3.x;
  vtx3.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx3.y;
  vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
  vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
  vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
  vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
  GRDrawLine(&vtx1,&vtx3);
  GRDrawLine(&vtx3,&vtx2);
  GRDrawLine(&vtx2,&vtx0);
}

void __fastcall MRGlideDrawTILE(u32 *param)
{
    MR_TILE *poly;
    GrVertex vtx0;
    GrVertex vtx1;
    GrVertex vtx2;
    GrVertex vtx3;

    poly = (MR_TILE *)param;
    if ((poly->prim & 0x200) == 0 && MRRectInViewport(&poly->prim, (u32 *)&poly->x0, (u32 *)&poly->w) == 0)
        return;
    MRGlideStateChange(param, (u32 *)&poly->r0, 0);
    vtx0.x = (float)poly->x0;
    vtx0.y = (float)poly->y0;
    vtx1.x = (float)(poly->x0 + poly->w);
    vtx1.y = (float)poly->y0;
    vtx2.x = (float)poly->x0;
    vtx2.y = (float)(poly->y0 + poly->h);
    vtx3.x = (float)(poly->x0 + poly->w);
    vtx3.y = (float)(poly->y0 + poly->h);
    vtx0.z = vtx1.z = vtx2.z = vtx3.z = (float)poly->z0;
    vtx0.oow = vtx1.oow = vtx2.oow = vtx3.oow = MROne_over_z[poly->z0];
    if (poly->prim & 0x100) {
        MRGlideDrawClippedQuad(&vtx0, &vtx1, &vtx3, &vtx2);
        return;
    }
    vtx0.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx0.x;
    vtx0.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx0.y;
    vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
    vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
    vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
    vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
    vtx3.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx3.x;
    vtx3.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx3.y;
    GRDrawTriangle(&vtx0, &vtx1, &vtx2);
    GRDrawTriangle(&vtx1, &vtx3, &vtx2);
}

void __fastcall MRGlideDrawTILE1(u32 *param)
{
    MR_TILE_1 *poly;
    GrVertex vtx0;

    poly = (MR_TILE_1 *)param;
  if (poly->x0 >= 0 && poly->x0 < MRREDraw_viewport->vp_disp_inf.w && poly->y0 >= 0 && poly->y0 < MRREDraw_viewport->vp_disp_inf.h) {
    MRGlideStateChange(param, (u32 *)&poly->r0, 0);
    vtx0.x = (float)poly->x0 + MRREDraw_viewport->vp_draw_offset.off_x;
    vtx0.y = (float)poly->y0 + MRREDraw_viewport->vp_draw_offset.off_y;
    vtx0.z = (float)poly->z0;
    vtx0.oow = MROne_over_z[poly->z0];
    GRDrawPoint(&vtx0);
  }
  return;
}



void __fastcall MRGlideDrawSPRT(u32 *param)
{
    MR_SPRT *poly;
    GrVertex vtx0;
    GrVertex vtxa;
    GrVertex vtx3;
    GrVertex vtx1;
    GrVertex vtxb;
    GrVertex vtx2;
    u32 colour0;

    poly = (MR_SPRT *)param;
    if ((poly->prim & 0x200) == 0 && MRRectInViewport(&poly->prim, (u32 *)&poly->x0, (u32 *)&poly->w) == 0)
        return;
    colour0 = ((MRColour_remap[poly->g0] | (poly->a0 << 16)) << 8) | (MRColour_remap[poly->b0] << 16) | MRColour_remap[poly->r0];
    MRGlideStateChange(param, &colour0, MROT_current_tpage);
    vtx3.x = (float)poly->x0;
    vtx3.y = (float)poly->y0;
    vtx3.tmuvtx[1].sow = (float)(u32)poly->u0;
    vtx3.tmuvtx[1].tow = (float)(u32)poly->v0;
    vtx1.x = (float)(poly->w + poly->x0);
    vtx1.y = (float)poly->y0;
    vtx1.tmuvtx[1].sow = (float)(poly->u0 + poly->w);
    vtx1.tmuvtx[1].tow = (float)(u32)poly->v0;
    vtxb.x = (float)poly->x0;
    vtxb.y = (float)(poly->h + poly->y0);
    vtxb.tmuvtx[1].sow = (float)(u32)poly->u0;
    vtxb.tmuvtx[1].tow = (float)(poly->v0 + poly->h);
    vtx2.x = (float)(poly->w + poly->x0);
    vtx2.y = (float)(poly->h + poly->y0);
    vtx2.tmuvtx[1].sow = (float)(poly->u0 + poly->w);
    vtx2.tmuvtx[1].tow = (float)(poly->v0 + poly->h);
    vtx3.z = vtx1.z = vtxb.z = vtx2.z = (float)poly->z0;
    vtx3.oow = vtx1.oow = vtxb.oow = vtx2.oow = MROne_over_z[poly->z0];
    if (poly->prim & 0x100) {
        vtx0 = vtx1;
        vtxa = vtxb;
        MRGlideDrawClippedTriangle(&vtx3, &vtx1, &vtxb);
        MRGlideDrawClippedTriangle(&vtx0, &vtx2, &vtxa);
        return;
    }
    vtx3.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx3.x;
    vtx3.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx3.y;
    vtx1.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx1.x;
    vtx1.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx1.y;
    vtxb.x = MRREDraw_viewport->vp_draw_offset.off_x + vtxb.x;
    vtxb.y = MRREDraw_viewport->vp_draw_offset.off_y + vtxb.y;
    vtx2.x = MRREDraw_viewport->vp_draw_offset.off_x + vtx2.x;
    vtx2.y = MRREDraw_viewport->vp_draw_offset.off_y + vtx2.y;
    vtx3.tmuvtx[0].sow = vtx3.tmuvtx[1].sow * vtx3.oow;
    vtx3.tmuvtx[0].tow = vtx3.oow * vtx3.tmuvtx[1].tow;
    vtx1.tmuvtx[0].sow = vtx3.oow * vtx1.tmuvtx[1].sow;
    vtx1.tmuvtx[0].tow = vtx3.oow * vtx1.tmuvtx[1].tow;
    vtxb.tmuvtx[0].sow = vtx3.oow * vtxb.tmuvtx[1].sow;
    vtxb.tmuvtx[0].tow = vtx3.oow * vtxb.tmuvtx[1].tow;
    vtx2.tmuvtx[0].sow = vtx3.oow * vtx2.tmuvtx[1].sow;
    vtx2.tmuvtx[0].tow = vtx3.oow * vtx2.tmuvtx[1].tow;
    GRDrawTriangle(&vtx3, &vtx1, &vtxb);
    GRDrawTriangle(&vtx1, &vtx2, &vtxb);
}

void __fastcall MRGlideTPageChange(u32 *param)
{
    u32 colour;

    glide_prev_tpage = 0xffffffff;
    colour = 0;
    MRGlideStateChange(param, &colour, param[2]);
}

void __fastcall MRGlideDrawClippedTriangle(GrVertex *vtx0, GrVertex *vtx1, GrVertex *vtx2)
{
    MRClip_head = MRClip_free_vert = MRClip_vertices;
    MRPrim_state_triangle = 1;
    MRFree_grvertex = MRClip_grvertex_block;
    MRClip_head->cv_vertex = vtx0;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx1;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx2;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRGlideDrawNTris();
}

void __fastcall MRGlideDrawClippedQuad(GrVertex *vtx0, GrVertex *vtx1, GrVertex *vtx2, GrVertex *vtx3)
{
    MRClip_head = MRClip_free_vert = MRClip_vertices;
    MRPrim_state_triangle = 1;
    MRFree_grvertex = MRClip_grvertex_block;
    MRClip_head->cv_vertex = vtx0;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx1;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx2;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx3;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRGlideDrawNTris();
}

void __fastcall MRGlideDrawClippedLine2(GrVertex *vtx0, GrVertex *vtx1)
{
    MRPrim_state_triangle = 0;
    MRClip_head = MRClip_free_vert = MRClip_vertices;
    MRFree_grvertex = MRClip_grvertex_block;
    MRClip_head->cv_vertex = vtx0;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx1;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRGlideDrawNLines();
}

void __fastcall MRGlideDrawClippedLine3(GrVertex *vtx0, GrVertex *vtx1, GrVertex *vtx2)
{
    MRPrim_state_triangle = 0;
    MRClip_head = MRClip_free_vert = MRClip_vertices;
    MRFree_grvertex = MRClip_grvertex_block;
    MRClip_head->cv_vertex = vtx0;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx1;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx2;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRGlideDrawNLines();
}

void __fastcall MRGlideDrawClippedLine4(GrVertex *vtx0, GrVertex *vtx1, GrVertex *vtx2, GrVertex *vtx3)
{
    MRPrim_state_triangle = 0;
    MRClip_head = MRClip_free_vert = MRClip_vertices;
    MRFree_grvertex = MRClip_grvertex_block;
    MRClip_head->cv_vertex = vtx0;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx1;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx2;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRClip_free_vert->cv_next = MRClip_free_vert + 1;
    MRClip_free_vert++;
    MRClip_free_vert->cv_vertex = vtx3;
    MRClip_free_vert->cv_flags = 0;
    MRClip_free_vert->cv_next = 0;
    MRGlideDrawNLines();
}

void MRGlideDrawNTris(void)
{
    GrVertex *v1;
    GrVertex *v2;
    GrVertex *prev;
    MR_CLIP_VERT *clip_vert;
    float off_x;
    float off_y;
    GrVertex *v0;

    if (MRPrimClip(8) != 0) {
        v0 = MRClip_head->cv_vertex;
        v1 = MRClip_head->cv_next->cv_vertex;
        off_x = MRREDraw_viewport->vp_draw_offset.off_x;
        off_y = MRREDraw_viewport->vp_draw_offset.off_y;
        clip_vert = MRClip_head->cv_next->cv_next;
        v0->x = v0->x + off_x;
        v1->x = v1->x + off_x;
        v0->y = v0->y + off_y;
        v1->y = v1->y + off_y;
        if (MRPrim_state_textured != 0) {
            v0->tmuvtx[0].sow = v0->tmuvtx[1].sow * v0->oow;
            v0->tmuvtx[0].tow = v0->tmuvtx[1].tow * v0->oow;
            v1->tmuvtx[0].sow = v1->tmuvtx[1].sow * v1->oow;
            v1->tmuvtx[0].tow = v1->tmuvtx[1].tow * v1->oow;
            for (; clip_vert; clip_vert = clip_vert->cv_next) {
                prev = v1;
                v1 = clip_vert->cv_vertex;
                v2 = v1;
                v2->x = v2->x + off_x;
                v2->y = v2->y + off_y;
                v2->tmuvtx[0].sow = v2->tmuvtx[1].sow * v2->oow;
                v2->tmuvtx[0].tow = v2->tmuvtx[1].tow * v2->oow;
                GRDrawTriangle(v0, prev, v2);
            }
        } else {
            for (; clip_vert; clip_vert = clip_vert->cv_next) {
                prev = v1;
                v1 = clip_vert->cv_vertex;
                v2 = v1;
                v2->x = v2->x + off_x;
                v2->y = v2->y + off_y;
                GRDrawTriangle(v0, prev, v2);
            }
        }
    }
}

void MRGlideDrawNLines(void)
{
    MR_CLIP_VERT *clip_vert;
    MR_CLIP_VERT *prev_vert;

    if (MRPrimClip(8) != 0) {
        clip_vert = MRClip_head;
        prev_vert = 0;
        do {
            clip_vert->cv_vertex->x = MRREDraw_viewport->vp_draw_offset.off_x + clip_vert->cv_vertex->x;
            clip_vert->cv_vertex->y = MRREDraw_viewport->vp_draw_offset.off_y + clip_vert->cv_vertex->y;
            if (prev_vert != 0 && ((prev_vert->cv_flags & clip_vert->cv_flags & 0x80000000) == 0 || (prev_vert->cv_flags & clip_vert->cv_flags & 0x7fffffff) == 0))
                GRDrawLine(prev_vert->cv_vertex, clip_vert->cv_vertex);
            prev_vert = clip_vert;
            clip_vert = clip_vert->cv_next;
        } while (clip_vert != 0);
    }
}

/* ---- Variables ---- */
#ifdef GAME_DATA    /* the values come from your own DLL: tools/dll_build.py */
u32 glide_prev_tpage = {
#include "1000e054.h"
};
u32 MROT_current_prim = {
#include "1000e058.h"
};
u32 MROT_current_colour = {
#include "1000e05c.h"
};
u32 MROT_current_tpage = {
#include "1000e060.h"
};
#endif
