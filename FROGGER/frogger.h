/* Shared declarations for the rewritten FROGGER.EXE (v3.0e).
 * Names that are not yet understood keep their exe address, e.g. Func_409d90.
 * Struct fields that are not yet understood are named by offset (field_1c0). */
#ifndef FROGGER_H
#define FROGGER_H

typedef unsigned char  u8;
typedef unsigned short u16;
typedef signed char    s8;
typedef short          s16;
#ifdef FROGGER_PORT
typedef unsigned int   u32;
typedef int            s32;
#else
typedef unsigned long  u32;
typedef long           s32;
#endif

/* A pointer stored in game memory (struct fields, data tables). The port build keeps it at 4
 * bytes: an offset into the game memory window (the port's prelude defines P and FP). */
#ifdef FROGGER_PORT
#define PTR32(T) P<T>
#define FPTR32(R, CC, name, args) FP<R args> name
#else
#define PTR32(T) T *
#define FPTR32(R, CC, name, args) R (CC *name) args
#endif

/* Parameters of a function pointer type the game calls with varying arguments (COM methods):
 * empty for VC 4.2, as written; "..." in the port, where () would mean no parameters. */
#ifdef FROGGER_PORT
#define KR_ARGS ...
#else
#define KR_ARGS
#endif

/* A pointer passed where the game takes a 32-bit number, and back. In the port the number is
 * the offset into the game memory window; for VC 4.2 these are the plain casts. */
#ifdef FROGGER_PORT
#define ADDR32(x) CAST<u32>(x)
#define PTR_OF(T, a) ((T)arena_ptr((u32)(a)))
#else
#define ADDR32(x) ((u32)(x))
#define PTR_OF(T, a) ((T)(a))
#endif

/* Conversions only the port build needs written out (C++); VC 4.2 sees the code as it was. */
#ifdef FROGGER_PORT
#define PORT_CAST(T) (T)
#define PORT_PTR_OF(T, a) PTR_OF(T, a)
#else
#define PORT_CAST(T)
#define PORT_PTR_OF(T, a) (a)
#endif

/* PORT_ZERO and PORT_RET0 give a value to returns that have none (VC 4.2 returns whatever is in
 * EAX); VC_ARG(x) is a call argument the callee ignores, left out of the port build. */
#ifdef FROGGER_PORT
#define PORT_ZERO 0
#define PORT_RET0(x) ((x), 0)
#define VC_ARG(x)
#else
#define PORT_ZERO
#define PORT_RET0(x) x
#define VC_ARG(x) , x
#endif

/* A stored pointer to an array, T (*name)[n]; MS_LAYOUT asks clang for VC's bit-field layout. */
#ifdef FROGGER_PORT
#define PTR32_ARR(T, name, n) P<T[n]> name
#define MS_LAYOUT __attribute__((ms_struct))
#else
#define PTR32_ARR(T, name, n) T (*name)[n]
#define MS_LAYOUT
#endif

/* A singly linked list node. */
typedef struct LIST_NODE {
    struct LIST_NODE *next;
} LIST_NODE;

/* ---- Link names: the order of the uninitialized variables ---- */
#ifndef FROGGER_PORT
#define g_48a880 g_lw_48a880
#define g_48a888 g_bwx_48a888
#define g_48a8ec g_aa_48a8ec
#define g_48a8f0 g_dy_48a8f0
#define g_48a8f4 g_aqy_48a8f4
#define g_48a8f8 g_bx_48a8f8
#define g_48a8fc g_aal_48a8fc
#define g_48a900 g_w_48a900
#define g_48a9e8 g_q_48a9e8
#define g_48a9f0 g_fz_48a9f0
#define g_48aa00 g_anz_48aa00
#define g_48aa18 g_c_48aa18
#define g_48aa20 g_nwx_48aa20
#define g_48aa60 g_c_48aa60
#define g_48aaa0 g_oxx_48aaa0
#define g_48aae0 g_hx_48aae0
#define g_48ab20 g_vw_48ab20
#define g_48ab24 g_y_48ab24
#define g_48ab28 g_cx_48ab28
#define g_48ab2c g_a_48ab2c
#define g_Playagain_ex_sprite_ptr_48ab30 g_bwx_48ab30
#define g_48ab40 g_xw_48ab40
#define g_48aba0 g_c_48aba0
#define g_48abb0 g_jzz_48abb0
#define g_48abc0 g_yy_48abc0
#define g_48abd0 g_yy_48abd0
#define g_48abe0 g_o_48abe0
#define g_48abe4 g_o_48abe4
#define g_48abe8 g_aa_48abe8
#define g_48abec g_ex_48abec
#define g_48abf0 g_f_48abf0
#define g_48abf4 g_zx_48abf4
#define g_48ac00 g_a_48ac00
#define g_48ac10 g_vzx_48ac10
#define g_48ac14 g_jw_48ac14
#define g_48ac18 g_jz_48ac18
#define g_48ac1c g_ag_48ac1c
#define g_48ac20 g_fxy_48ac20
#define g_48ac24 g_ay_48ac24
#define g_48ac28 g_fyx_48ac28
#define g_48ac2c g_p_48ac2c
#define g_48ac30 g_g_48ac30
#define g_48ac40 g_aq_48ac40
#define g_48ac50 g_zzw_48ac50
#define g_Playagain_pa_sprite_ptr_48ac54 g_p_48ac54
#define g_48ac58 g_p_48ac58
#define g_48ac5c g_zx_48ac5c
#define g_48ac60 g_nx_48ac60
#define g_48ac64 g_aqy_48ac64
#define g_48ac70 g_uw_48ac70
#define g_48ac80 g_zx_48ac80
#define g_48ac90 g_gw_48ac90
#define g_Playagain_cc_sprite_ptr_48ac94 g_ag_48ac94
#define g_48ac98 g_uz_48ac98
#define g_origin_x_48aca4 g_origin_x_bwx_48aca4
#define g_48aca8 g_dyx_48aca8
#define g_48acb4 g_zxz_48acb4
#define g_48acbc g_aap_48acbc
#define g_48accc g_e_48accc
#define g_Model_MOF_ptrs_48acd0 g_y_48acd0
#define g_48bd60 g_o_48bd60
#define g_48cd60 g_ry_48cd60
#define g_48cd70 g_t_48cd70
#define g_48cda0 g_z_48cda0
#define g_48cdc0 g_g_48cdc0
#define g_48cdf0 g_zwx_48cdf0
#define g_48cf00 g_ty_48cf00
#define g_48cf24 g_az_48cf24
#define g_48cf28 g_q_48cf28
#define g_48cf2c g_x_48cf2c
#define g_48cf30 g_zy_48cf30
#define g_48cf34 g_cx_48cf34
#define g_48cf40 g_e_48cf40
#define g_48cf54 g_e_48cf54
#define g_48cf58 g_tx_48cf58
#define g_48cf5c g_gw_48cf5c
#define g_48cf60 g_u_48cf60
#define g_48cf64 g_aq_48cf64
#define g_48cf68 g_iw_48cf68
#define g_48cf6c g_px_48cf6c
#define g_48cf70 g_zx_48cf70
#define g_48cf74 g_r_48cf74
#define g_48cf80 g_cw_48cf80
#define g_48cf90 g_l_48cf90
#define g_48cf94 g_l_48cf94
#define g_48cf98 g_y_48cf98
#define g_48cfa0 g_b_48cfa0
#define g_48cfc0 g_ab_48cfc0
#define g_48cfc4 g_xz_48cfc4
#define g_48cff0 g_k_48cff0
#define g_48d000 g_u_48d000
#define g_48d010 g_f_48d010
#define g_Map_mof_index_48d330 g_c_48d330
#define g_48d340 g_o_48d340
#define g_48d790 g_ar_48d790
#define g_48dd80 g_pw_48dd80
#define g_48e350 g_kz_48e350
#define g_48e4d0 g_qx_48e4d0
#define g_48e690 g_dz_48e690
#define g_48f080 g_o_48f080
#define g_48f470 g_r_48f470
#define g_48f9b0 g_jy_48f9b0
#define g_48fcd0 g_s_48fcd0
#define g_48ffd0 g_lz_48ffd0
#define g_490c30 g_k_490c30
#define g_491060 g_vw_491060
#define g_4912b0 g_ad_4912b0
#define g_491f60 g_pwz_491f60
#define g_4920b0 g_s_4920b0
#define g_492ad0 g_fx_492ad0
#define g_492d70 g_k_492d70
#define g_493300 g_nyz_493300
#define g_493310 g_px_493310
#define g_493770 g_am_493770
#define g_493d00 g_cx_493d00
#define g_493d40 g_rw_493d40
#define g_494630 g_dyy_494630
#define g_part_list_count_494764 g_part_list_count_ox_494764
#define g_Game_map_494768 g_ax_494768
#define g_49476c g_ap_49476c
#define g_494770 g_b_494770
#define g_Game_flags_494774 g_yx_494774
#define g_494780 g_b_494780
#define g_494790 g_asy_494790
#define g_4947a0 g_s_4947a0
#define g_494b70 g_x_494b70
#define g_495094 g_kx_495094
#define g_4950a0 g_myw_4950a0
#define g_flag_4950a4 g_flag_ay_4950a4
#define g_4950a8 g_fy_4950a8
#define g_4950ac g_yw_4950ac
#define g_4950b0 g_ae_4950b0
#define g_4950b8 g_oxw_4950b8
#define g_4950bc g_cyy_4950bc
#define g_4950c0 g_qy_4950c0
#define g_Game_timer_4950c4 g_ao_4950c4
#define g_4950c8 g_m_4950c8
#define g_4950cc g_kz_4950cc
#define g_4950d0 g_rx_4950d0
#define g_49511c g_ac_49511c
#define g_495120 g_at_495120
#define g_495124 g_pz_495124
#define g_Game_reset_flags_495128 g_t_495128
#define g_Game_display_height_49512c g_fy_49512c
#define g_495130 g_aaz_495130
#define g_495134 g_xx_495134
#define g_495138 g_oy_495138
#define g_495140 g_atw_495140
#define g_495170 g_n_495170
#define g_player_count_495180 g_player_count_w_495180
#define g_495184 g_cy_495184
#define g_495188 g_nwz_495188
#define g_49518c g_zxw_49518c
#define g_Game_map_timer_speed_495190 g_wz_495190
#define g_495194 g_bxx_495194
#define g_495198 g_cwx_495198
#define g_49519c g_q_49519c
#define g_view_4951a0 g_view_t_4951a0
#define g_4951b0 g_dzy_4951b0
#define g_4951cc g_ux_4951cc
#define g_495200 g_n_495200
#define g_495210 g_e_495210
#define g_4952b0 g_vyy_4952b0
#define g_High_score_view_flyon_counter_4952c4 g_s_4952c4
#define g_4952c8 g_ew_4952c8
#define g_4952d0 g_ahx_4952d0
#define g_4952f8 g_xx_4952f8
#define g_495300 g_exy_495300
#define g_495378 g_gy_495378
#define g_495380 g_sxx_495380
#define g_4953b0 g_jxz_4953b0
#define g_4953e0 g_ao_4953e0
#define g_4953f0 g_ao_4953f0
#define g_495494 g_hzw_495494
#define g_495520 g_cy_495520
#define g_495548 g_b_495548
#define g_495550 g_uyx_495550
#define g_495560 g_gyx_495560
#define g_495588 g_aaz_495588
#define g_Frog_score_data_495590 g_level_scores_lwx_495590
#define g_496854 g_gyz_496854
#define g_496860 g_q_496860
#define g_4968d8 g_av_4968d8
#define g_4968dc g_p_4968dc
#define g_496920 g_q_496920
#define g_Fade_top_left_pos_496988 g_ak_496988
#define g_4969a0 g_z_4969a0
#define g_496a00 g_o_496a00
#define g_496a08 g_j_496a08
#define g_496a10 g_g_496a10
#define g_496a14 g_py_496a14
#define g_496d30 g_n_496d30
#define g_Checkpoints_496d64 g_k_496d64
#define g_Checkpoint_data_496d70 g_slots_i_496d70
#define g_496f40 g_n_496f40
#define g_496fa0 g_m_496fa0
#define g_496fc4 g_b_496fc4
#define g_Map_light_header_496fc8 g_x_496fc8
#define g_496fcc g_wwy_496fcc
#define g_496fd0 g_n_496fd0
#define g_496fd4 g_n_496fd4
#define g_Map_general_header_496fd8 g_light_y_496fd8
#define g_496fdc g_tx_496fdc
#define g_496fe0 g_rw_496fe0
#define g_496fe8 g_u_496fe8
#define g_496ff0 g_ixw_496ff0
#define g_Map_vertices_496ff8 g_o_496ff8
#define g_496ffc g_f_496ffc
#define g_497000 g_o_497000
#define g_497008 g_s_497008
#define g_497010 g_jwx_497010
#define g_Map_graphical_header_497014 g_hwy_497014
#define g_Map_lights_497018 g_jyy_497018
#define g_497020 g_atw_497020
#define g_49702c g_d_49702c
#define g_497030 g_rx_497030
#define g_497034 g_q_497034
#define g_timer_caps_4970a0 g_timer_caps_vw_4970a0
#define g_4970a8 g_m_4970a8
#define g_timer_period_4970b4 g_timer_period_cxy_4970b4
#define g_session_desc_4970c0 g_session_desc_ag_4970c0
#define g_497110 g_kz_497110
#define g_4975d0 g_uz_4975d0
#define g_497a00 g_s_497a00
#define g_497a30 g_bxz_497a30
#define g_497a50 g_b_497a50
#define g_497a70 g_e_497a70
#define g_497a90 g_l_497a90
#define g_497aa0 g_u_497aa0
#define g_497ae0 g_a_497ae0
#define g_497bd0 g_w_497bd0
#define g_name_input_497bf0 g_name_input_jw_497bf0
#define g_497c20 g_as_497c20
#define g_497c30 g_u_497c30
#define g_497c60 g_pz_497c60
#define g_497cd8 g_k_497cd8
#define g_497ce0 g_q_497ce0
#define g_497d1c g_ae_497d1c
#define g_497d2c g_ewz_497d2c
#define g_497d30 g_z_497d30
#define g_hud_polys_497e00 g_hud_polys_f_497e00
#define g_hud_polys_497e20 g_hud_polys_zw_497e20
#define g_497e78 g_r_497e78
#define g_497e7c g_u_497e7c
#define g_497e80 g_u_497e80
#define g_Sel_level_ptr_497e84 g_u_497e84
#define g_497e88 g_ux_497e88
#define g_497e8c g_f_497e8c
#define g_497e90 g_y_497e90
#define g_497e94 g_xw_497e94
#define g_497e98 g_fx_497e98
#define g_497e9c g_rw_497e9c
#define g_497ea0 g_rz_497ea0
#define g_497ea4 g_uz_497ea4
#define g_497ea8 g_dy_497ea8
#define g_497eb0 g_am_497eb0
#define g_497ec0 g_i_497ec0
#define g_497ec4 g_ow_497ec4
#define g_497ec8 g_l_497ec8
#define g_497ecc g_tw_497ecc
#define g_497ed0 g_jy_497ed0
#define g_497ed4 g_y_497ed4
#define g_497ed8 g_wx_497ed8
#define g_497edc g_v_497edc
#define g_497ee0 g_hz_497ee0
#define g_497ee4 g_v_497ee4
#define g_497ee8 g_gy_497ee8
#define g_497eec g_c_497eec
#define g_497ef0 g_hyw_497ef0
#define g_497f00 g_cz_497f00
#define g_497f24 g_twx_497f24
#define g_497f30 g_cz_497f30
#define g_497f34 g_hz_497f34
#define g_497f40 g_b_497f40
#define g_498300 g_gww_498300
#define g_498304 g_qy_498304
#define g_498308 g_qy_498308
#define g_49830c g_ae_49830c
#define g_498310 g_al_498310
#define g_4983d0 g_zy_4983d0
#define g_4983d4 g_vxw_4983d4
#define g_4983d8 g_jw_4983d8
#define g_4983e0 g_ewx_4983e0
#define g_4983e4 g_v_4983e4
#define g_4983e8 g_hwx_4983e8
#define g_4983ec g_aty_4983ec
#define g_4983f0 g_cx_4983f0
#define g_4983f4 g_hx_4983f4
#define g_4983f8 g_zyw_4983f8
#define g_4983fc g_l_4983fc
#define g_498400 g_fww_498400
#define g_498404 g_g_498404
#define g_498410 g_sw_498410
#define g_49846c g_zy_49846c
#define g_pulse_rgb_498480 g_pulse_rgb_asw_498480
#define g_pulse_step_498484 g_pulse_step_abx_498484
#define g_498490 g_b_498490
#define g_498494 g_py_498494
#define g_498498 g_aly_498498
#define g_49849c g_ox_49849c
#define g_4984a0 g_yy_4984a0
#define g_4984b0 g_s_4984b0
#define g_4984c0 g_wy_4984c0
#define g_4984c4 g_wy_4984c4
#define g_4984c8 g_gw_4984c8
#define g_4984cc g_a_4984cc
#define g_4984d0 g_ag_4984d0
#define g_4984e4 g_h_4984e4
#define g_4984f0 g_y_4984f0
#define g_498510 g_an_498510
#define g_timed_items_498540 g_timed_items_ry_498540
#define g_4985b8 g_s_4985b8
#define g_4985bc g_aa_4985bc
#define g_4985c0 g_yzx_4985c0
#define g_4985d0 g_gxx_4985d0
#define g_4985e0 g_xyw_4985e0
#define g_4985e4 g_zx_4985e4
#define g_players_498650 g_players_d_498650
#define g_current_object_4991a0 g_current_object_o_4991a0
#define g_list_root_4991b0 g_list_root_h_4991b0
#define g_4991c4 g_xxx_4991c4
#define g_4991d0 g_e_4991d0
#define g_4991d4 g_n_4991d4
#define g_4991d8 g_r_4991d8
#define g_4991e0 g_y_4991e0
#define g_4991ec g_c_4991ec
#define g_4991f0 g_p_4991f0
#define g_4991f4 g_m_4991f4
#define g_499284 g_x_499284
#define g_499288 g_v_499288
#define g_499298 g_avz_499298
#define g_4992a0 g_dxw_4992a0
#define g_4992b4 g_m_4992b4
#define g_4996c4 g_e_4996c4
#define g_4996d0 g_r_4996d0
#define g_4997fc g_ax_4997fc
#define g_499900 g_aky_499900
#define g_499904 g_aau_499904
#define g_499908 g_aau_499908
#define g_499c24 g_t_499c24
#define g_499c30 g_e_499c30
#define g_499cb4 g_b_499cb4
#define g_MRObject_root_ptr_499d40 g_yz_499d40
#define g_499d44 g_q_499d44
#define g_499db4 g_tyy_499db4
#define g_499dc0 g_r_499dc0
#define g_events_499e20 g_events_xyx_499e20
#define g_MRAnim_env_root_ptr_499e54 g_env_root_j_499e54
#define g_499e60 g_x_499e60
#define g_499e80 g_zzx_499e80
#define g_499e90 g_jw_499e90
#define g_499f90 g_iyx_499f90
#define g_499fa0 g_ag_499fa0
#define g_499fb0 g_ay_499fb0
#define g_slots_499fc0 g_slots_cyx_499fc0
#define g_49a610 g_l_49a610
#define g_lock_49a820 g_lock_p_49a820
#define g_MRTexture_list_ptr_49a838 g_c_49a838
#define g_49a844 g_r_49a844
#define g_MRViewport_root_ptr_49a848 g_j_49a848
#define g_49a84e g_dx_49a84e
#define g_49a854 g_oz_49a854
#define g_49a860 g_bw_49a860
#define g_49aa5c g_aj_49aa5c
#define g_49aa60 g_r_49aa60
#define g_49aa64 g_i_49aa64
#define g_49aa66 g_l_49aa66
#define g_49aa68 g_o_49aa68
#define g_49aa6c g_af_49aa6c
#define g_49aa9c g_t_49aa9c
#define g_MRFrame_index_49aaa0 g_ey_49aaa0
#define g_49aab0 g_rw_49aab0
#define g_49ab10 g_zy_49ab10
#define g_49ab28 g_ny_49ab28
#define g_49ab2c g_w_49ab2c
#define g_49ab30 g_an_49ab30
#define g_49ab40 g_an_49ab40
#define g_49afe4 g_i_49afe4
#define g_49afe8 g_o_49afe8
#define g_49aff0 g_a_49aff0
#define g_49b000 g_g_49b000
#define g_49b020 g_m_49b020
#define g_49b030 g_iz_49b030
#define g_49b094 g_hzw_49b094
#define g_49b098 g_t_49b098
#define g_49b09c g_ap_49b09c
#define g_49b0a0 g_d_49b0a0
#define g_49b0a4 g_aaw_49b0a4
#define g_49b0b0 g_z_49b0b0
#define g_49b484 g_m_49b484
#define g_49b488 g_m_49b488
#define g_49b490 g_bz_49b490
#define g_49b4a0 g_yw_49b4a0
#define g_49b4a4 g_m_49b4a4
#define g_4ab5f0 g_x_4ab5f0
#define g_4ab600 g_a_4ab600
#define g_MRWorldtrans_ptr_4ab620 g_matrix_l_4ab620
#define g_4ab624 g_p_4ab624
#define g_4ab630 g_w_4ab630
#define g_4ab680 g_t_4ab680
#define g_4ab6e0 g_h_4ab6e0
#define g_4ab700 g_f_4ab700
#define g_4ab710 g_c_4ab710
#endif
/* ---- end of the link names ---- */
#endif
