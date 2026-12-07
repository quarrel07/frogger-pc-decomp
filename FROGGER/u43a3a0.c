/* FROGGER.EXE, functions 0x43a3a0 to 0x43cc20. */
#include <stddef.h>
#include "frogger.h"

/* Frog selection rows, 0x84 bytes each. */
typedef struct SET9 {
    s32 v[9];
} SET9;

typedef struct ROW84 {
    s32 field_00;
    s32 field_04;
    SET9 field_08;
    s32 field_2c[6];
    s32 field_44;
    SET9 field_48;
    s32 field_6c[6];
} ROW84;

extern ROW84 g_47d070[4];
extern SET9 g_48cdc0;

/* Copies the nine values of row i's field_08 to g_48cdc0. */
/* FUNCTION 0x0043a3a0 */
void Func_43a3a0(s32 i)
{
    s32 k;

    for (k = 0; k < 9; k++)
        g_48cdc0.v[k] = g_47d070[i].field_08.v[k];
}

/* Copies g_48cdc0 to row i's field_08. */
/* FUNCTION 0x0043a3d0 */
void Func_43a3d0(s32 i)
{
    s32 k;

    for (k = 0; k < 9; k++)
        g_47d070[i].field_08.v[k] = g_48cdc0.v[k];
}

extern PTR32(u8) g_47d650;

/* FUNCTION 0x0043a400 */
void Func_43a400(void)
{
    u8 *p = g_47d650;

    p[3] = 0x20;
    p[4] = 0;
}

extern char g_47d3d0[11][0x32];
extern PTR32(PTR32(char)) g_47e2f0[];

/* Writes the names of the row's nine keys in lines 0 to 8, from the fourth character. */
/* FUNCTION 0x0043a410 */
void Func_43a410(s32 row)
{
    char *s;
    char *d;
    char *n;
    s32 *v;

    v = g_47d070[row].field_08.v;
    for (n = g_47d3d0[0] + 3; n < g_47d3d0[9] + 3; v++, n += 0x32) {
        d = n;
        s = *g_47e2f0[*v];
        while (*s) {
            *d = *s;
            d++;
            s++;
        }
        *d = 0;
    }
}
extern u8 g_48cdf0[0x100];

#ifndef FROGGER_PORT   /* declared by the system headers */
void *memset(void *d, int c, unsigned int n);
#endif
extern s32 g_48a99c;
void Func_43a460(void);

extern PTR32(char) g_47e260[35];
/* The key names, in the order of their addresses. Each one is its own array, also where two texts are the same. */
extern char g_key_bkspc_47d718[];                      /* "BkSpc" */
extern char g_key_tab_47d720[];                        /* "Tab" */
extern char g_key_return_47d728[];                     /* "Return" */
extern char g_key_space_47d730[];                      /* "Space" */
extern char g_key_pgup_47d738[];                       /* "PgUp" */
extern char g_key_pgdown_47d740[];                     /* "PgDown" */
extern char g_key_home_47d748[];                       /* "Home" */
extern char g_key_end_47d750[];                        /* "End" */
extern char g_key_ins_47d754[];                        /* "Ins" */
extern char g_key_del_47d758[];                        /* "Del" */
extern char g_key_l_ctrl_47d760[];                     /* "L-Ctrl" */
extern char g_key_l_shift_47d768[];                    /* "L-Shift" */
extern char g_key_l_alt_47d770[];                      /* "L-Alt" */
extern char g_key_r_ctrl_47d778[];                     /* "R-Ctrl" */
extern char g_key_r_alt_47d780[];                      /* "R-Alt" */
extern char g_key_r_shift_47d788[];                    /* "R-Shift" */
extern char g_key_up_47d790[];                         /* "Up" */
extern char g_key_down_47d798[];                       /* "Down" */
extern char g_key_left_47d7a0[];                       /* "Left" */
extern char g_key_right_47d7a8[];                      /* "Right" */
extern char g_key_enter_47d7b0[];                      /* "Enter" */
extern char g_key_numpad_0_47d7b8[];                   /* "Numpad 0" */
extern char g_key_numpad_1_47d7c8[];                   /* "Numpad 1" */
extern char g_key_numpad_2_47d7d8[];                   /* "Numpad 2" */
extern char g_key_numpad_3_47d7e8[];                   /* "Numpad 3" */
extern char g_key_numpad_4_47d7f8[];                   /* "Numpad 4" */
extern char g_key_numpad_5_47d808[];                   /* "Numpad 5" */
extern char g_key_numpad_6_47d818[];                   /* "Numpad 6" */
extern char g_key_numpad_7_47d828[];                   /* "Numpad 7" */
extern char g_key_numpad_8_47d838[];                   /* "Numpad 8" */
extern char g_key_numpad_9_47d848[];                   /* "Numpad 9" */
extern char g_key_numpad_minus_47d858[];               /* "Numpad -" */
extern char g_key_numpad_plus_47d868[];                /* "Numpad +" */
extern char g_key_numpad_point_47d878[];               /* "Numpad ." */
extern char g_key_numpad_slash_47d888[];               /* "Numpad /" */
extern char g_key_retarr_47d898[];                     /* "RetArr" */
extern char g_key_tab_47d8a0[];                        /* "Tab" */
extern char g_key_retour_47d8a8[];                     /* "Retour" */
extern char g_key_espace_47d8b0[];                     /* "Espace" */
extern char g_key_pgpr_47d8b8[];                       /* "PgPr" */
extern char g_key_pgsv_47d8c0[];                       /* "PgSv" */
extern char g_key_origin_47d8c8[];                     /* "Origin" */
extern char g_key_fin_47d8d0[];                        /* "Fin" */
extern char g_key_inser_47d8d8[];                      /* "Inser" */
extern char g_key_suppr_47d8e0[];                      /* "Suppr" */
extern char g_key_g_ctrl_47d8e8[];                     /* "G-Ctrl" */
extern char g_key_g_maj_47d8f0[];                      /* "G-Maj" */
extern char g_key_g_alt_47d8f8[];                      /* "G-Alt" */
extern char g_key_d_ctrl_47d900[];                     /* "D-Ctrl" */
extern char g_key_d_alt_47d908[];                      /* "D-Alt" */
extern char g_key_d_maj_47d910[];                      /* "D-Maj" */
extern char g_key_haut_47d918[];                       /* "Haut" */
extern char g_key_bas_47d920[];                        /* "Bas" */
extern char g_key_gauche_47d928[];                     /* "Gauche" */
extern char g_key_droite_47d930[];                     /* "Droite" */
extern char g_key_entree_47d938[];                     /* "Entree" */
extern char g_key_pave_num_0_47d940[];                 /* "Pave num 0" */
extern char g_key_pave_num_1_47d950[];                 /* "Pave num 1" */
extern char g_key_pave_num_2_47d960[];                 /* "Pave num 2" */
extern char g_key_pave_num_3_47d970[];                 /* "Pave num 3" */
extern char g_key_pave_num_4_47d980[];                 /* "Pave num 4" */
extern char g_key_pave_num_5_47d990[];                 /* "Pave num 5" */
extern char g_key_pave_num_6_47d9a0[];                 /* "Pave num 6" */
extern char g_key_pave_num_7_47d9b0[];                 /* "Pave num 7" */
extern char g_key_pave_num_8_47d9c0[];                 /* "Pave num 8" */
extern char g_key_pave_num_9_47d9d0[];                 /* "Pave num 9" */
extern char g_key_pave_num_minus_47d9e0[];             /* "Pave num -" */
extern char g_key_pave_num_plus_47d9f0[];              /* "Pave num +" */
extern char g_key_pave_num_point_47da00[];             /* "Pave num ." */
extern char g_key_pave_num_slash_47da10[];             /* "Pave num /" */
extern char g_key_ruckschritt_47da20[];                /* "Ruckschritt" */
extern char g_key_tab_47da2c[];                        /* "Tab" */
extern char g_key_return_47da30[];                     /* "Return" */
extern char g_key_leertaste_47da38[];                  /* "Leertaste" */
extern char g_key_bildauf_47da48[];                    /* "BildAuf" */
extern char g_key_bildab_47da50[];                     /* "BildAb" */
extern char g_key_pos1_47da58[];                       /* "Pos1" */
extern char g_key_ende_47da60[];                       /* "Ende" */
extern char g_key_einfg_47da68[];                      /* "Einfg" */
extern char g_key_entf_47da70[];                       /* "Entf" */
extern char g_key_l_strg_47da78[];                     /* "L-Strg" */
extern char g_key_l_shift_47da80[];                    /* "L-Shift" */
extern char g_key_l_alt_47da88[];                      /* "L-Alt" */
extern char g_key_r_strg_47da90[];                     /* "R-Strg" */
extern char g_key_r_alt_47da98[];                      /* "R-Alt" */
extern char g_key_r_shift_47daa0[];                    /* "R-Shift" */
extern char g_key_auf_47daa8[];                        /* "Auf" */
extern char g_key_ab_47daac[];                         /* "Ab" */
extern char g_key_links_47dab0[];                      /* "Links" */
extern char g_key_rechts_47dab8[];                     /* "Rechts" */
extern char g_key_enter_47dac0[];                      /* "Enter" */
extern char g_key_ziffernblock_0_47dac8[];             /* "Ziffernblock 0" */
extern char g_key_ziffernblock_1_47dad8[];             /* "Ziffernblock 1" */
extern char g_key_ziffernblock_2_47dae8[];             /* "Ziffernblock 2" */
extern char g_key_ziffernblock_3_47daf8[];             /* "Ziffernblock 3" */
extern char g_key_ziffernblock_4_47db08[];             /* "Ziffernblock 4" */
extern char g_key_ziffernblock_5_47db18[];             /* "Ziffernblock 5" */
extern char g_key_ziffernblock_6_47db28[];             /* "Ziffernblock 6" */
extern char g_key_ziffernblock_7_47db38[];             /* "Ziffernblock 7" */
extern char g_key_ziffernblock_8_47db48[];             /* "Ziffernblock 8" */
extern char g_key_ziffernblock_9_47db58[];             /* "Ziffernblock 9" */
extern char g_key_ziffernblock_minus_47db68[];         /* "Ziffernblock -" */
extern char g_key_ziffernblock_plus_47db78[];          /* "Ziffernblock +" */
extern char g_key_ziffernblock_point_47db88[];         /* "Ziffernblock ." */
extern char g_key_ziffernblock_slash_47db98[];         /* "Ziffernblock /" */
extern char g_key_retroceso_47dba8[];                  /* "Retroceso" */
extern char g_key_tab_47dbb4[];                        /* "Tab" */
extern char g_key_intro_47dbb8[];                      /* "Intro" */
extern char g_key_espacio_47dbc0[];                    /* "Espacio" */
extern char g_key_avpag_47dbc8[];                      /* "AvPag" */
extern char g_key_repag_47dbd0[];                      /* "RePag" */
extern char g_key_inicio_47dbd8[];                     /* "Inicio" */
extern char g_key_fin_47dbe0[];                        /* "Fin" */
extern char g_key_insert_47dbe8[];                     /* "Insert" */
extern char g_key_supr_47dbf0[];                       /* "Supr" */
extern char g_key_ctrl_izq_47dbf8[];                   /* "Ctrl-Izq" */
extern char g_key_mayus_izq_47dc08[];                  /* "Mayus-Izq" */
extern char g_key_alt_izq_47dc18[];                    /* "Alt-Izq" */
extern char g_key_control_dcha_47dc20[];               /* "Control-Dcha" */
extern char g_key_alt_dcha_47dc30[];                   /* "Alt-Dcha" */
extern char g_key_mayus_dcha_47dc40[];                 /* "Mayus-Dcha" */
extern char g_key_arriba_47dc50[];                     /* "Arriba" */
extern char g_key_abajo_47dc58[];                      /* "Abajo" */
extern char g_key_izqda_47dc60[];                      /* "Izqda" */
extern char g_key_dcha_47dc68[];                       /* "Dcha" */
extern char g_key_intro_47dc70[];                      /* "Intro" */
extern char g_key_teclado_numerico_0_47dc78[];         /* "Teclado numerico 0" */
extern char g_key_teclado_numerico_1_47dc90[];         /* "Teclado numerico 1" */
extern char g_key_teclado_numerico_2_47dca8[];         /* "Teclado numerico 2" */
extern char g_key_teclado_numerico_3_47dcc0[];         /* "Teclado numerico 3" */
extern char g_key_teclado_numerico_4_47dcd8[];         /* "Teclado numerico 4" */
extern char g_key_teclado_numerico_5_47dcf0[];         /* "Teclado numerico 5" */
extern char g_key_teclado_numerico_6_47dd08[];         /* "Teclado numerico 6" */
extern char g_key_teclado_numerico_7_47dd20[];         /* "Teclado numerico 7" */
extern char g_key_teclado_numerico_8_47dd38[];         /* "Teclado numerico 8" */
extern char g_key_teclado_numerico_9_47dd50[];         /* "Teclado numerico 9" */
extern char g_key_teclado_numerico_minus_47dd68[];     /* "Teclado numerico -" */
extern char g_key_teclado_numerico_plus_47dd80[];      /* "Teclado numerico +" */
extern char g_key_teclado_numerico_point_47dd98[];     /* "Teclado numerico ." */
extern char g_key_teclado_numerico_slash_47ddb0[];     /* "Teclado numerico /" */
extern char g_key_backspace_47ddc8[];                  /* "BackSpace" */
extern char g_key_tab_47ddd4[];                        /* "Tab" */
extern char g_key_invio_47ddd8[];                      /* "Invio" */
extern char g_key_spazio_47dde0[];                     /* "Spazio" */
extern char g_key_pgsu_47dde8[];                       /* "PgSu" */
extern char g_key_pggia_47ddf0[];                      /* "PgGi\204" */
extern char g_key_home_47ddf8[];                       /* "Home" */
extern char g_key_fine_47de00[];                       /* "Fine" */
extern char g_key_ins_47de08[];                        /* "Ins" */
extern char g_key_canc_47de10[];                       /* "Canc" */
extern char g_key_ctrl_sin_47de18[];                   /* "Ctrl-sin" */
extern char g_key_maiusc_sin_47de28[];                 /* "Maiusc-sin" */
extern char g_key_alt_sin_47de38[];                    /* "Alt-sin" */
extern char g_key_ctrl_des_47de40[];                   /* "Ctrl-des" */
extern char g_key_alt_des_47de50[];                    /* "Alt-des" */
extern char g_key_maiusc_des_47de58[];                 /* "Maiusc-des" */
extern char g_key_su_47de64[];                         /* "Su" */
extern char g_key_gia_47de68[];                        /* "Gi\204" */
extern char g_key_sinistra_47de70[];                   /* "Sinistra" */
extern char g_key_destra_47de80[];                     /* "Destra" */
extern char g_key_invio_47de88[];                      /* "Invio" */
extern char g_key_tast_num_0_47de90[];                 /* "Tast. Num. 0" */
extern char g_key_tast_num_1_47dea0[];                 /* "Tast. Num. 1" */
extern char g_key_tast_num_2_47deb0[];                 /* "Tast. Num. 2" */
extern char g_key_tast_num_3_47dec0[];                 /* "Tast. Num. 3" */
extern char g_key_tast_num_4_47ded0[];                 /* "Tast. Num. 4" */
extern char g_key_tast_num_5_47dee0[];                 /* "Tast. Num. 5" */
extern char g_key_tast_num_6_47def0[];                 /* "Tast. Num. 6" */
extern char g_key_tast_num_7_47df00[];                 /* "Tast. Num. 7" */
extern char g_key_tast_num_8_47df10[];                 /* "Tast. Num. 8" */
extern char g_key_tast_num_9_47df20[];                 /* "Tast. Num. 9" */
extern char g_key_tast_num_minus_47df30[];             /* "Tast. Num. -" */
extern char g_key_tast_num_plus_47df40[];              /* "Tast. Num. +" */
extern char g_key_tast_num_point_47df50[];             /* "Tast. Num. ." */
extern char g_key_tast_num_slash_47df60[];             /* "Tast. Num. /" */

/* Clears the key states and sets the key names for the current language. */
/* FUNCTION 0x0043a460 */
void Func_43a460(void)
{
    memset(g_48cdf0, 0, sizeof(g_48cdf0));
    switch (g_48a99c) {
    case 1:
        g_47e260[0] = g_key_backspace_47ddc8;
        g_47e260[1] = g_key_tab_47ddd4;
        g_47e260[2] = g_key_invio_47ddd8;
        g_47e260[3] = g_key_spazio_47dde0;
        g_47e260[4] = g_key_pgsu_47dde8;
        g_47e260[5] = g_key_pggia_47ddf0;
        g_47e260[6] = g_key_home_47ddf8;
        g_47e260[7] = g_key_fine_47de00;
        g_47e260[8] = g_key_ins_47de08;
        g_47e260[9] = g_key_canc_47de10;
        g_47e260[10] = g_key_ctrl_sin_47de18;
        g_47e260[11] = g_key_maiusc_sin_47de28;
        g_47e260[12] = g_key_alt_sin_47de38;
        g_47e260[13] = g_key_ctrl_des_47de40;
        g_47e260[14] = g_key_alt_des_47de50;
        g_47e260[15] = g_key_maiusc_des_47de58;
        g_47e260[16] = g_key_su_47de64;
        g_47e260[17] = g_key_gia_47de68;
        g_47e260[18] = g_key_sinistra_47de70;
        g_47e260[19] = g_key_destra_47de80;
        g_47e260[20] = g_key_invio_47de88;
        g_47e260[21] = g_key_tast_num_0_47de90;
        g_47e260[22] = g_key_tast_num_1_47dea0;
        g_47e260[23] = g_key_tast_num_2_47deb0;
        g_47e260[24] = g_key_tast_num_3_47dec0;
        g_47e260[25] = g_key_tast_num_4_47ded0;
        g_47e260[26] = g_key_tast_num_5_47dee0;
        g_47e260[27] = g_key_tast_num_6_47def0;
        g_47e260[28] = g_key_tast_num_7_47df00;
        g_47e260[29] = g_key_tast_num_8_47df10;
        g_47e260[30] = g_key_tast_num_9_47df20;
        g_47e260[31] = g_key_tast_num_minus_47df30;
        g_47e260[32] = g_key_tast_num_plus_47df40;
        g_47e260[33] = g_key_tast_num_point_47df50;
        g_47e260[34] = g_key_tast_num_slash_47df60;
        return;
    case 2:
        g_47e260[0] = g_key_ruckschritt_47da20;
        g_47e260[1] = g_key_tab_47da2c;
        g_47e260[2] = g_key_return_47da30;
        g_47e260[3] = g_key_leertaste_47da38;
        g_47e260[4] = g_key_bildauf_47da48;
        g_47e260[5] = g_key_bildab_47da50;
        g_47e260[6] = g_key_pos1_47da58;
        g_47e260[7] = g_key_ende_47da60;
        g_47e260[8] = g_key_einfg_47da68;
        g_47e260[9] = g_key_entf_47da70;
        g_47e260[10] = g_key_l_strg_47da78;
        g_47e260[11] = g_key_l_shift_47da80;
        g_47e260[12] = g_key_l_alt_47da88;
        g_47e260[13] = g_key_r_strg_47da90;
        g_47e260[14] = g_key_r_alt_47da98;
        g_47e260[15] = g_key_r_shift_47daa0;
        g_47e260[16] = g_key_auf_47daa8;
        g_47e260[17] = g_key_ab_47daac;
        g_47e260[18] = g_key_links_47dab0;
        g_47e260[19] = g_key_rechts_47dab8;
        g_47e260[20] = g_key_enter_47dac0;
        g_47e260[21] = g_key_ziffernblock_0_47dac8;
        g_47e260[22] = g_key_ziffernblock_1_47dad8;
        g_47e260[23] = g_key_ziffernblock_2_47dae8;
        g_47e260[24] = g_key_ziffernblock_3_47daf8;
        g_47e260[25] = g_key_ziffernblock_4_47db08;
        g_47e260[26] = g_key_ziffernblock_5_47db18;
        g_47e260[27] = g_key_ziffernblock_6_47db28;
        g_47e260[28] = g_key_ziffernblock_7_47db38;
        g_47e260[29] = g_key_ziffernblock_8_47db48;
        g_47e260[30] = g_key_ziffernblock_9_47db58;
        g_47e260[31] = g_key_ziffernblock_minus_47db68;
        g_47e260[32] = g_key_ziffernblock_plus_47db78;
        g_47e260[33] = g_key_ziffernblock_point_47db88;
        g_47e260[34] = g_key_ziffernblock_slash_47db98;
        return;
    case 3:
        g_47e260[0] = g_key_retarr_47d898;
        g_47e260[1] = g_key_tab_47d8a0;
        g_47e260[2] = g_key_retour_47d8a8;
        g_47e260[3] = g_key_espace_47d8b0;
        g_47e260[4] = g_key_pgpr_47d8b8;
        g_47e260[5] = g_key_pgsv_47d8c0;
        g_47e260[6] = g_key_origin_47d8c8;
        g_47e260[7] = g_key_fin_47d8d0;
        g_47e260[8] = g_key_inser_47d8d8;
        g_47e260[9] = g_key_suppr_47d8e0;
        g_47e260[10] = g_key_g_ctrl_47d8e8;
        g_47e260[11] = g_key_g_maj_47d8f0;
        g_47e260[12] = g_key_g_alt_47d8f8;
        g_47e260[13] = g_key_d_ctrl_47d900;
        g_47e260[14] = g_key_d_alt_47d908;
        g_47e260[15] = g_key_d_maj_47d910;
        g_47e260[16] = g_key_haut_47d918;
        g_47e260[17] = g_key_bas_47d920;
        g_47e260[18] = g_key_gauche_47d928;
        g_47e260[19] = g_key_droite_47d930;
        g_47e260[20] = g_key_entree_47d938;
        g_47e260[21] = g_key_pave_num_0_47d940;
        g_47e260[22] = g_key_pave_num_1_47d950;
        g_47e260[23] = g_key_pave_num_2_47d960;
        g_47e260[24] = g_key_pave_num_3_47d970;
        g_47e260[25] = g_key_pave_num_4_47d980;
        g_47e260[26] = g_key_pave_num_5_47d990;
        g_47e260[27] = g_key_pave_num_6_47d9a0;
        g_47e260[28] = g_key_pave_num_7_47d9b0;
        g_47e260[29] = g_key_pave_num_8_47d9c0;
        g_47e260[30] = g_key_pave_num_9_47d9d0;
        g_47e260[31] = g_key_pave_num_minus_47d9e0;
        g_47e260[32] = g_key_pave_num_plus_47d9f0;
        g_47e260[33] = g_key_pave_num_point_47da00;
        g_47e260[34] = g_key_pave_num_slash_47da10;
        return;
    case 4:
        g_47e260[0] = g_key_retroceso_47dba8;
        g_47e260[1] = g_key_tab_47dbb4;
        g_47e260[2] = g_key_intro_47dbb8;
        g_47e260[3] = g_key_espacio_47dbc0;
        g_47e260[4] = g_key_avpag_47dbc8;
        g_47e260[5] = g_key_repag_47dbd0;
        g_47e260[6] = g_key_inicio_47dbd8;
        g_47e260[7] = g_key_fin_47dbe0;
        g_47e260[8] = g_key_insert_47dbe8;
        g_47e260[9] = g_key_supr_47dbf0;
        g_47e260[10] = g_key_ctrl_izq_47dbf8;
        g_47e260[11] = g_key_mayus_izq_47dc08;
        g_47e260[12] = g_key_alt_izq_47dc18;
        g_47e260[13] = g_key_control_dcha_47dc20;
        g_47e260[14] = g_key_alt_dcha_47dc30;
        g_47e260[15] = g_key_mayus_dcha_47dc40;
        g_47e260[16] = g_key_arriba_47dc50;
        g_47e260[17] = g_key_abajo_47dc58;
        g_47e260[18] = g_key_izqda_47dc60;
        g_47e260[19] = g_key_dcha_47dc68;
        g_47e260[20] = g_key_intro_47dc70;
        g_47e260[21] = g_key_teclado_numerico_0_47dc78;
        g_47e260[22] = g_key_teclado_numerico_1_47dc90;
        g_47e260[23] = g_key_teclado_numerico_2_47dca8;
        g_47e260[24] = g_key_teclado_numerico_3_47dcc0;
        g_47e260[25] = g_key_teclado_numerico_4_47dcd8;
        g_47e260[26] = g_key_teclado_numerico_5_47dcf0;
        g_47e260[27] = g_key_teclado_numerico_6_47dd08;
        g_47e260[28] = g_key_teclado_numerico_7_47dd20;
        g_47e260[29] = g_key_teclado_numerico_8_47dd38;
        g_47e260[30] = g_key_teclado_numerico_9_47dd50;
        g_47e260[31] = g_key_teclado_numerico_minus_47dd68;
        g_47e260[32] = g_key_teclado_numerico_plus_47dd80;
        g_47e260[33] = g_key_teclado_numerico_point_47dd98;
        g_47e260[34] = g_key_teclado_numerico_slash_47ddb0;
        return;
    default:
        g_47e260[0] = g_key_bkspc_47d718;
        g_47e260[1] = g_key_tab_47d720;
        g_47e260[2] = g_key_return_47d728;
        g_47e260[3] = g_key_space_47d730;
        g_47e260[4] = g_key_pgup_47d738;
        g_47e260[5] = g_key_pgdown_47d740;
        g_47e260[6] = g_key_home_47d748;
        g_47e260[7] = g_key_end_47d750;
        g_47e260[8] = g_key_ins_47d754;
        g_47e260[9] = g_key_del_47d758;
        g_47e260[10] = g_key_l_ctrl_47d760;
        g_47e260[11] = g_key_l_shift_47d768;
        g_47e260[12] = g_key_l_alt_47d770;
        g_47e260[13] = g_key_r_ctrl_47d778;
        g_47e260[14] = g_key_r_alt_47d780;
        g_47e260[15] = g_key_r_shift_47d788;
        g_47e260[16] = g_key_up_47d790;
        g_47e260[17] = g_key_down_47d798;
        g_47e260[18] = g_key_left_47d7a0;
        g_47e260[19] = g_key_right_47d7a8;
        g_47e260[20] = g_key_enter_47d7b0;
        g_47e260[21] = g_key_numpad_0_47d7b8;
        g_47e260[22] = g_key_numpad_1_47d7c8;
        g_47e260[23] = g_key_numpad_2_47d7d8;
        g_47e260[24] = g_key_numpad_3_47d7e8;
        g_47e260[25] = g_key_numpad_4_47d7f8;
        g_47e260[26] = g_key_numpad_5_47d808;
        g_47e260[27] = g_key_numpad_6_47d818;
        g_47e260[28] = g_key_numpad_7_47d828;
        g_47e260[29] = g_key_numpad_8_47d838;
        g_47e260[30] = g_key_numpad_9_47d848;
        g_47e260[31] = g_key_numpad_minus_47d858;
        g_47e260[32] = g_key_numpad_plus_47d868;
        g_47e260[33] = g_key_numpad_point_47d878;
        g_47e260[34] = g_key_numpad_slash_47d888;
        return;
    }
}

/* Unused names: they keep the next functions identical. */
typedef char pad_43ab80_n1[1], pad_43ab80_n2[1], pad_43ab80_n3[1], pad_43ab80_n4[1], pad_43ab80_n5[1], pad_43ab80_n6[1], pad_43ab80_n7[1], pad_43ab80_n8[1], pad_43ab80_n9[1], pad_43ab80_n10[1], pad_43ab80_n11[1], pad_43ab80_n12[1], pad_43ab80_n13[1], pad_43ab80_n14[1], pad_43ab80_n15[1], pad_43ab80_n16[1];
extern u8 g_49a720[0x100];

/* Key states: 3 when a key has just gone down, 1 while it stays down, 0 when it is up. */
/* FUNCTION 0x0043ab80 */
void Func_43ab80(void)
{
    u32 i;

    for (i = 0; i < 0x100; i++) {
        if (g_49a720[i] == 0x80) {
            if ((g_48cdf0[i] & 1) == 0)
                g_48cdf0[i] = 3;
            else
                g_48cdf0[i] = 1;
        } else
            g_48cdf0[i] = 0;
    }
}

/* Returns 1 when no other row with field_00 and field_04 both 1 uses one of this row's nine values. */
/* FUNCTION 0x0043abd0 */
s32 Func_43abd0(s32 row)
{
    s32 r = 1;
    s32 j;
    s32 i;
    s32 k;

    for (j = 0; j < 4; j++) {
        if (j != row && g_47d070[j].field_00 == 1 && g_47d070[j].field_04 == 1) {
            for (i = 0; i < 9; i++)
                for (k = 0; k < 9; k++)
                    if (g_47d070[j].field_08.v[k] == g_47d070[row].field_08.v[i])
                        r = 0;
        }
    }
    return r;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_43ac60_n17[1], pad_43ac60_n18[1], pad_43ac60_n19[1], pad_43ac60_n20[1], pad_43ac60_n21[1], pad_43ac60_n22[1];
/* Returns 1 when another row with field_00 == 1 has id, or when id is among this row's first count values. */
/* FUNCTION 0x0043ac60 */
s32 Func_43ac60(s32 row, u32 count, u8 id)
{
    u32 j;
    u32 k;
    u32 i;

    for (j = 0; j < 4; j++) {
        if (j != row && g_47d070[j].field_00 == 1) {
            for (i = 0; i < 9; i++)
                if (g_47d070[j].field_08.v[i] == id)
                    return 1;
        }
    }
    if (count != 0) {
        for (k = 0; k < count; k++)
            if (g_47d070[row].field_08.v[k] == id)
                return 1;
    }
    return 0;
}

/* FUNCTION 0x0043ad00 */
void Func_43ad00(s32 i)
{
    g_47d070[i].field_48.v[0] = g_47d070[i].field_08.v[0];
    g_47d070[i].field_48.v[1] = g_47d070[i].field_08.v[1];
    g_47d070[i].field_48.v[2] = g_47d070[i].field_08.v[2];
    g_47d070[i].field_48.v[3] = g_47d070[i].field_08.v[3];
    g_47d070[i].field_48.v[4] = g_47d070[i].field_08.v[4];
    g_47d070[i].field_48.v[5] = g_47d070[i].field_08.v[5];
    g_47d070[i].field_48.v[6] = g_47d070[i].field_08.v[6];
    g_47d070[i].field_6c[1] = g_47d070[i].field_08.v[7];
    g_47d070[i].field_6c[2] = g_47d070[i].field_08.v[8];
    g_47d070[i].field_6c[5] = -1;
}
u16 Func_4512e0(s32 i, s32 a, s32 b);
/* MRRemapInput_4512a0(s32, void *, void *) is left undeclared: a prototype here
 * changes register choices in later functions. */
#ifdef FROGGER_PORT   /* C++ needs a declaration */
void MRRemapInput_4512a0(s32 i, void *a, void *b);
#endif

/* Give every row a free slot 0-3: fixed ones first, then type 1, then empty rows. */
/* FUNCTION 0x0043ad90 */
void Func_43ad90(void)
{
    s32 used[4];
    s32 *q;
    s32 j;
    ROW84 *p;
    s32 n;
    ROW84 *r;

    q = &g_47d070[0].field_44;
    memset(used, 0xff, sizeof(used));
    for (; q < &g_47d070[4].field_44; q += 0x21)
        *q = -1;
    for (p = g_47d070; p < &g_47d070[4]; p++) {
        if ((u32)p->field_00 > 1) {
            n = p->field_00 - 2;
            used[n] = 1;
            p->field_44 = n;
            Func_4512e0(n, 1, 0);
        }
    }
    for (j = 0, r = g_47d070; r < &g_47d070[4]; r++, j++) {
        if (r->field_00 == 1) {
            for (n = 0; used[n] != -1; n++)
                ;
            r->field_44 = n;
            used[n] = 1;
            Func_4512e0(n, 0, 1);
            Func_43ad00(j);
            MRRemapInput_4512a0(n, 0, &r->field_48);
        }
    }
    for (r = g_47d070; r < &g_47d070[4]; r++) {
        if (r->field_00 == 0) {
            for (n = 0; used[n] != -1; n++)
                ;
            r->field_44 = n;
            Func_4512e0(n, 0, 0);
        }
    }
}

extern s32 g_48cf64;

/* Writes the name of key id in line g_48cf64, from its fourth character. */
/* FUNCTION 0x0043aec0 */
void Func_43aec0(s32 unused, s32 id)
{
    char *d = g_47d3d0[g_48cf64] + 3;
    char *s = *g_47e2f0[id];
    char c;

    if (*s) {
        do {
            c = *s;
            *d++ = c;
            s++;
        } while (*s);
    }
    *d = 0;
}

/* Puts "_" there in line i. */
/* FUNCTION 0x0043af00 */
void Func_43af00(s32 i)
{
    char *p = g_47d3d0[i] + 3;

    p[0] = '_';
    p[1] = 0;
}

/* Unused names: they keep the next functions identical. */
typedef char pad_43af20_n23[1], pad_43af20_n24[1], pad_43af20_n25[1], pad_43af20_n26[1], pad_43af20_n27[1], pad_43af20_n28[1], pad_43af20_n29[1], pad_43af20_n30[1], pad_43af20_n31[1], pad_43af20_n32[1], pad_43af20_n33[1], pad_43af20_n34[1], pad_43af20_n35[1], pad_43af20_n36[1], pad_43af20_n37[1], pad_43af20_n38[1], pad_43af20_n39[1], pad_43af20_n40[1], pad_43af20_n41[1], pad_43af20_n42[1], pad_43af20_n43[1], pad_43af20_n44[1], pad_43af20_n45[1];

extern s32 g_48cf74;
extern s32 g_48cf70;
extern s32 g_48cf5c;
s32 Func_450150(void);
void Func_44ffb0(void);

extern PTR32(u8) g_48cda0[6];

extern PTR32(u8) g_48cef0;
extern s32 g_48cf24;
extern PTR32(void) g_48cd70[9];

extern PTR32(void) g_48cf2c;
extern PTR32(void) g_48cf98;
extern PTR32(void) g_48cf80[4];
extern PTR32(void) g_48cf68;
extern PTR32(void) g_48cd64;
extern PTR32(void) g_48cf40[5];
extern PTR32(void) g_48cf00[9];

extern s32 g_49509c;

extern PTR32(void) g_48cf00[9];
extern s32 g_48cf34;
extern s32 g_48cf28;

extern s32 g_Game_display_width_a_4951c8;
extern s32 g_4985bc;
extern s32 g_Game_display_height_49512c;
extern s32 g_48cde4;
extern u8 g_493770[];
extern PTR32(u8) g_484780[];
extern PTR32(u8) g_47d290[6];
extern PTR32(u8) g_47d3c0[4];
extern u8 g_491060[];
extern u8 g_494630[];

extern PTR32(u8) g_47d2a8[][9];
extern u8 g_47f370[];
extern u8 g_47f350[];
extern s32 g_48cf60;
extern s32 g_48cf54;
extern s32 g_48cf94;
extern s32 g_48cd60;
extern s32 g_48cd68;
extern s32 g_48cf6c;
u8 *MRCreate2DSprite_453f50(s16 x, s16 y, void *c, u8 *text, s32 e);
void *MRAllocateTextArea_459680(s32 a, void *b, void *c, s32 d, s16 x, s16 y, s16 w, s32 h);

/* Unused names: they keep the next functions identical. */
typedef char pad_43af20_n46[1], pad_43af20_n47[1], pad_43af20_n48[1];
/* FUNCTION 0x0043af20 */
void ChooseWINControllerStartup_43af20(void)
{
    u32 i;
    PTR32(u8) *p;
    u8 *t;
    u8 *o;
    s32 x;
    s32 k;
    PTR32(u8) *q;
    PTR32(void) *r;

    Func_43a460();
    g_48cde4 = g_47d070[0].field_00;
    g_48cf5c = 0;
    if (g_49509c == 1) {
        g_48cf2c = o = MRCreate2DSprite_453f50((g_Game_display_width_a_4951c8 >> 1) - g_493770[2], -0x20, PTR_OF(void *, g_4985bc), g_493770, 0);
        *(s32 *)(o + 0x14) = 0x20000;
    } else {
        g_48cf2c = MRCreate2DSprite_453f50((g_Game_display_width_a_4951c8 >> 1) - (g_493770[2] >> 1), -0x20, PTR_OF(void *, g_4985bc), g_493770, 0);
    }
    t = (g_484780 + 365)[g_48a99c];
    g_48cf98 = MRCreate2DSprite_453f50(0, (g_Game_display_height_49512c >> 1) - 0x44, PTR_OF(void *, g_4985bc), t, 0);
    ((u8 *)g_48cf98)[0x10] = 0;
    ((u8 *)g_48cf98)[0x11] = 0;
    ((u8 *)g_48cf98)[0x12] = 0;
    *(s16 *)((u8 *)g_48cf98 + 0xe) = 0x5a;
    if (g_49509c == 1) {
        *(s32 *)((u8 *)g_48cf98 + 0x14) = 0x20000;
        *(s16 *)((u8 *)g_48cf98 + 0x96) -= t[3];
    }
    t = (g_484780 + 365)[g_48a99c];
    x = (g_Game_display_width_a_4951c8 >> 1) - (t[2] >> 1);
    if (g_Game_display_width_a_4951c8 < 0x200)
        x = 0;
    g_48cef0 = MRCreate2DSprite_453f50(x, (g_Game_display_height_49512c >> 1) - 0x44, PTR_OF(void *, g_4985bc), t, 0);
    *(s16 *)(g_48cef0 + 0xe) = 0x50;
    if (g_49509c == 1) {
        *(s32 *)(g_48cef0 + 0x14) = 0x20000;
        *(s16 *)(g_48cef0 + 0x96) -= t[3];
    }
    *(u16 *)(g_48cef0 + 0xc) |= 1;
    x = (g_Game_display_width_a_4951c8 >> 1) - g_48cde4 * 0xa0 - 0x50;
    for (q = g_48cda0, p = g_47d290; p < &g_47d290[6]; q++, p++) {
        *q = MRCreate2DSprite_453f50(x, (g_Game_display_height_49512c >> 1) - 0x34, PTR_OF(void *, g_4985bc), *p, 0);
        x += 0xa0;
        (*q)[0x10] = 0;
        (*q)[0x11] = 0;
        (*q)[0x12] = 0;
        *(s16 *)(*q + 0xe) = 100;
    }
    x -= 0x280;
    for (r = g_48cf80, p = g_47d3c0; p < &g_47d3c0[4]; r++, p++) {
        *r = MRCreate2DSprite_453f50(x + 0x40, (g_Game_display_height_49512c >> 1) + 0x10, PTR_OF(void *, g_4985bc), *p, 0);
        x += 0xa0;
        ((u8 *)*r)[0x10] = 0;
        ((u8 *)*r)[0x11] = 0;
        ((u8 *)*r)[0x12] = 0;
        *(s16 *)((u8 *)*r + 0xe) = 100;
    }
    g_48cf68 = MRCreate2DSprite_453f50(-0x20, (g_Game_display_height_49512c >> 1) + 0x30, PTR_OF(void *, g_4985bc), g_491060, 0);
    g_48cd64 = MRCreate2DSprite_453f50(g_Game_display_width_a_4951c8, (g_Game_display_height_49512c >> 1) + 0x30, PTR_OF(void *, g_4985bc), g_494630, 0);
    for (k = 0; k < 5; k++) {
        u16 y;
        t = (g_484780 + 65)[g_48a99c];
        y = k << 4;
        g_48cf40[k] = MRCreate2DSprite_453f50(0, g_Game_display_height_49512c + y, PTR_OF(void *, g_4985bc), t, 0);
        if (g_49509c == 1) {
            *(s32 *)((u8 *)g_48cf40[k] + 0x14) = 0x20000;
            *(s16 *)((u8 *)g_48cf40[k] + 0x96) += y;
        }
    }
    for (i = 0; i < 9; i++) {
        t = g_47d2a8[g_48a99c][i];
        if (g_49509c == 1) {
            g_48cf00[i] = MRCreate2DSprite_453f50(g_Game_display_width_a_4951c8, (g_Game_display_height_49512c >> 1) + i * 0x18 - 0x68, PTR_OF(void *, g_4985bc), t, 0);
            *(s32 *)((u8 *)g_48cf00[i] + 0x14) = 0x20000;
        } else {
            g_48cf00[i] = MRCreate2DSprite_453f50(g_Game_display_width_a_4951c8, (s16)(i << 4) + (g_Game_display_height_49512c >> 1) - 0x44, PTR_OF(void *, g_4985bc), t, 0);
        }
    }
    for (i = 0; i < 9; i++) {
        t = g_47d2a8[g_48a99c][4];
        if (g_49509c == 1) {
            g_48cd70[i] = MRAllocateTextArea_459680(0, g_47f370, PTR_OF(void *, g_4985bc), 100, (-0xb0 - t[2]) * 2 - g_Game_display_width_a_4951c8 / 10 + g_Game_display_width_a_4951c8,
                             (g_Game_display_height_49512c >> 1) + i * 0x18 - 0x68, 0x140, 0x10);
        } else {
            g_48cd70[i] = MRAllocateTextArea_459680(0, g_47f350, PTR_OF(void *, g_4985bc), 100, g_Game_display_width_a_4951c8 / -10 - t[2] + g_Game_display_width_a_4951c8 - 0xc0,
                             (s16)(i << 4) + (g_Game_display_height_49512c >> 1) - 0x44, 0xa0, 0x10);
        }
    }
    g_48cf60 = 10;
    g_48cf54 = 2;
    g_48cf94 = 5;
    g_48cd60 = ((g_Game_display_width_a_4951c8 >> 1) - 0x50) / 16;
    g_48cd68 = (g_Game_display_width_a_4951c8 >> 1) / 16;
    t = g_47d2a8[g_48a99c][4];
    if (g_49509c == 1) {
        g_48cf94 = 10;
        x = g_Game_display_width_a_4951c8 / 10 + t[2] * 2;
    } else {
        x = g_Game_display_width_a_4951c8 / 10 + t[2];
    }
    g_48cf6c = x / 16;
    g_48cf24 = 0;
    g_48cf34 = 0;
    g_48cf28 = 0;
    Func_44ffb0();
    g_48cf70 = g_48cf74 = Func_450150();
}

extern u32 g_499f90;
/* A 400-byte input slot: u44fd00.c has all of its fields. */
typedef struct SLOT_499FC0 {
    u16 state;
    u16 flags;
    u8 field_04[396];
} SLOT_499FC0;
extern SLOT_499FC0 g_slots_499fc0[4];

/* Unused names: they keep the next functions identical. */
typedef char pad_43b490_n49[1], pad_43b490_n50[1], pad_43b490_n51[1], pad_43b490_n52[1], pad_43b490_n53[1], pad_43b490_n54[1], pad_43b490_n55[1], pad_43b490_n56[1], pad_43b490_n57[1], pad_43b490_n58[1], pad_43b490_n59[1], pad_43b490_n60[1], pad_43b490_n61[1], pad_43b490_n62[1], pad_43b490_n63[1], pad_43b490_n64[1], pad_43b490_n65[1], pad_43b490_n66[1], pad_43b490_n67[1], pad_43b490_n68[1], pad_43b490_n69[1], pad_43b490_n70[1], pad_43b490_n71[1], pad_43b490_n72[1], pad_43b490_n73[1], pad_43b490_n74[1], pad_43b490_n75[1];

/* Returns 1 when row can have id: 0 and 1 always; above that only when bit id - 2 of g_499f90 is clear, input
   slot id - 2 has flag 8, and no other row has that id. */
/* FUNCTION 0x0043b490 */
s32 Func_43b490(s32 row, u32 id)
{
    u32 j;

    if (id < 2)
        return 1;
    if ((g_499f90 & (1 << (id - 2))) == 0) {
        if ((g_slots_499fc0[id - 2].flags & 8) == 0)
            return 0;
        for (j = 0; j < 4; j++)
            if (j != row && g_47d070[j].field_00 == id)
                return 0;
        return 1;
    }
    return 0;
}

/* FUNCTION 0x0043b510 */
s32 Func_43b510(void)
{
    s32 r = 0;
    s32 j;

    g_48cf74 = Func_450150();
    if ((g_499f90 & 0x10000) || g_48cf70 != g_48cf74)
        Func_44ffb0();
    g_48cf70 = g_48cf74;
    for (j = 0; j < 4; j++) {
        if ((u32)g_47d070[j].field_00 > 1 && (g_slots_499fc0[g_47d070[j].field_00 - 2].flags & 8) == 0) {
            g_47d070[j].field_00 = 1;
            g_47d070[j].field_04 = Func_43abd0(j);
            if (g_47d070[j].field_04 == 0)
                g_47d070[j].field_00 = 0;
            if (g_48cf5c == j)
                r = 1;
        }
    }
    return r;
}
extern u32 g_MRFrame_number_l_49aa98;

/* FUNCTION 0x0043b5b0 */
void Func_43b5b0(void)
{
    s32 i;
    PTR32(u8) *pp;

    for (i = 0, pp = g_48cda0; pp < &g_48cda0[6]; pp++, i++) {
        if (g_47d070[g_48cf5c].field_00 == i) {
            if (g_MRFrame_number_l_49aa98 & 0xc)
                *(u16 *)(*pp + 0xc) &= 0xfffe;
            else
                *(u16 *)(*pp + 0xc) |= 1;
        } else
            *(u16 *)(*pp + 0xc) &= 0xfffe;
    }
}

/* FUNCTION 0x0043b610 */
void Func_43b610(void)
{
    if (g_47d070[g_48cf5c].field_00 == 1 && g_47d070[g_48cf5c].field_04 == 0) {
        if (g_MRFrame_number_l_49aa98 & 0xc) {
            *(u16 *)(g_48cef0 + 0xc) &= ~1;
            return;
        }
        *(u16 *)(g_48cef0 + 0xc) |= 1;
        return;
    }
    *(u16 *)(g_48cef0 + 0xc) |= 1;
}

/* Returns the highest id from 2 to 5 that the current row can have, or else 1. */
/* FUNCTION 0x0043b660 */
u32 Func_43b660(void)
{
    u32 i;
    u32 r = 1;

    for (i = 2; i < 6; i++)
        if (Func_43b490(g_48cf5c, i) == 1)
            r = i;
    return r;
}

/* Returns 1 when 0x43abd0 accepts every row whose field_00 is 1, and 0x43b490 every row with a higher one. */
/* FUNCTION 0x0043b6a0 */
s32 Func_43b6a0(void)
{
    s32 j = 0;
    s32 r = 1;
    ROW84 *p;

    for (p = g_47d070; p < &g_47d070[4]; p++, j++) {
        if (p->field_00 == 1 && Func_43abd0(j) == 0)
            r = 0;
        if ((u32)p->field_00 > 1 && Func_43b490(j, p->field_00) == 0)
            r = 0;
    }
    return r;
}
s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);

s32 MRSNDPlaySound_44c290(s32 id, s16 *pos, s32 a, s32 b);

extern s32 g_48cde8;
void MRChangeSprite_454160(void *o, void *p);
void Func_43b700(void);

extern u32 g_48cf58;
extern PTR32(void) g_47d280[];

/* Unused names: they keep the next functions identical. */
typedef char pad_43b700_n76[1], pad_43b700_n77[1], pad_43b700_n78[1], pad_43b700_n79[1], pad_43b700_n80[1], pad_43b700_n81[1], pad_43b700_n82[1], pad_43b700_n83[1], pad_43b700_n84[1], pad_43b700_n85[1], pad_43b700_n86[1], pad_43b700_n87[1], pad_43b700_n88[1], pad_43b700_n89[1], pad_43b700_n90[1], pad_43b700_n91[1], pad_43b700_n92[1], pad_43b700_n93[1], pad_43b700_n94[1], pad_43b700_n95[1];

/* Frog selection screen: one step of the frog-choice state machine. */
/* FUNCTION 0x0043b700 */
void Func_43b700(void)
{
    s32 x;
    u32 i;

    Func_43b610();
    Func_43b5b0();
    g_48cf58 = Func_43b660();
    switch (g_48cde8) {
    case 0:
        g_48cde8 = 1;
        return;
    case 1:
        if (Func_43b510() == 1)
            g_48cde8 = 4;
        if (g_48cdf0[1] & 2) {
            if (Func_43b6a0() == 1) {
                g_48cf24 = 9;
                g_48cf34 = 0;
                g_48cf28 = 0;
                MRSNDPlaySound_44c290(0x14, 0, 0, 0);
            } else
                MRSNDPlaySound_44c290(3, 0, 0, 0);
        }
        if (g_48cdf0[0x1c] & 2) {
            g_47d070[g_48cf5c].field_00 = g_48cde4;
            MRSNDPlaySound_44c290(0x18, 0, 0, 0);
            if (g_48cde4 == 1)
                g_47d070[g_48cf5c].field_04 = Func_43abd0(g_48cf5c);
        }
        if ((g_48cdf0[0x3d] & 2) && g_48cde4 == 1) {
            g_48cf24 = 5;
            MRSNDPlaySound_44c290(0x18, 0, 0, 0);
        }
        if ((g_48cdf0[0xcb] & 2) && g_48cde4 != 0) {
            g_48cde4--;
            MRSNDPlaySound_44c290(6, 0, 0, 0);
            g_48cf28 = 0;
            g_48cde8 = 3;
        }
        if ((g_48cdf0[0xcd] & 2) && (u32)g_48cde4 < g_48cf58) {
            g_48cde4++;
            MRSNDPlaySound_44c290(6, 0, 0, 0);
            g_48cf28 = 0;
            g_48cde8 = 2;
        }
        if ((g_48cdf0[0x3b] & 2) && g_48cf5c != 0) {
            g_48cf5c--;
            MRSNDPlaySound_44c290(7, 0, 0, 0);
            g_48cde8 = 5;
        }
        if ((g_48cdf0[0x3c] & 2) && (u32)g_48cf5c < 3) {
            g_48cf5c++;
            MRSNDPlaySound_44c290(7, 0, 0, 0);
            g_48cde8 = 5;
            return;
        }
        break;
    case 2:
        g_48cda0[g_48cde4 - 1][0x10] -= 7;
        g_48cda0[g_48cde4 - 1][0x11] -= 7;
        g_48cda0[g_48cde4 - 1][0x12] -= 7;
        if ((u32)(g_48cde4 - 1) > 1) {
            ((u8 *)g_48cf80[g_48cde4 - 3])[0x10] -= 7;
            ((u8 *)g_48cf80[g_48cde4 - 3])[0x11] -= 7;
            ((u8 *)g_48cf80[g_48cde4 - 3])[0x12] -= 7;
        }
        g_48cda0[g_48cde4][0x10] += 7;
        g_48cda0[g_48cde4][0x11] += 7;
        g_48cda0[g_48cde4][0x12] += 7;
        if ((u32)g_48cde4 > 1) {
            ((u8 *)g_48cf80[g_48cde4 - 2])[0x10] += 7;
            ((u8 *)g_48cf80[g_48cde4 - 2])[0x11] += 7;
            ((u8 *)g_48cf80[g_48cde4 - 2])[0x12] += 7;
        }
        for (i = 0; i < 6; i++)
            *(s16 *)(g_48cda0[i] + 0x94) -= (s16)g_48cf60;
        for (i = 0; i < 4; i++)
            *(s16 *)((u8 *)g_48cf80[i] + 0x94) -= (s16)g_48cf60;
        if (++g_48cf28 == 0x10) {
            if (Func_43b490(g_48cf5c, g_48cde4) == 1)
                g_48cde8 = 1;
            else
                g_48cde4++;
            g_48cf28 = 0;
            return;
        }
        break;
    case 3:
        g_48cda0[g_48cde4 + 1][0x10] -= 7;
        g_48cda0[g_48cde4 + 1][0x11] -= 7;
        g_48cda0[g_48cde4 + 1][0x12] -= 7;
        if ((u32)(g_48cde4 + 1) > 1) {
            ((u8 *)g_48cf80[g_48cde4 - 1])[0x10] -= 7;
            ((u8 *)g_48cf80[g_48cde4 - 1])[0x11] -= 7;
            ((u8 *)g_48cf80[g_48cde4 - 1])[0x12] -= 7;
        }
        g_48cda0[g_48cde4][0x10] += 7;
        g_48cda0[g_48cde4][0x11] += 7;
        g_48cda0[g_48cde4][0x12] += 7;
        if ((u32)g_48cde4 > 1) {
            ((u8 *)g_48cf80[g_48cde4 - 2])[0x10] += 7;
            ((u8 *)g_48cf80[g_48cde4 - 2])[0x11] += 7;
            ((u8 *)g_48cf80[g_48cde4 - 2])[0x12] += 7;
        }
        for (i = 0; i < 6; i++) {
            u8 *o = g_48cda0[i];
            *(s16 *)(o + 0x94) += (s16)g_48cf60;
        }
        for (i = 0; i < 4; i++)
            *(s16 *)((u8 *)g_48cf80[i] + 0x94) += (s16)g_48cf60;
        if (++g_48cf28 == 0x10) {
            if (Func_43b490(g_48cf5c, g_48cde4) == 1)
                g_48cde8 = 1;
            else
                g_48cde4--;
            g_48cf28 = 0;
            return;
        }
        break;
    case 4:
    case 5:
        if (g_48cf34 == 0) {
            *(s16 *)((u8 *)g_48cf2c + 0x96) -= (s16)g_48cf54;
            for (i = 0; i < 6; i++) {
                if (i == (u32)g_48cde4) {
                    g_48cda0[i][0x10] -= 8;
                    g_48cda0[i][0x11] -= 8;
                    g_48cda0[i][0x12] -= 8;
                    if (i > 1) {
                        ((u8 *)g_48cf80[i - 2])[0x10] -= 8;
                        ((u8 *)g_48cf80[i - 2])[0x11] -= 8;
                        ((u8 *)g_48cf80[i - 2])[0x12] -= 8;
                    }
                } else {
                    g_48cda0[i][0x10] -= 1;
                    g_48cda0[i][0x11] -= 1;
                    g_48cda0[i][0x12] -= 1;
                    if (i > 1) {
                        ((u8 *)g_48cf80[i - 2])[0x10] -= 1;
                        ((u8 *)g_48cf80[i - 2])[0x11] -= 1;
                        ((u8 *)g_48cf80[i - 2])[0x12] -= 1;
                    }
                }
            }
            if (++g_48cf28 == 0x10) {
                MRChangeSprite_454160(g_48cf2c, g_47d280[g_48cf5c]);
                g_48cf28 = 0;
                g_48cf34 = 1;
                g_48cde4 = g_47d070[g_48cf5c].field_00;
                if (g_48cde4 == 1)
                    g_47d070[g_48cf5c].field_04 = Func_43abd0(g_48cf5c);
                if (Func_43b490(g_48cf5c, g_48cde4) == 0) {
                    g_48cde4 = 0;
                    g_47d070[g_48cf5c].field_00 = 0;
                }
                x = (g_Game_display_width_a_4951c8 >> 1) - g_48cde4 * 0xa0 - 0x50;
                for (i = 0; i < 6; i++, x += 0xa0)
                    *(s16 *)(g_48cda0[i] + 0x94) = x;
                x -= 0x280;
                for (i = 0; i < 4; i++) {
                    *(s16 *)((u8 *)g_48cf80[i] + 0x94) = x + 0x40;
                    x += 0xa0;
                }
                return;
            }
        } else {
            *(s16 *)((u8 *)g_48cf2c + 0x96) += (s16)g_48cf54;
            for (i = 0; i < 6; i++) {
                if (i == (u32)g_48cde4) {
                    g_48cda0[i][0x10] += 8;
                    g_48cda0[i][0x11] += 8;
                    g_48cda0[i][0x12] += 8;
                    if (i > 1) {
                        ((u8 *)g_48cf80[i - 2])[0x10] += 8;
                        ((u8 *)g_48cf80[i - 2])[0x11] += 8;
                        ((u8 *)g_48cf80[i - 2])[0x12] += 8;
                    }
                } else {
                    g_48cda0[i][0x10] += 1;
                    g_48cda0[i][0x11] += 1;
                    g_48cda0[i][0x12] += 1;
                    if (i > 1) {
                        ((u8 *)g_48cf80[i - 2])[0x10] += 1;
                        ((u8 *)g_48cf80[i - 2])[0x11] += 1;
                        ((u8 *)g_48cf80[i - 2])[0x12] += 1;
                    }
                }
            }
            if (++g_48cf28 == 0x10) {
                g_48cde8 = 1;
                g_48cf28 = 0;
                g_48cf34 = 0;
            }
        }
        break;
    }
}

void MRBuildText_4599e0(void *o, void *line, s32 a);
extern s32 g_48cf90;

/* Unused names: they keep the next functions identical. */
typedef char pad_43be70_n96[1];
extern u32 g_47d5f8[11][2];

/* FUNCTION 0x0043be70 */
void Func_43be70(void)
{
    s32 i;

    Func_43b610();
    switch (g_48cf90) {
    case 0:
        *(u16 *)(g_48cda0[1] + 0xc) &= 0xfffe;
        Func_43a410(g_48cf5c);
        for (i = 0; i < 9; i++)
            MRBuildText_4599e0(g_48cd70[i], g_47d5f8[i], 0);
        g_48cf90 = 1;
        break;
    case 1:
        if (g_48cdf0[1] & 2) {
            g_48cf24 = 6;
            Func_43a400();
            for (i = 0; i < 9; i++)
                MRBuildText_4599e0(g_48cd70[i], &g_47d650, 0);
            MRSNDPlaySound_44c290(0x14, 0, 0, 0);
        }
        if (g_48cdf0[0x3b] & 2) {
            g_48cf24 = 7;
            MRSNDPlaySound_44c290(0x18, 0, 0, 0);
            Func_43a400();
            for (i = 0; i < 9; i++)
                MRBuildText_4599e0(g_48cd70[i], &g_47d650, 0);
        }
        break;
    }
}
extern s32 g_48cf30;

void Func_43aec0(s32 unused, s32 id);
void Func_43af00(s32 i);

/* FUNCTION 0x0043bf70 */
void Func_43bf70(void)
{
    u32 i;
    s32 found;
    s32 r;

    *(u16 *)(g_48cef0 + 0xc) |= 1;
    switch (g_48cf30) {
    case 0:
        g_48cf64 = 0;
        Func_43a3a0(g_48cf5c);
        g_48cf30 = 1;
        Func_43af00(g_48cf64);
        MRBuildText_4599e0(g_48cd70[g_48cf64], g_47d5f8[g_48cf64], 0);
        return;
    case 1:
        if (g_48cdf0[1] & 2) {
            g_48cf24 = 8;
            Func_43a3d0(g_48cf5c);
            MRSNDPlaySound_44c290(0x14, 0, 0, 0);
            return;
        }
        found = 0;
        for (i = 0; i < 0x100; i++) {
            if (g_48cdf0[i] & 2) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            if (g_47e2f0[i] != NULL) {
                if (Func_43ac60(g_48cf5c, g_48cf64, i) == 0) {
                    g_47d070[g_48cf5c].field_08.v[g_48cf64] = i;
                    Func_43aec0(g_48cf64, i);
                    MRBuildText_4599e0(g_48cd70[g_48cf64], g_47d5f8[g_48cf64], 0);
                    MRSNDPlaySound_44c290(0xc, 0, 0, 0);
                    g_48cf34 = 0;
                    g_48cf28 = 0;
                    g_48cf30 = 2;
                    return;
                }
                MRSNDPlaySound_44c290(3, 0, 0, 0);
                return;
            }
            MRSNDPlaySound_44c290(3, 0, 0, 0);
            return;
        }
        break;
    case 2:
        if (g_48cf34 == 0) {
            ((u8 *)g_48cf00[g_48cf64])[0x10] -= 7;
            ((u8 *)g_48cf00[g_48cf64])[0x11] -= 7;
            ((u8 *)g_48cf00[g_48cf64])[0x12] -= 7;
            if (++g_48cf28 == 0x10) {
                g_48cf28 = 0;
                g_48cf34 = 1;
                if (g_48cf64 != 8) {
                    Func_43af00(g_48cf64 + 1);
                    MRBuildText_4599e0(g_48cd70[g_48cf64 + 1], g_47d5f8[g_48cf64 + 1], 0);
                    return;
                }
            }
        } else {
            if (g_48cf64 != 8) {
                ((u8 *)g_48cf00[g_48cf64 + 1])[0x10] += 7;
                ((u8 *)g_48cf00[g_48cf64 + 1])[0x11] += 7;
                ((u8 *)g_48cf00[g_48cf64 + 1])[0x12] += 7;
            }
            if (++g_48cf28 == 0x10) {
                g_48cf28 = 0;
                g_48cf34 = 0;
                if (++g_48cf64 == 9) {
                    r = Func_43abd0(g_48cf5c);
                    g_48cf24 = 8;
                    g_47d070[g_48cf5c].field_04 = r;
                    return;
                }
                g_48cf30 = 1;
            }
        }
        break;
    }
}
void HSUpdateScrollyCamera_42e790(void);
void Func_43ab80(void);
extern s32 g_Option_page_request_g_498500;
extern PTR32(u8) g_47d360[];
extern PTR32(u8) g_47d378[];
extern PTR32(u8) g_47d390[];

/* Unused names: they keep the next functions identical. */
typedef char pad_43c260_n97[1];
extern PTR32(u8) g_47d3a8[];
void HSUpdateFlying_42ee70(void);

/* Unused names: they keep the next functions identical. */
typedef char pad_43c260_n98[1], pad_43c260_n99[1], pad_43c260_n100[1], pad_43c260_n101[1], pad_43c260_n102[1], pad_43c260_n103[1], pad_43c260_n104[1], pad_43c260_n105[1], pad_43c260_n106[1], pad_43c260_n107[1], pad_43c260_n108[1], pad_43c260_n109[1], pad_43c260_n110[1];

/* Frog selection screen: one step of the screen-change state machine. */
/* FUNCTION 0x0043c260 */
void ChooseWINControllerUpdate_43c260(void)
{
    u32 i;
    PTR32(u8) *pb;
    PTR32(void) *v;
    PTR32(u8) *pa;
    u8 c;
    PTR32(u8) *qa;
    u32 k;
    PTR32(u8) *pp;
    PTR32(u8) *qq;
    PTR32(u8) *qb;

    Func_43ab80();
    HSUpdateScrollyCamera_42e790();
    HSUpdateFlying_42ee70();
    switch (g_48cf24) {
    case 0:
        MRChangeSprite_454160(g_48cf40[0], g_47d360[g_48a99c]);
        MRChangeSprite_454160(g_48cf40[1], g_47d378[g_48a99c]);
        MRChangeSprite_454160(g_48cf40[2], g_47d390[g_48a99c]);
        MRChangeSprite_454160(g_48cf40[3], (g_484780 + 80)[g_48a99c]);
        MRChangeSprite_454160(g_48cf40[4], (g_484780 + 65)[g_48a99c]);
        *(u16 *)((u8 *)g_48cf40[0] + 0xc) &= 0xfffe;
        *(u16 *)((u8 *)g_48cf40[1] + 0xc) &= 0xfffe;
        *(u16 *)((u8 *)g_48cf40[2] + 0xc) &= 0xfffe;
        *(u16 *)((u8 *)g_48cf40[3] + 0xc) &= 0xfffe;
        *(u16 *)((u8 *)g_48cf40[4] + 0xc) &= 0xfffe;
        g_48cf24 = 4;
        return;
    case 1:
        Func_43b700();
        return;
    case 2:
        Func_43be70();
        return;
    case 3:
        Func_43bf70();
        return;
    case 4:
        *(s16 *)((u8 *)g_48cf2c + 0x96) += (s16)g_48cf54;
        for (v = g_48cf40; v < &g_48cf40[5]; v++)
            *(s16 *)((u8 *)*v + 0x96) -= (s16)g_48cf94;
        *(s16 *)((u8 *)g_48cf68 + 0x94) += (s16)g_48cd68;
        *(s16 *)((u8 *)g_48cd64 + 0x94) -= (s16)g_48cd68;
        for (i = 0, pp = g_48cda0, qq = (PTR32(u8) *)&g_48cf80[-2]; pp < &g_48cda0[6]; qq++, pp++, i++) {
            if (i == (u32)g_48cde4) {
                (*pp)[0x10] += 8;
                (*pp)[0x11] += 8;
                (*pp)[0x12] += 8;
                if (pp > &g_48cda0[1]) {
                    (*qq)[0x10] += 8;
                    (*qq)[0x11] += 8;
                    (*qq)[0x12] += 8;
                }
            } else {
                (*pp)[0x10] += 1;
                (*pp)[0x11] += 1;
                (*pp)[0x12] += 1;
                if (pp > &g_48cda0[1]) {
                    (*qq)[0x10] += 1;
                    (*qq)[0x11] += 1;
                    (*qq)[0x12] += 1;
                }
            }
        }
        if (++g_48cf28 == 0x10) {
            g_48cde8 = 0;
            g_48cf28 = 0;
            g_48cf24 = 1;
            return;
        }
        break;
    case 5:
        if (g_48cf34 == 0) {
            for (qb = (PTR32(u8) *)&g_48cf80[-2], pb = g_48cda0; pb < &g_48cda0[6]; qb++, pb++) {
                if (pb != &g_48cda0[1]) {
                    (*pb)[0x10] -= 1;
                    (*pb)[0x11] -= 1;
                    (*pb)[0x12] -= 1;
                    if (pb > &g_48cda0[1]) {
                        (*qb)[0x10] -= 1;
                        (*qb)[0x11] -= 1;
                        (*qb)[0x12] -= 1;
                    }
                }
            }
            for (v = g_48cf40; v < &g_48cf40[5]; v++)
                *(s16 *)((u8 *)*v + 0x96) += (s16)g_48cf94;
            *(s16 *)((u8 *)g_48cf68 + 0x94) -= (s16)g_48cd68;
            *(s16 *)((u8 *)g_48cd64 + 0x94) += (s16)g_48cd68;
            if (++g_48cf28 == 0x10) {
                g_48cf34 = 1;
                g_48cf28 = 0;
                MRChangeSprite_454160(g_48cf40[3], g_47d3a8[g_48a99c]);
                MRChangeSprite_454160(g_48cf40[4], (g_484780 + 65)[g_48a99c]);
                *(u16 *)((u8 *)g_48cf40[0] + 0xc) |= 1;
                *(u16 *)((u8 *)g_48cf40[1] + 0xc) |= 1;
                *(u16 *)((u8 *)g_48cf40[2] + 0xc) |= 1;
                *(u16 *)((u8 *)g_48cf40[3] + 0xc) &= 0xfffe;
                *(u16 *)((u8 *)g_48cf40[4] + 0xc) &= 0xfffe;
                return;
            }
        } else {
            for (v = g_48cf40; v < &g_48cf40[5]; v++)
                *(s16 *)((u8 *)*v + 0x96) -= (s16)g_48cf94;
            *(s16 *)(g_48cda0[1] + 0x94) -= (s16)g_48cd60;
            for (v = g_48cf00; v < &g_48cf00[9]; v++)
                *(s16 *)((u8 *)*v + 0x94) -= (s16)g_48cf6c;
            if (++g_48cf28 == 0x10) {
                g_48cf90 = 0;
                g_48cf28 = 0;
                g_48cf34 = 0;
                g_48cf24 = 2;
                return;
            }
        }
        break;
    case 6:
        if (g_48cf34 == 0) {
            for (v = g_48cf40; v < &g_48cf40[5]; v++)
                *(s16 *)((u8 *)*v + 0x96) += (s16)g_48cf94;
            *(s16 *)(g_48cda0[1] + 0x94) += (s16)g_48cd60;
            for (v = g_48cf00; v < &g_48cf00[9]; v++)
                *(s16 *)((u8 *)*v + 0x94) += (s16)g_48cf6c;
            if (++g_48cf28 == 0x10) {
                g_48cf34 = 1;
                g_48cf28 = 0;
                MRChangeSprite_454160(g_48cf40[0], g_47d360[g_48a99c]);
                MRChangeSprite_454160(g_48cf40[1], g_47d378[g_48a99c]);
                MRChangeSprite_454160(g_48cf40[2], g_47d390[g_48a99c]);
                MRChangeSprite_454160(g_48cf40[3], (g_484780 + 80)[g_48a99c]);
                MRChangeSprite_454160(g_48cf40[4], (g_484780 + 65)[g_48a99c]);
                *(u16 *)((u8 *)g_48cf40[0] + 0xc) &= 0xfffe;
                *(u16 *)((u8 *)g_48cf40[1] + 0xc) &= 0xfffe;
                *(u16 *)((u8 *)g_48cf40[2] + 0xc) &= 0xfffe;
                *(u16 *)((u8 *)g_48cf40[3] + 0xc) &= 0xfffe;
                *(u16 *)((u8 *)g_48cf40[4] + 0xc) &= 0xfffe;
                return;
            }
        } else {
            for (v = g_48cf40; v < &g_48cf40[5]; v++)
                *(s16 *)((u8 *)*v + 0x96) -= (s16)g_48cf94;
            for (qb = (PTR32(u8) *)&g_48cf80[-2], pb = g_48cda0; pb < &g_48cda0[6]; qb++, pb++) {
                if (pb != &g_48cda0[1]) {
                    (*pb)[0x10] += 1;
                    (*pb)[0x11] += 1;
                    (*pb)[0x12] += 1;
                    if (pb > &g_48cda0[1]) {
                        (*qb)[0x10] += 1;
                        (*qb)[0x11] += 1;
                        (*qb)[0x12] += 1;
                    }
                }
            }
            *(s16 *)((u8 *)g_48cf68 + 0x94) += (s16)g_48cd68;
            *(s16 *)((u8 *)g_48cd64 + 0x94) -= (s16)g_48cd68;
            if (++g_48cf28 == 0x10) {
                g_48cde8 = 0;
                g_48cf34 = 0;
                g_48cf28 = 0;
                g_48cf24 = 1;
                return;
            }
        }
        break;
    case 7:
        if (g_48cf34 == 0) {
            for (v = g_48cf40; v < &g_48cf40[5]; v++)
                *(s16 *)((u8 *)*v + 0x96) += (s16)g_48cf94;
            for (pp = (PTR32(u8) *)&g_48cf00[1]; pp < (PTR32(u8) *)&g_48cf00[9]; pp++) {
                (*pp)[0x10] -= 7;
                (*pp)[0x11] -= 7;
                (*pp)[0x12] -= 7;
            }
            if (++g_48cf28 == 0x10) {
                g_48cf34 = 1;
                g_48cf28 = 0;
                MRChangeSprite_454160(g_48cf40[4], (g_484780 + 65)[g_48a99c]);
                *(u16 *)((u8 *)g_48cf40[0] + 0xc) |= 1;
                *(u16 *)((u8 *)g_48cf40[1] + 0xc) |= 1;
                *(u16 *)((u8 *)g_48cf40[2] + 0xc) |= 1;
                *(u16 *)((u8 *)g_48cf40[3] + 0xc) |= 1;
                *(u16 *)((u8 *)g_48cf40[4] + 0xc) &= 0xfffe;
                return;
            }
        } else {
            for (v = g_48cf40; v < &g_48cf40[5]; v++)
                *(s16 *)((u8 *)*v + 0x96) -= (s16)g_48cf94;
            ((u8 *)g_48cf98)[0x10] += 8;
            ((u8 *)g_48cf98)[0x11] += 8;
            ((u8 *)g_48cf98)[0x12] += 8;
            if (++g_48cf28 == 0x10) {
                g_48cf30 = 0;
                g_48cf34 = 0;
                g_48cf28 = 0;
                g_48cf24 = 3;
                return;
            }
        }
        break;
    case 8:
        if (g_48cf34 == 0) {
            for (v = g_48cf40; v < &g_48cf40[5]; v++)
                *(s16 *)((u8 *)*v + 0x96) += (s16)g_48cf94;
            ((u8 *)g_48cf98)[0x10] -= 8;
            ((u8 *)g_48cf98)[0x11] -= 8;
            ((u8 *)g_48cf98)[0x12] -= 8;
            if (++g_48cf28 == 0x10) {
                g_48cf34 = 1;
                g_48cf28 = 0;
                MRChangeSprite_454160(g_48cf40[3], g_47d3a8[g_48a99c]);
                MRChangeSprite_454160(g_48cf40[4], (g_484780 + 65)[g_48a99c]);
                *(u16 *)((u8 *)g_48cf40[0] + 0xc) |= 1;
                *(u16 *)((u8 *)g_48cf40[1] + 0xc) |= 1;
                *(u16 *)((u8 *)g_48cf40[2] + 0xc) |= 1;
                *(u16 *)((u8 *)g_48cf40[3] + 0xc) &= 0xfffe;
                *(u16 *)((u8 *)g_48cf40[4] + 0xc) &= 0xfffe;
                return;
            }
        } else {
            for (v = g_48cf40; v < &g_48cf40[5]; v++)
                *(s16 *)((u8 *)*v + 0x96) -= (s16)g_48cf94;
            for (pp = (PTR32(u8) *)g_48cf00; pp < (PTR32(u8) *)&g_48cf00[9]; pp++) {
                c = (*pp)[0x10];
                if (c != 0x80) {
                    (*pp)[0x10] = c + 7;
                    (*pp)[0x11] += 7;
                    (*pp)[0x12] += 7;
                }
            }
            if (++g_48cf28 == 0x10) {
                g_48cf90 = 0;
                g_48cf34 = 0;
                g_48cf28 = 0;
                g_48cf24 = 2;
                return;
            }
        }
        break;
    case 9:
        *(s16 *)((u8 *)g_48cf2c + 0x96) -= (s16)g_48cf54;
        for (k = 0, qa = (PTR32(u8) *)&g_48cf80[-2], pa = g_48cda0; pa < &g_48cda0[6]; qa++, pa++, k++) {
            if (k == (u32)g_48cde4) {
                (*pa)[0x10] -= 8;
                (*pa)[0x11] -= 8;
                (*pa)[0x12] -= 8;
                if (pa > &g_48cda0[1]) {
                    (*qa)[0x10] -= 8;
                    (*qa)[0x11] -= 8;
                    (*qa)[0x12] -= 8;
                }
            } else {
                (*pa)[0x10] -= 1;
                (*pa)[0x11] -= 1;
                (*pa)[0x12] -= 1;
                if (pa > &g_48cda0[1]) {
                    (*qa)[0x10] -= 1;
                    (*qa)[0x11] -= 1;
                    (*qa)[0x12] -= 1;
                }
            }
        }
        for (v = g_48cf40; v < &g_48cf40[5]; v++)
            *(s16 *)((u8 *)*v + 0x96) += (s16)g_48cf94;
        *(s16 *)((u8 *)g_48cf68 + 0x94) -= (s16)g_48cd68;
        *(s16 *)((u8 *)g_48cd64 + 0x94) += (s16)g_48cd68;
        if (++g_48cf28 == 0x10)
            g_Option_page_request_g_498500 = 9;
        break;
    }
}
void MRKill2DSprite_454080(void *p);
void MRFreeTextArea_459990(void *p);
void OptionsSaveSaveData_43d0e0(void);
void OptionsCameraMoveToOptions_445d50(void);

/* FUNCTION 0x0043cc20 */
void ChooseWINControllerShutdown_43cc20(void)
{
    s32 i;

    MRKill2DSprite_454080(g_48cf2c);
    MRKill2DSprite_454080(g_48cf98);
    MRKill2DSprite_454080(g_48cef0);
    for (i = 0; i < 6; i++)
        MRKill2DSprite_454080(g_48cda0[i]);
    for (i = 0; i < 4; i++)
        MRKill2DSprite_454080(g_48cf80[i]);
    MRKill2DSprite_454080(g_48cf68);
    MRKill2DSprite_454080(g_48cd64);
    for (i = 0; i < 5; i++)
        MRKill2DSprite_454080(g_48cf40[i]);
    for (i = 0; i < 9; i++)
        MRKill2DSprite_454080(g_48cf00[i]);
    for (i = 0; i < 9; i++)
        MRFreeTextArea_459990(g_48cd70[i]);
    Func_43ad90();
    OptionsSaveSaveData_43d0e0();
    OptionsCameraMoveToOptions_445d50();
    HSUpdateScrollyCamera_42e790();
}
/* ---- Variables ---- */
#ifndef FROGGER_PORT
s32 g_48cd60;
PTR32(void) g_48cd64;
s32 g_48cd68;
PTR32(void) g_48cd70[9];
PTR32(u8) g_48cda0[6];
SET9 g_48cdc0;
s32 g_48cde4;
s32 g_48cde8;
u8 g_48cdf0[0x100];
PTR32(u8) g_48cef0;
PTR32(void) g_48cf00[9];
s32 g_48cf24;
s32 g_48cf28;
PTR32(void) g_48cf2c;
s32 g_48cf30;
s32 g_48cf34;
PTR32(void) g_48cf40[5];
s32 g_48cf54;
u32 g_48cf58;
s32 g_48cf5c;
s32 g_48cf60;
s32 g_48cf64;
PTR32(void) g_48cf68;
s32 g_48cf6c;
s32 g_48cf70;
s32 g_48cf74;
PTR32(void) g_48cf80[4];
s32 g_48cf90;
s32 g_48cf94;
PTR32(void) g_48cf98;
#endif

#ifdef GAME_DATA    /* the values come from your own exe: tools/gen_data.py */
#include "names_u43a3a0.h"
ROW84 g_47d070[4] = {
#include "47d070.h"
};
PTR32(void) g_47d280[4] = {
#include "47d280.h"
};
PTR32(u8) g_47d290[6] = {
#include "47d290.h"
};
PTR32(u8) g_47d2a8[5][9] = {
#include "47d2a8.h"
};
PTR32(u8) g_47d360[6] = {
#include "47d360.h"
};
PTR32(u8) g_47d378[6] = {
#include "47d378.h"
};
PTR32(u8) g_47d390[6] = {
#include "47d390.h"
};
PTR32(u8) g_47d3a8[6] = {
#include "47d3a8.h"
};
PTR32(u8) g_47d3c0[4] = {
#include "47d3c0.h"
};
char g_47d3d0[11][0x32] = {
#include "47d3d0.h"
};
u32 g_47d5f8[11][2] = {
#include "47d5f8.h"
};
PTR32(u8) g_47d650 = {
#include "47d650.h"
};
u32 g_47d654[1] = {
#include "47d654.h"
};
u32 g_47d658[48] = {
#include "47d658.h"
};
char g_key_bkspc_47d718[8] = {
#include "47d718.h"
};
char g_key_tab_47d720[8] = {
#include "47d720.h"
};
char g_key_return_47d728[8] = {
#include "47d728.h"
};
char g_key_space_47d730[8] = {
#include "47d730.h"
};
char g_key_pgup_47d738[8] = {
#include "47d738.h"
};
char g_key_pgdown_47d740[8] = {
#include "47d740.h"
};
char g_key_home_47d748[8] = {
#include "47d748.h"
};
char g_key_end_47d750[4] = {
#include "47d750.h"
};
char g_key_ins_47d754[4] = {
#include "47d754.h"
};
char g_key_del_47d758[8] = {
#include "47d758.h"
};
char g_key_l_ctrl_47d760[8] = {
#include "47d760.h"
};
char g_key_l_shift_47d768[8] = {
#include "47d768.h"
};
char g_key_l_alt_47d770[8] = {
#include "47d770.h"
};
char g_key_r_ctrl_47d778[8] = {
#include "47d778.h"
};
char g_key_r_alt_47d780[8] = {
#include "47d780.h"
};
char g_key_r_shift_47d788[8] = {
#include "47d788.h"
};
char g_key_up_47d790[8] = {
#include "47d790.h"
};
char g_key_down_47d798[8] = {
#include "47d798.h"
};
char g_key_left_47d7a0[8] = {
#include "47d7a0.h"
};
char g_key_right_47d7a8[8] = {
#include "47d7a8.h"
};
char g_key_enter_47d7b0[8] = {
#include "47d7b0.h"
};
char g_key_numpad_0_47d7b8[16] = {
#include "47d7b8.h"
};
char g_key_numpad_1_47d7c8[16] = {
#include "47d7c8.h"
};
char g_key_numpad_2_47d7d8[16] = {
#include "47d7d8.h"
};
char g_key_numpad_3_47d7e8[16] = {
#include "47d7e8.h"
};
char g_key_numpad_4_47d7f8[16] = {
#include "47d7f8.h"
};
char g_key_numpad_5_47d808[16] = {
#include "47d808.h"
};
char g_key_numpad_6_47d818[16] = {
#include "47d818.h"
};
char g_key_numpad_7_47d828[16] = {
#include "47d828.h"
};
char g_key_numpad_8_47d838[16] = {
#include "47d838.h"
};
char g_key_numpad_9_47d848[16] = {
#include "47d848.h"
};
char g_key_numpad_minus_47d858[16] = {
#include "47d858.h"
};
char g_key_numpad_plus_47d868[16] = {
#include "47d868.h"
};
char g_key_numpad_point_47d878[16] = {
#include "47d878.h"
};
char g_key_numpad_slash_47d888[16] = {
#include "47d888.h"
};
char g_key_retarr_47d898[8] = {
#include "47d898.h"
};
char g_key_tab_47d8a0[8] = {
#include "47d8a0.h"
};
char g_key_retour_47d8a8[8] = {
#include "47d8a8.h"
};
char g_key_espace_47d8b0[8] = {
#include "47d8b0.h"
};
char g_key_pgpr_47d8b8[8] = {
#include "47d8b8.h"
};
char g_key_pgsv_47d8c0[8] = {
#include "47d8c0.h"
};
char g_key_origin_47d8c8[8] = {
#include "47d8c8.h"
};
char g_key_fin_47d8d0[8] = {
#include "47d8d0.h"
};
char g_key_inser_47d8d8[8] = {
#include "47d8d8.h"
};
char g_key_suppr_47d8e0[8] = {
#include "47d8e0.h"
};
char g_key_g_ctrl_47d8e8[8] = {
#include "47d8e8.h"
};
char g_key_g_maj_47d8f0[8] = {
#include "47d8f0.h"
};
char g_key_g_alt_47d8f8[8] = {
#include "47d8f8.h"
};
char g_key_d_ctrl_47d900[8] = {
#include "47d900.h"
};
char g_key_d_alt_47d908[8] = {
#include "47d908.h"
};
char g_key_d_maj_47d910[8] = {
#include "47d910.h"
};
char g_key_haut_47d918[8] = {
#include "47d918.h"
};
char g_key_bas_47d920[8] = {
#include "47d920.h"
};
char g_key_gauche_47d928[8] = {
#include "47d928.h"
};
char g_key_droite_47d930[8] = {
#include "47d930.h"
};
char g_key_entree_47d938[8] = {
#include "47d938.h"
};
char g_key_pave_num_0_47d940[16] = {
#include "47d940.h"
};
char g_key_pave_num_1_47d950[16] = {
#include "47d950.h"
};
char g_key_pave_num_2_47d960[16] = {
#include "47d960.h"
};
char g_key_pave_num_3_47d970[16] = {
#include "47d970.h"
};
char g_key_pave_num_4_47d980[16] = {
#include "47d980.h"
};
char g_key_pave_num_5_47d990[16] = {
#include "47d990.h"
};
char g_key_pave_num_6_47d9a0[16] = {
#include "47d9a0.h"
};
char g_key_pave_num_7_47d9b0[16] = {
#include "47d9b0.h"
};
char g_key_pave_num_8_47d9c0[16] = {
#include "47d9c0.h"
};
char g_key_pave_num_9_47d9d0[16] = {
#include "47d9d0.h"
};
char g_key_pave_num_minus_47d9e0[16] = {
#include "47d9e0.h"
};
char g_key_pave_num_plus_47d9f0[16] = {
#include "47d9f0.h"
};
char g_key_pave_num_point_47da00[16] = {
#include "47da00.h"
};
char g_key_pave_num_slash_47da10[16] = {
#include "47da10.h"
};
char g_key_ruckschritt_47da20[12] = {
#include "47da20.h"
};
char g_key_tab_47da2c[4] = {
#include "47da2c.h"
};
char g_key_return_47da30[8] = {
#include "47da30.h"
};
char g_key_leertaste_47da38[16] = {
#include "47da38.h"
};
char g_key_bildauf_47da48[8] = {
#include "47da48.h"
};
char g_key_bildab_47da50[8] = {
#include "47da50.h"
};
char g_key_pos1_47da58[8] = {
#include "47da58.h"
};
char g_key_ende_47da60[8] = {
#include "47da60.h"
};
char g_key_einfg_47da68[8] = {
#include "47da68.h"
};
char g_key_entf_47da70[8] = {
#include "47da70.h"
};
char g_key_l_strg_47da78[8] = {
#include "47da78.h"
};
char g_key_l_shift_47da80[8] = {
#include "47da80.h"
};
char g_key_l_alt_47da88[8] = {
#include "47da88.h"
};
char g_key_r_strg_47da90[8] = {
#include "47da90.h"
};
char g_key_r_alt_47da98[8] = {
#include "47da98.h"
};
char g_key_r_shift_47daa0[8] = {
#include "47daa0.h"
};
char g_key_auf_47daa8[4] = {
#include "47daa8.h"
};
char g_key_ab_47daac[4] = {
#include "47daac.h"
};
char g_key_links_47dab0[8] = {
#include "47dab0.h"
};
char g_key_rechts_47dab8[8] = {
#include "47dab8.h"
};
char g_key_enter_47dac0[8] = {
#include "47dac0.h"
};
char g_key_ziffernblock_0_47dac8[16] = {
#include "47dac8.h"
};
char g_key_ziffernblock_1_47dad8[16] = {
#include "47dad8.h"
};
char g_key_ziffernblock_2_47dae8[16] = {
#include "47dae8.h"
};
char g_key_ziffernblock_3_47daf8[16] = {
#include "47daf8.h"
};
char g_key_ziffernblock_4_47db08[16] = {
#include "47db08.h"
};
char g_key_ziffernblock_5_47db18[16] = {
#include "47db18.h"
};
char g_key_ziffernblock_6_47db28[16] = {
#include "47db28.h"
};
char g_key_ziffernblock_7_47db38[16] = {
#include "47db38.h"
};
char g_key_ziffernblock_8_47db48[16] = {
#include "47db48.h"
};
char g_key_ziffernblock_9_47db58[16] = {
#include "47db58.h"
};
char g_key_ziffernblock_minus_47db68[16] = {
#include "47db68.h"
};
char g_key_ziffernblock_plus_47db78[16] = {
#include "47db78.h"
};
char g_key_ziffernblock_point_47db88[16] = {
#include "47db88.h"
};
char g_key_ziffernblock_slash_47db98[16] = {
#include "47db98.h"
};
char g_key_retroceso_47dba8[12] = {
#include "47dba8.h"
};
char g_key_tab_47dbb4[4] = {
#include "47dbb4.h"
};
char g_key_intro_47dbb8[8] = {
#include "47dbb8.h"
};
char g_key_espacio_47dbc0[8] = {
#include "47dbc0.h"
};
char g_key_avpag_47dbc8[8] = {
#include "47dbc8.h"
};
char g_key_repag_47dbd0[8] = {
#include "47dbd0.h"
};
char g_key_inicio_47dbd8[8] = {
#include "47dbd8.h"
};
char g_key_fin_47dbe0[8] = {
#include "47dbe0.h"
};
char g_key_insert_47dbe8[8] = {
#include "47dbe8.h"
};
char g_key_supr_47dbf0[8] = {
#include "47dbf0.h"
};
char g_key_ctrl_izq_47dbf8[16] = {
#include "47dbf8.h"
};
char g_key_mayus_izq_47dc08[16] = {
#include "47dc08.h"
};
char g_key_alt_izq_47dc18[8] = {
#include "47dc18.h"
};
char g_key_control_dcha_47dc20[16] = {
#include "47dc20.h"
};
char g_key_alt_dcha_47dc30[16] = {
#include "47dc30.h"
};
char g_key_mayus_dcha_47dc40[16] = {
#include "47dc40.h"
};
char g_key_arriba_47dc50[8] = {
#include "47dc50.h"
};
char g_key_abajo_47dc58[8] = {
#include "47dc58.h"
};
char g_key_izqda_47dc60[8] = {
#include "47dc60.h"
};
char g_key_dcha_47dc68[8] = {
#include "47dc68.h"
};
char g_key_intro_47dc70[8] = {
#include "47dc70.h"
};
char g_key_teclado_numerico_0_47dc78[24] = {
#include "47dc78.h"
};
char g_key_teclado_numerico_1_47dc90[24] = {
#include "47dc90.h"
};
char g_key_teclado_numerico_2_47dca8[24] = {
#include "47dca8.h"
};
char g_key_teclado_numerico_3_47dcc0[24] = {
#include "47dcc0.h"
};
char g_key_teclado_numerico_4_47dcd8[24] = {
#include "47dcd8.h"
};
char g_key_teclado_numerico_5_47dcf0[24] = {
#include "47dcf0.h"
};
char g_key_teclado_numerico_6_47dd08[24] = {
#include "47dd08.h"
};
char g_key_teclado_numerico_7_47dd20[24] = {
#include "47dd20.h"
};
char g_key_teclado_numerico_8_47dd38[24] = {
#include "47dd38.h"
};
char g_key_teclado_numerico_9_47dd50[24] = {
#include "47dd50.h"
};
char g_key_teclado_numerico_minus_47dd68[24] = {
#include "47dd68.h"
};
char g_key_teclado_numerico_plus_47dd80[24] = {
#include "47dd80.h"
};
char g_key_teclado_numerico_point_47dd98[24] = {
#include "47dd98.h"
};
char g_key_teclado_numerico_slash_47ddb0[24] = {
#include "47ddb0.h"
};
char g_key_backspace_47ddc8[12] = {
#include "47ddc8.h"
};
char g_key_tab_47ddd4[4] = {
#include "47ddd4.h"
};
char g_key_invio_47ddd8[8] = {
#include "47ddd8.h"
};
char g_key_spazio_47dde0[8] = {
#include "47dde0.h"
};
char g_key_pgsu_47dde8[8] = {
#include "47dde8.h"
};
char g_key_pggia_47ddf0[8] = {
#include "47ddf0.h"
};
char g_key_home_47ddf8[8] = {
#include "47ddf8.h"
};
char g_key_fine_47de00[8] = {
#include "47de00.h"
};
char g_key_ins_47de08[8] = {
#include "47de08.h"
};
char g_key_canc_47de10[8] = {
#include "47de10.h"
};
char g_key_ctrl_sin_47de18[16] = {
#include "47de18.h"
};
char g_key_maiusc_sin_47de28[16] = {
#include "47de28.h"
};
char g_key_alt_sin_47de38[8] = {
#include "47de38.h"
};
char g_key_ctrl_des_47de40[16] = {
#include "47de40.h"
};
char g_key_alt_des_47de50[8] = {
#include "47de50.h"
};
char g_key_maiusc_des_47de58[12] = {
#include "47de58.h"
};
char g_key_su_47de64[4] = {
#include "47de64.h"
};
char g_key_gia_47de68[8] = {
#include "47de68.h"
};
char g_key_sinistra_47de70[16] = {
#include "47de70.h"
};
char g_key_destra_47de80[8] = {
#include "47de80.h"
};
char g_key_invio_47de88[8] = {
#include "47de88.h"
};
char g_key_tast_num_0_47de90[16] = {
#include "47de90.h"
};
char g_key_tast_num_1_47dea0[16] = {
#include "47dea0.h"
};
char g_key_tast_num_2_47deb0[16] = {
#include "47deb0.h"
};
char g_key_tast_num_3_47dec0[16] = {
#include "47dec0.h"
};
char g_key_tast_num_4_47ded0[16] = {
#include "47ded0.h"
};
char g_key_tast_num_5_47dee0[16] = {
#include "47dee0.h"
};
char g_key_tast_num_6_47def0[16] = {
#include "47def0.h"
};
char g_key_tast_num_7_47df00[16] = {
#include "47df00.h"
};
char g_key_tast_num_8_47df10[16] = {
#include "47df10.h"
};
char g_key_tast_num_9_47df20[16] = {
#include "47df20.h"
};
char g_key_tast_num_minus_47df30[16] = {
#include "47df30.h"
};
char g_key_tast_num_plus_47df40[16] = {
#include "47df40.h"
};
char g_key_tast_num_point_47df50[16] = {
#include "47df50.h"
};
char g_key_tast_num_slash_47df60[16] = {
#include "47df60.h"
};
u32 g_47df70[1] = {
#include "47df70.h"
};
u32 g_47df74[1] = {
#include "47df74.h"
};
u32 g_47df78[1] = {
#include "47df78.h"
};
u32 g_47df7c[1] = {
#include "47df7c.h"
};
u32 g_47df80[1] = {
#include "47df80.h"
};
u32 g_47df84[1] = {
#include "47df84.h"
};
u32 g_47df88[1] = {
#include "47df88.h"
};
u32 g_47df8c[1] = {
#include "47df8c.h"
};
u32 g_47df90[1] = {
#include "47df90.h"
};
u32 g_47df94[1] = {
#include "47df94.h"
};
u32 g_47df98[1] = {
#include "47df98.h"
};
u32 g_47df9c[1] = {
#include "47df9c.h"
};
u32 g_47dfa0[1] = {
#include "47dfa0.h"
};
u32 g_47dfa4[1] = {
#include "47dfa4.h"
};
u32 g_47dfa8[1] = {
#include "47dfa8.h"
};
u32 g_47dfac[1] = {
#include "47dfac.h"
};
u32 g_47dfb0[1] = {
#include "47dfb0.h"
};
u32 g_47dfb4[1] = {
#include "47dfb4.h"
};
u32 g_47dfb8[1] = {
#include "47dfb8.h"
};
u32 g_47dfbc[1] = {
#include "47dfbc.h"
};
u32 g_47dfc0[1] = {
#include "47dfc0.h"
};
u32 g_47dfc4[1] = {
#include "47dfc4.h"
};
u32 g_47dfc8[1] = {
#include "47dfc8.h"
};
u32 g_47dfcc[1] = {
#include "47dfcc.h"
};
u32 g_47dfd0[1] = {
#include "47dfd0.h"
};
u32 g_47dfd4[1] = {
#include "47dfd4.h"
};
u32 g_47dfd8[1] = {
#include "47dfd8.h"
};
u32 g_47dfdc[1] = {
#include "47dfdc.h"
};
u32 g_47dfe0[1] = {
#include "47dfe0.h"
};
u32 g_47dfe4[1] = {
#include "47dfe4.h"
};
u32 g_47dfe8[1] = {
#include "47dfe8.h"
};
u32 g_47dfec[1] = {
#include "47dfec.h"
};
u32 g_47dff0[1] = {
#include "47dff0.h"
};
u32 g_47dff4[1] = {
#include "47dff4.h"
};
u32 g_47dff8[1] = {
#include "47dff8.h"
};
u32 g_47dffc[1] = {
#include "47dffc.h"
};
u32 g_47e000[1] = {
#include "47e000.h"
};
u32 g_47e004[1] = {
#include "47e004.h"
};
u32 g_47e008[1] = {
#include "47e008.h"
};
u32 g_47e00c[1] = {
#include "47e00c.h"
};
u32 g_47e010[1] = {
#include "47e010.h"
};
u32 g_47e014[1] = {
#include "47e014.h"
};
u32 g_47e018[1] = {
#include "47e018.h"
};
u32 g_47e01c[1] = {
#include "47e01c.h"
};
u32 g_47e020[1] = {
#include "47e020.h"
};
u32 g_47e024[1] = {
#include "47e024.h"
};
u32 g_47e028[94] = {
#include "47e028.h"
};
u32 g_47e1a0[1] = {
#include "47e1a0.h"
};
u32 g_47e1a4[1] = {
#include "47e1a4.h"
};
u32 g_47e1a8[1] = {
#include "47e1a8.h"
};
u32 g_47e1ac[1] = {
#include "47e1ac.h"
};
u32 g_47e1b0[1] = {
#include "47e1b0.h"
};
u32 g_47e1b4[1] = {
#include "47e1b4.h"
};
u32 g_47e1b8[1] = {
#include "47e1b8.h"
};
u32 g_47e1bc[1] = {
#include "47e1bc.h"
};
u32 g_47e1c0[1] = {
#include "47e1c0.h"
};
u32 g_47e1c4[1] = {
#include "47e1c4.h"
};
u32 g_47e1c8[1] = {
#include "47e1c8.h"
};
u32 g_47e1cc[1] = {
#include "47e1cc.h"
};
u32 g_47e1d0[1] = {
#include "47e1d0.h"
};
u32 g_47e1d4[1] = {
#include "47e1d4.h"
};
u32 g_47e1d8[1] = {
#include "47e1d8.h"
};
u32 g_47e1dc[1] = {
#include "47e1dc.h"
};
u32 g_47e1e0[1] = {
#include "47e1e0.h"
};
u32 g_47e1e4[1] = {
#include "47e1e4.h"
};
u32 g_47e1e8[1] = {
#include "47e1e8.h"
};
u32 g_47e1ec[1] = {
#include "47e1ec.h"
};
u32 g_47e1f0[1] = {
#include "47e1f0.h"
};
u32 g_47e1f4[1] = {
#include "47e1f4.h"
};
u32 g_47e1f8[1] = {
#include "47e1f8.h"
};
u32 g_47e1fc[1] = {
#include "47e1fc.h"
};
u32 g_47e200[1] = {
#include "47e200.h"
};
u32 g_47e204[1] = {
#include "47e204.h"
};
u32 g_47e208[1] = {
#include "47e208.h"
};
u32 g_47e20c[1] = {
#include "47e20c.h"
};
u32 g_47e210[1] = {
#include "47e210.h"
};
u32 g_47e214[1] = {
#include "47e214.h"
};
u32 g_47e218[1] = {
#include "47e218.h"
};
u32 g_47e21c[1] = {
#include "47e21c.h"
};
u32 g_47e220[1] = {
#include "47e220.h"
};
u32 g_47e224[1] = {
#include "47e224.h"
};
u32 g_47e228[1] = {
#include "47e228.h"
};
u32 g_47e22c[1] = {
#include "47e22c.h"
};
u32 g_47e230[1] = {
#include "47e230.h"
};
u32 g_47e234[1] = {
#include "47e234.h"
};
u32 g_47e238[1] = {
#include "47e238.h"
};
u32 g_47e23c[1] = {
#include "47e23c.h"
};
u32 g_47e240[1] = {
#include "47e240.h"
};
u32 g_47e244[1] = {
#include "47e244.h"
};
u32 g_47e248[1] = {
#include "47e248.h"
};
u32 g_47e24c[1] = {
#include "47e24c.h"
};
u32 g_47e250[1] = {
#include "47e250.h"
};
u32 g_47e254[1] = {
#include "47e254.h"
};
u32 g_47e258[1] = {
#include "47e258.h"
};
u32 g_47e25c[1] = {
#include "47e25c.h"
};
PTR32(char) g_47e260[35] = {
#include "47e260.h"
};
PTR32(PTR32(char)) g_47e2f0[256] = {
#include "47e2f0.h"
};
#endif
