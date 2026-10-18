#pragma once

#include <cstdint>
#include <string_view>
#include <array>
#include <vector>

namespace acnl::world {

/**
 * @brief Master Acre Model Table extracted directly from ACNL binary (.rodata at VA 0x0094D4C4).
 * [TOOL] Town_GetAcreModelNameById (0x00604628), bounds-checked in FUN_006f7f48 (uVar1 < 0x169).
 * Total: 361 entries (0x169).
 */
inline constexpr size_t ACRE_MODEL_COUNT = 361; // 0x169 = 361
inline constexpr const char* AcreModelNames[ACRE_MODEL_COUNT] = {
    "grd_F_0", // 0x000 (0)
    "grd_F_1", // 0x001 (1)
    "grd_F_2", // 0x002 (2)
    "grd_F_3", // 0x003 (3)
    "grd_F_4", // 0x004 (4)
    "grd_F_5", // 0x005 (5)
    "grd_F_6", // 0x006 (6)
    "grd_F_H_0", // 0x007 (7)
    "grd_F_H_1", // 0x008 (8)
    "grd_F_H_2", // 0x009 (9)
    "grd_F_O_0", // 0x00A (10)
    "grd_F_O_1", // 0x00B (11)
    "grd_F_O_2", // 0x00C (12)
    "grd_F_R_0", // 0x00D (13)
    "grd_F_R_1", // 0x00E (14)
    "grd_F_R_2", // 0x00F (15)
    "grd_F_S_0", // 0x010 (16)
    "grd_F_S_1", // 0x011 (17)
    "grd_F_S_2", // 0x012 (18)
    "grd_Re_0", // 0x013 (19)
    "grd_Re_1", // 0x014 (20)
    "grd_Re_2", // 0x015 (21)
    "grd_Ren_0", // 0x016 (22)
    "grd_Ren_1", // 0x017 (23)
    "grd_Ren_2", // 0x018 (24)
    "grd_Res_0", // 0x019 (25)
    "grd_Res_1", // 0x01A (26)
    "grd_Res_2", // 0x01B (27)
    "grd_Rn_0", // 0x01C (28)
    "grd_Rne_0", // 0x01D (29)
    "grd_Rne_1", // 0x01E (30)
    "grd_Rne_2", // 0x01F (31)
    "grd_Rnw_0", // 0x020 (32)
    "grd_Rnw_1", // 0x021 (33)
    "grd_Rnw_2", // 0x022 (34)
    "grd_Rse_0", // 0x023 (35)
    "grd_Rse_1", // 0x024 (36)
    "grd_Rse_2", // 0x025 (37)
    "grd_Rsw_0", // 0x026 (38)
    "grd_Rsw_1", // 0x027 (39)
    "grd_Rsw_2", // 0x028 (40)
    "grd_Rw_0", // 0x029 (41)
    "grd_Rw_1", // 0x02A (42)
    "grd_Rw_2", // 0x02B (43)
    "grd_Rwn_0", // 0x02C (44)
    "grd_Rwn_1", // 0x02D (45)
    "grd_Rwn_2", // 0x02E (46)
    "grd_Rws_0", // 0x02F (47)
    "grd_Rws_1", // 0x030 (48)
    "grd_Rws_2", // 0x031 (49)
    "grd_Rs_0", // 0x032 (50)
    "grd_Rs_1", // 0x033 (51)
    "grd_Re_P_0", // 0x034 (52)
    "grd_Re_P_1", // 0x035 (53)
    "grd_Ren_P_0", // 0x036 (54)
    "grd_Ren_P_1", // 0x037 (55)
    "grd_Res_P_0", // 0x038 (56)
    "grd_Res_P_1", // 0x039 (57)
    "grd_Rn_P_0", // 0x03A (58)
    "grd_Rne_P_0", // 0x03B (59)
    "grd_Rne_P_1", // 0x03C (60)
    "grd_Rnw_P_0", // 0x03D (61)
    "grd_Rnw_P_1", // 0x03E (62)
    "grd_Rse_P_0", // 0x03F (63)
    "grd_Rse_P_1", // 0x040 (64)
    "grd_Rsw_P_0", // 0x041 (65)
    "grd_Rsw_P_1", // 0x042 (66)
    "grd_Rw_P_0", // 0x043 (67)
    "grd_Rw_P_1", // 0x044 (68)
    "grd_Rwn_P_0", // 0x045 (69)
    "grd_Rwn_P_1", // 0x046 (70)
    "grd_Rws_P_0", // 0x047 (71)
    "grd_Rws_P_1", // 0x048 (72)
    "grd_Rs_P_0", // 0x049 (73)
    "grd_Re_F_0", // 0x04A (74)
    "grd_Re_F_1", // 0x04B (75)
    "grd_Re_F_2", // 0x04C (76)
    "grd_Rw_F_0", // 0x04D (77)
    "grd_Rw_F_1", // 0x04E (78)
    "grd_Rw_F_2", // 0x04F (79)
    "grd_Ms_0", // 0x050 (80)
    "grd_Ms_1", // 0x051 (81)
    "grd_Ms_2", // 0x052 (82)
    "grd_Ms_3", // 0x053 (83)
    "grd_Mse_s_0", // 0x054 (84)
    "grd_Mse_s_1", // 0x055 (85)
    "grd_Mse_s_2", // 0x056 (86)
    "grd_Mse_s_E_0", // 0x057 (87)
    "grd_Mse_s_E_1", // 0x058 (88)
    "grd_Mse_s_E_2", // 0x059 (89)
    "grd_Mse_c_0", // 0x05A (90)
    "grd_Mse_c_1", // 0x05B (91)
    "grd_Mse_e_0", // 0x05C (92)
    "grd_Mse_e_1", // 0x05D (93)
    "grd_Mse_e_2", // 0x05E (94)
    "grd_Msw_s_0", // 0x05F (95)
    "grd_Msw_s_1", // 0x060 (96)
    "grd_Msw_s_2", // 0x061 (97)
    "grd_Msw_s_E_0", // 0x062 (98)
    "grd_Msw_s_E_1", // 0x063 (99)
    "grd_Msw_s_E_2", // 0x064 (100)
    "grd_Msw_c_0", // 0x065 (101)
    "grd_Msw_c_1", // 0x066 (102)
    "grd_Msw_w_0", // 0x067 (103)
    "grd_Msw_w_1", // 0x068 (104)
    "grd_Msw_w_2", // 0x069 (105)
    "grd_Me_0", // 0x06A (106)
    "grd_Me_1", // 0x06B (107)
    "grd_Me_2", // 0x06C (108)
    "grd_Mw_0", // 0x06D (109)
    "grd_Mw_1", // 0x06E (110)
    "grd_Mw_2", // 0x06F (111)
    "grd_Ms_R_0", // 0x070 (112)
    "grd_Ms_R_1", // 0x071 (113)
    "grd_Ms_R_2", // 0x072 (114)
    "grd_Me_R_0", // 0x073 (115)
    "grd_Me_R_1", // 0x074 (116)
    "grd_Me_R_2", // 0x075 (117)
    "grd_Mw_R_0", // 0x076 (118)
    "grd_Mw_R_1", // 0x077 (119)
    "grd_Mw_R_2", // 0x078 (120)
    "grd_Mse_s_R_0", // 0x079 (121)
    "grd_Mse_s_R_1", // 0x07A (122)
    "grd_Mse_s_R_2", // 0x07B (123)
    "grd_Mse_e_R_0", // 0x07C (124)
    "grd_Mse_e_R_1", // 0x07D (125)
    "grd_Mse_e_R_2", // 0x07E (126)
    "grd_Msw_s_R_0", // 0x07F (127)
    "grd_Msw_s_R_1", // 0x080 (128)
    "grd_Msw_s_R_2", // 0x081 (129)
    "grd_Msw_w_R_0", // 0x082 (130)
    "grd_Msw_w_R_1", // 0x083 (131)
    "grd_Msw_w_R_2", // 0x084 (132)
    "grd_Ms_S_0", // 0x085 (133)
    "grd_Ms_S_1", // 0x086 (134)
    "grd_Ms_S_2", // 0x087 (135)
    "grd_Me_S_0", // 0x088 (136)
    "grd_Me_S_1", // 0x089 (137)
    "grd_Me_S_2", // 0x08A (138)
    "grd_Mw_S_0", // 0x08B (139)
    "grd_Mw_S_1", // 0x08C (140)
    "grd_Mw_S_2", // 0x08D (141)
    "grd_Mse_s_S_0", // 0x08E (142)
    "grd_Mse_s_S_1", // 0x08F (143)
    "grd_Mse_s_S_2", // 0x090 (144)
    "grd_Mse_e_S_0", // 0x091 (145)
    "grd_Mse_e_S_1", // 0x092 (146)
    "grd_Mse_e_S_2", // 0x093 (147)
    "grd_Msw_s_S_0", // 0x094 (148)
    "grd_Msw_s_S_1", // 0x095 (149)
    "grd_Msw_s_S_2", // 0x096 (150)
    "grd_Msw_w_S_0", // 0x097 (151)
    "grd_Msw_w_S_1", // 0x098 (152)
    "grd_Msw_w_S_2", // 0x099 (153)
    "grd_Ee_0", // 0x09A (154)
    "grd_Ee_A_0", // 0x09B (155)
    "grd_Ee_R_0", // 0x09C (156)
    "grd_Ee_M_0", // 0x09D (157)
    "grd_En_0", // 0x09E (158)
    "grd_En_C_0", // 0x09F (159)
    "grd_Ene_0", // 0x0A0 (160)
    "grd_Ene_M_0", // 0x0A1 (161)
    "grd_Enw_0", // 0x0A2 (162)
    "grd_Enw_M_0", // 0x0A3 (163)
    "grd_Ew_0", // 0x0A4 (164)
    "grd_Ew_A_0", // 0x0A5 (165)
    "grd_Ew_R_0", // 0x0A6 (166)
    "grd_Ew_M_0", // 0x0A7 (167)
    "grd_En_M_0", // 0x0A8 (168)
    "grd_Os_0", // 0x0A9 (169)
    "grd_Ose_0", // 0x0AA (170)
    "grd_Osw_0", // 0x0AB (171)
    "grd_Oe_0", // 0x0AC (172)
    "grd_Ow_0", // 0x0AD (173)
    "grd_Onw_0", // 0x0AE (174)
    "grd_On_0", // 0x0AF (175)
    "grd_One_0", // 0x0B0 (176)
    "grd_En_i_0", // 0x0B1 (177)
    "grd_Ene_i_0", // 0x0B2 (178)
    "grd_Enw_i_0", // 0x0B3 (179)
    "grd_Ene_Mi_0", // 0x0B4 (180)
    "grd_Enw_Mi_0", // 0x0B5 (181)
    "grd_In_0", // 0x0B6 (182)
    "grd_In_1", // 0x0B7 (183)
    "grd_In_2", // 0x0B8 (184)
    "grd_Ine_0", // 0x0B9 (185)
    "grd_Ine_1", // 0x0BA (186)
    "grd_Ine_2", // 0x0BB (187)
    "grd_Ie_0", // 0x0BC (188)
    "grd_Ie_1", // 0x0BD (189)
    "grd_Ie_2", // 0x0BE (190)
    "grd_Ise_0", // 0x0BF (191)
    "grd_Ise_1", // 0x0C0 (192)
    "grd_Ise_2", // 0x0C1 (193)
    "grd_Is_0", // 0x0C2 (194)
    "grd_Is_1", // 0x0C3 (195)
    "grd_Is_2", // 0x0C4 (196)
    "grd_Isw_0", // 0x0C5 (197)
    "grd_Isw_1", // 0x0C6 (198)
    "grd_Isw_2", // 0x0C7 (199)
    "grd_Iw_0", // 0x0C8 (200)
    "grd_Iw_1", // 0x0C9 (201)
    "grd_Iw_2", // 0x0CA (202)
    "grd_Inw_0", // 0x0CB (203)
    "grd_Inw_1", // 0x0CC (204)
    "grd_Inw_2", // 0x0CD (205)
    "grd_If_0", // 0x0CE (206)
    "grd_If_1", // 0x0CF (207)
    "grd_If_2", // 0x0D0 (208)
    "grd_If_3", // 0x0D1 (209)
    "grd_If_4", // 0x0D2 (210)
    "grd_If_5", // 0x0D3 (211)
    "grd_If_H_0", // 0x0D4 (212)
    "grd_If_H_1", // 0x0D5 (213)
    "grd_If_H_2", // 0x0D6 (214)
    "grd_F_F_0", // 0x0D7 (215)
    "grd_F_F_1", // 0x0D8 (216)
    "grd_F_F_2", // 0x0D9 (217)
    "grd_F_F_3", // 0x0DA (218)
    "grd_F_M_0", // 0x0DB (219)
    "grd_F_M_1", // 0x0DC (220)
    "grd_F_M_2", // 0x0DD (221)
    "grd_F_M_3", // 0x0DE (222)
    "grd_F_M_4", // 0x0DF (223)
    "grd_F_M_5", // 0x0E0 (224)
    "grd_F_M_6", // 0x0E1 (225)
    "grd_F_M_7", // 0x0E2 (226)
    "grd_F_T_0", // 0x0E3 (227)
    "grd_O_demo_0", // 0x0E4 (228)
    "grd_Dtn_nw_0", // 0x0E5 (229)
    "grd_Dtn_nw_1", // 0x0E6 (230)
    "grd_Dtn_nc_0", // 0x0E7 (231)
    "grd_Dtn_nc_1", // 0x0E8 (232)
    "grd_Dtn_ne_0", // 0x0E9 (233)
    "grd_Dtn_ne_1", // 0x0EA (234)
    "grd_Dtn_sw_0", // 0x0EB (235)
    "grd_Dtn_sw_1", // 0x0EC (236)
    "grd_Dtn_sc_0", // 0x0ED (237)
    "grd_Dtn_sc_1", // 0x0EE (238)
    "grd_Dtn_se_0", // 0x0EF (239)
    "grd_Dtn_se_1", // 0x0F0 (240)
    "grd_Ex_c_0", // 0x0F1 (241)
    "grd_Ex_n_nw_0", // 0x0F2 (242)
    "grd_Ex_n_ne_0", // 0x0F3 (243)
    "grd_Ex_n_sw_0", // 0x0F4 (244)
    "grd_Ex_n_se_0", // 0x0F5 (245)
    "grd_Ex_w_nw_0", // 0x0F6 (246)
    "grd_Ex_w_ne_0", // 0x0F7 (247)
    "grd_Ex_w_sw_0", // 0x0F8 (248)
    "grd_Ex_w_se_0", // 0x0F9 (249)
    "grd_Ex_e_nw_0", // 0x0FA (250)
    "grd_Ex_e_ne_0", // 0x0FB (251)
    "grd_Ex_e_sw_0", // 0x0FC (252)
    "grd_Ex_e_se_0", // 0x0FD (253)
    "grd_Ex_d_0", // 0x0FE (254)
    "grd_Ex_d_1", // 0x0FF (255)
    "grd_Ex_d_2", // 0x100 (256)
    "grd_Ex_d_3", // 0x101 (257)
    "grd_Ex_d_4", // 0x102 (258)
    "grd_Ex_d_5", // 0x103 (259)
    "grd_Ex_d_6", // 0x104 (260)
    "grd_Ex_d_7", // 0x105 (261)
    "grd_Ex_d_8", // 0x106 (262)
    "grd_Camp_0", // 0x107 (263)
    "grd_Camp_1", // 0x108 (264)
    "idr_room_1T_4_s", // 0x109 (265)
    "idr_room_1C_4_s", // 0x10A (266)
    "idr_room_1C_6_s", // 0x10B (267)
    "idr_room_1C_8_s", // 0x10C (268)
    "idr_room_1C_8_su", // 0x10D (269)
    "idr_room_1C_8_swu", // 0x10E (270)
    "idr_room_1C_8_seu", // 0x10F (271)
    "idr_room_1C_8_nsu", // 0x110 (272)
    "idr_room_1C_8_sud", // 0x111 (273)
    "idr_room_1C_8_sweu", // 0x112 (274)
    "idr_room_1C_8_nswu", // 0x113 (275)
    "idr_room_1C_8_swud", // 0x114 (276)
    "idr_room_1C_8_nseu", // 0x115 (277)
    "idr_room_1C_8_seud", // 0x116 (278)
    "idr_room_1C_8_nsud", // 0x117 (279)
    "idr_room_1C_8_nsweu", // 0x118 (280)
    "idr_room_1C_8_sweud", // 0x119 (281)
    "idr_room_1C_8_nswud", // 0x11A (282)
    "idr_room_1C_8_nseud", // 0x11B (283)
    "idr_room_1C_8_nsweud", // 0x11C (284)
    "idr_room_1W_4_e", // 0x11D (285)
    "idr_room_1W_6_e", // 0x11E (286)
    "idr_room_1W_8_e", // 0x11F (287)
    "idr_room_1E_4_w", // 0x120 (288)
    "idr_room_1E_6_w", // 0x121 (289)
    "idr_room_1E_8_w", // 0x122 (290)
    "idr_room_1N_4_s", // 0x123 (291)
    "idr_room_1N_6_s", // 0x124 (292)
    "idr_room_1N_8_s", // 0x125 (293)
    "idr_room_BC_4_u", // 0x126 (294)
    "idr_room_BC_6_u", // 0x127 (295)
    "idr_room_BC_8_u", // 0x128 (296)
    "idr_room_2C_4_d", // 0x129 (297)
    "idr_room_2C_6_d", // 0x12A (298)
    "idr_room_2C_8_d", // 0x12B (299)
    "idr_room_NPC", // 0x12C (300)
    "idr_shop_grocery", // 0x12D (301)
    "idr_office_A", // 0x12E (302)
    "idr_office_B", // 0x12F (303)
    "idr_office_C", // 0x130 (304)
    "idr_office_D", // 0x131 (305)
    "idr_tourdesk", // 0x132 (306)
    "idr_flw_01", // 0x133 (307)
    "idr_flw_02", // 0x134 (308)
    "idr_recycle", // 0x135 (309)
    "idr_shoeshop", // 0x136 (310)
    "idr_tailor", // 0x137 (311)
    "idr_accessory", // 0x138 (312)
    "idr_realestate", // 0x139 (313)
    "idr_station_A", // 0x13A (314)
    "idr_station_B", // 0x13B (315)
    "idr_station_C", // 0x13C (316)
    "idr_station_D", // 0x13D (317)
    "idr_postoffice", // 0x13E (318)
    "idr_shop_conveni", // 0x13F (319)
    "idr_shop_super", // 0x140 (320)
    "idr_shop_homecenter", // 0x141 (321)
    "idr_shop_depart_1F", // 0x142 (322)
    "idr_shop_depart_2F", // 0x143 (323)
    "idr_grace_normal", // 0x144 (324)
    "idr_grace_bargain", // 0x145 (325)
    "idr_dream", // 0x146 (326)
    "idr_fortune", // 0x147 (327)
    "idr_barber", // 0x148 (328)
    "idr_livehouse", // 0x149 (329)
    "idr_museum_ent", // 0x14A (330)
    "idr_museum_fish_0", // 0x14B (331)
    "idr_museum_fish_1", // 0x14C (332)
    "idr_museum_fish_2", // 0x14D (333)
    "idr_museum_insect_0", // 0x14E (334)
    "idr_museum_insect_1", // 0x14F (335)
    "idr_museum_insect_2", // 0x150 (336)
    "idr_museum_art_0", // 0x151 (337)
    "idr_museum_art_1", // 0x152 (338)
    "idr_museum_fossil_0", // 0x153 (339)
    "idr_museum_fossil_1", // 0x154 (340)
    "idr_museum_fossil_2", // 0x155 (341)
    "idr_museum_shop", // 0x156 (342)
    "idr_museum_p1", // 0x157 (343)
    "idr_museum_p2", // 0x158 (344)
    "idr_museum_p3", // 0x159 (345)
    "idr_museum_p4", // 0x15A (346)
    "idr_police_A", // 0x15B (347)
    "idr_police_B", // 0x15C (348)
    "idr_cafe", // 0x15D (349)
    "idr_reset", // 0x15E (350)
    "idr_gallery", // 0x15F (351)
    "idr_tent", // 0x160 (352)
    "idr_igloo", // 0x161 (353)
    "idr_livehouse_ent", // 0x162 (354)
    "idr_photo", // 0x163 (355)
    "idr_player_select", // 0x164 (356)
    "idr_train", // 0x165 (357)
    "idr_tent_insect", // 0x166 (358)
    "idr_tent_fish", // 0x167 (359)
    "idr_campingcar", // 0x168 (360)
};

/**
 * @brief Master Acre Category Table (.rodata at VA 0x0094DA68).
 * [TOOL] Town_GetAcreCategoryCodeById (0x00604660).
 * Maps each Acre ID (0 .. 360) to its category code / character byte.
 */
inline constexpr uint8_t AcreCategoryTable[ACRE_MODEL_COUNT] = {
    0x00, // 0x000 (0)     -> grd_F_0
    0x00, // 0x001 (1)     -> grd_F_1
    0x00, // 0x002 (2)     -> grd_F_2
    0x00, // 0x003 (3)     -> grd_F_3
    0x00, // 0x004 (4)     -> grd_F_4
    0x00, // 0x005 (5)     -> grd_F_5
    0x00, // 0x006 (6)     -> grd_F_6
    0x01, // 0x007 (7)     -> grd_F_H_0
    0x01, // 0x008 (8)     -> grd_F_H_1
    0x01, // 0x009 (9)     -> grd_F_H_2
    0x02, // 0x00A (10)     -> grd_F_O_0
    0x02, // 0x00B (11)     -> grd_F_O_1
    0x02, // 0x00C (12)     -> grd_F_O_2
    0x03, // 0x00D (13)     -> grd_F_R_0
    0x03, // 0x00E (14)     -> grd_F_R_1
    0x03, // 0x00F (15)     -> grd_F_R_2
    0x04, // 0x010 (16)     -> grd_F_S_0
    0x04, // 0x011 (17)     -> grd_F_S_1
    0x04, // 0x012 (18)     -> grd_F_S_2
    0x08, // 0x013 (19)     -> grd_Re_0
    0x08, // 0x014 (20)     -> grd_Re_1
    0x08, // 0x015 (21)     -> grd_Re_2
    0x09, // 0x016 (22)     -> grd_Ren_0
    0x09, // 0x017 (23)     -> grd_Ren_1
    0x09, // 0x018 (24)     -> grd_Ren_2
    0x0A, // 0x019 (25)     -> grd_Res_0
    0x0A, // 0x01A (26)     -> grd_Res_1
    0x0A, // 0x01B (27)     -> grd_Res_2
    0x0B, // 0x01C (28)     -> grd_Rn_0
    0x0C, // 0x01D (29)     -> grd_Rne_0
    0x0C, // 0x01E (30)     -> grd_Rne_1
    0x0C, // 0x01F (31)     -> grd_Rne_2
    0x0D, // 0x020 (32)     -> grd_Rnw_0
    0x0D, // 0x021 (33)     -> grd_Rnw_1
    0x0D, // 0x022 (34)     -> grd_Rnw_2
    0x0E, // 0x023 (35)     -> grd_Rse_0
    0x0E, // 0x024 (36)     -> grd_Rse_1
    0x0E, // 0x025 (37)     -> grd_Rse_2
    0x0F, // 0x026 (38)     -> grd_Rsw_0
    0x0F, // 0x027 (39)     -> grd_Rsw_1
    0x0F, // 0x028 (40)     -> grd_Rsw_2
    0x10, // 0x029 (41)     -> grd_Rw_0
    0x10, // 0x02A (42)     -> grd_Rw_1
    0x10, // 0x02B (43)     -> grd_Rw_2
    0x11, // 0x02C (44)     -> grd_Rwn_0
    0x11, // 0x02D (45)     -> grd_Rwn_1
    0x11, // 0x02E (46)     -> grd_Rwn_2
    0x12, // 0x02F (47)     -> grd_Rws_0
    0x12, // 0x030 (48)     -> grd_Rws_1
    0x12, // 0x031 (49)     -> grd_Rws_2
    0x13, // 0x032 (50)     -> grd_Rs_0
    0x13, // 0x033 (51)     -> grd_Rs_1
    0x14, // 0x034 (52)     -> grd_Re_P_0
    0x14, // 0x035 (53)     -> grd_Re_P_1
    0x15, // 0x036 (54)     -> grd_Ren_P_0
    0x15, // 0x037 (55)     -> grd_Ren_P_1
    0x16, // 0x038 (56)     -> grd_Res_P_0
    0x16, // 0x039 (57)     -> grd_Res_P_1
    0x17, // 0x03A (58)     -> grd_Rn_P_0
    0x18, // 0x03B (59)     -> grd_Rne_P_0
    0x18, // 0x03C (60)     -> grd_Rne_P_1
    0x19, // 0x03D (61)     -> grd_Rnw_P_0
    0x19, // 0x03E (62)     -> grd_Rnw_P_1
    0x1A, // 0x03F (63)     -> grd_Rse_P_0
    0x1A, // 0x040 (64)     -> grd_Rse_P_1
    0x1B, // 0x041 (65)     -> grd_Rsw_P_0
    0x1B, // 0x042 (66)     -> grd_Rsw_P_1
    0x1C, // 0x043 (67)     -> grd_Rw_P_0
    0x1C, // 0x044 (68)     -> grd_Rw_P_1
    0x1D, // 0x045 (69)     -> grd_Rwn_P_0
    0x1D, // 0x046 (70)     -> grd_Rwn_P_1
    0x1E, // 0x047 (71)     -> grd_Rws_P_0
    0x1E, // 0x048 (72)     -> grd_Rws_P_1
    0x1F, // 0x049 (73)     -> grd_Rs_P_0
    0x20, // 0x04A (74) ' ' -> grd_Re_F_0
    0x20, // 0x04B (75) ' ' -> grd_Re_F_1
    0x20, // 0x04C (76) ' ' -> grd_Re_F_2
    0x21, // 0x04D (77) '!' -> grd_Rw_F_0
    0x21, // 0x04E (78) '!' -> grd_Rw_F_1
    0x21, // 0x04F (79) '!' -> grd_Rw_F_2
    0x22, // 0x050 (80)     -> grd_Ms_0
    0x22, // 0x051 (81)     -> grd_Ms_1
    0x22, // 0x052 (82)     -> grd_Ms_2
    0x22, // 0x053 (83)     -> grd_Ms_3
    0x23, // 0x054 (84) '#' -> grd_Mse_s_0
    0x23, // 0x055 (85) '#' -> grd_Mse_s_1
    0x23, // 0x056 (86) '#' -> grd_Mse_s_2
    0x24, // 0x057 (87) '$' -> grd_Mse_s_E_0
    0x24, // 0x058 (88) '$' -> grd_Mse_s_E_1
    0x24, // 0x059 (89) '$' -> grd_Mse_s_E_2
    0x25, // 0x05A (90) '%' -> grd_Mse_c_0
    0x25, // 0x05B (91) '%' -> grd_Mse_c_1
    0x26, // 0x05C (92) '&' -> grd_Mse_e_0
    0x26, // 0x05D (93) '&' -> grd_Mse_e_1
    0x26, // 0x05E (94) '&' -> grd_Mse_e_2
    0x27, // 0x05F (95) ''' -> grd_Msw_s_0
    0x27, // 0x060 (96) ''' -> grd_Msw_s_1
    0x27, // 0x061 (97) ''' -> grd_Msw_s_2
    0x28, // 0x062 (98) '(' -> grd_Msw_s_E_0
    0x28, // 0x063 (99) '(' -> grd_Msw_s_E_1
    0x28, // 0x064 (100) '(' -> grd_Msw_s_E_2
    0x29, // 0x065 (101) ')' -> grd_Msw_c_0
    0x29, // 0x066 (102) ')' -> grd_Msw_c_1
    0x2A, // 0x067 (103) '*' -> grd_Msw_w_0
    0x2A, // 0x068 (104) '*' -> grd_Msw_w_1
    0x2A, // 0x069 (105) '*' -> grd_Msw_w_2
    0x2B, // 0x06A (106) '+' -> grd_Me_0
    0x2B, // 0x06B (107) '+' -> grd_Me_1
    0x2B, // 0x06C (108) '+' -> grd_Me_2
    0x2C, // 0x06D (109) ',' -> grd_Mw_0
    0x2C, // 0x06E (110) ',' -> grd_Mw_1
    0x2C, // 0x06F (111) ',' -> grd_Mw_2
    0x2D, // 0x070 (112) '-' -> grd_Ms_R_0
    0x2D, // 0x071 (113) '-' -> grd_Ms_R_1
    0x2D, // 0x072 (114) '-' -> grd_Ms_R_2
    0x2E, // 0x073 (115) '.' -> grd_Me_R_0
    0x2E, // 0x074 (116) '.' -> grd_Me_R_1
    0x2E, // 0x075 (117) '.' -> grd_Me_R_2
    0x2F, // 0x076 (118) '/' -> grd_Mw_R_0
    0x2F, // 0x077 (119) '/' -> grd_Mw_R_1
    0x2F, // 0x078 (120) '/' -> grd_Mw_R_2
    0x30, // 0x079 (121) '0' -> grd_Mse_s_R_0
    0x30, // 0x07A (122) '0' -> grd_Mse_s_R_1
    0x30, // 0x07B (123) '0' -> grd_Mse_s_R_2
    0x31, // 0x07C (124) '1' -> grd_Mse_e_R_0
    0x31, // 0x07D (125) '1' -> grd_Mse_e_R_1
    0x31, // 0x07E (126) '1' -> grd_Mse_e_R_2
    0x32, // 0x07F (127) '2' -> grd_Msw_s_R_0
    0x32, // 0x080 (128) '2' -> grd_Msw_s_R_1
    0x32, // 0x081 (129) '2' -> grd_Msw_s_R_2
    0x33, // 0x082 (130) '3' -> grd_Msw_w_R_0
    0x33, // 0x083 (131) '3' -> grd_Msw_w_R_1
    0x33, // 0x084 (132) '3' -> grd_Msw_w_R_2
    0x34, // 0x085 (133) '4' -> grd_Ms_S_0
    0x34, // 0x086 (134) '4' -> grd_Ms_S_1
    0x34, // 0x087 (135) '4' -> grd_Ms_S_2
    0x35, // 0x088 (136) '5' -> grd_Me_S_0
    0x35, // 0x089 (137) '5' -> grd_Me_S_1
    0x35, // 0x08A (138) '5' -> grd_Me_S_2
    0x36, // 0x08B (139) '6' -> grd_Mw_S_0
    0x36, // 0x08C (140) '6' -> grd_Mw_S_1
    0x36, // 0x08D (141) '6' -> grd_Mw_S_2
    0x37, // 0x08E (142) '7' -> grd_Mse_s_S_0
    0x37, // 0x08F (143) '7' -> grd_Mse_s_S_1
    0x37, // 0x090 (144) '7' -> grd_Mse_s_S_2
    0x38, // 0x091 (145) '8' -> grd_Mse_e_S_0
    0x38, // 0x092 (146) '8' -> grd_Mse_e_S_1
    0x38, // 0x093 (147) '8' -> grd_Mse_e_S_2
    0x39, // 0x094 (148) '9' -> grd_Msw_s_S_0
    0x39, // 0x095 (149) '9' -> grd_Msw_s_S_1
    0x39, // 0x096 (150) '9' -> grd_Msw_s_S_2
    0x3A, // 0x097 (151) ':' -> grd_Msw_w_S_0
    0x3A, // 0x098 (152) ':' -> grd_Msw_w_S_1
    0x3A, // 0x099 (153) ':' -> grd_Msw_w_S_2
    0x3B, // 0x09A (154) ';' -> grd_Ee_0
    0x3C, // 0x09B (155) '<' -> grd_Ee_A_0
    0x3D, // 0x09C (156) '=' -> grd_Ee_R_0
    0x3E, // 0x09D (157) '>' -> grd_Ee_M_0
    0x3F, // 0x09E (158) '?' -> grd_En_0
    0x40, // 0x09F (159) '@' -> grd_En_C_0
    0x41, // 0x0A0 (160) 'A' -> grd_Ene_0
    0x42, // 0x0A1 (161) 'B' -> grd_Ene_M_0
    0x43, // 0x0A2 (162) 'C' -> grd_Enw_0
    0x44, // 0x0A3 (163) 'D' -> grd_Enw_M_0
    0x45, // 0x0A4 (164) 'E' -> grd_Ew_0
    0x46, // 0x0A5 (165) 'F' -> grd_Ew_A_0
    0x47, // 0x0A6 (166) 'G' -> grd_Ew_R_0
    0x48, // 0x0A7 (167) 'H' -> grd_Ew_M_0
    0x4E, // 0x0A8 (168) 'N' -> grd_En_M_0
    0x4F, // 0x0A9 (169) 'O' -> grd_Os_0
    0x50, // 0x0AA (170) 'P' -> grd_Ose_0
    0x51, // 0x0AB (171) 'Q' -> grd_Osw_0
    0x52, // 0x0AC (172) 'R' -> grd_Oe_0
    0x53, // 0x0AD (173) 'S' -> grd_Ow_0
    0x54, // 0x0AE (174) 'T' -> grd_Onw_0
    0x55, // 0x0AF (175) 'U' -> grd_On_0
    0x56, // 0x0B0 (176) 'V' -> grd_One_0
    0x49, // 0x0B1 (177) 'I' -> grd_En_i_0
    0x4A, // 0x0B2 (178) 'J' -> grd_Ene_i_0
    0x4B, // 0x0B3 (179) 'K' -> grd_Enw_i_0
    0x4C, // 0x0B4 (180) 'L' -> grd_Ene_Mi_0
    0x4D, // 0x0B5 (181) 'M' -> grd_Enw_Mi_0
    0x58, // 0x0B6 (182) 'X' -> grd_In_0
    0x58, // 0x0B7 (183) 'X' -> grd_In_1
    0x58, // 0x0B8 (184) 'X' -> grd_In_2
    0x59, // 0x0B9 (185) 'Y' -> grd_Ine_0
    0x59, // 0x0BA (186) 'Y' -> grd_Ine_1
    0x59, // 0x0BB (187) 'Y' -> grd_Ine_2
    0x5A, // 0x0BC (188) 'Z' -> grd_Ie_0
    0x5A, // 0x0BD (189) 'Z' -> grd_Ie_1
    0x5A, // 0x0BE (190) 'Z' -> grd_Ie_2
    0x5B, // 0x0BF (191) '[' -> grd_Ise_0
    0x5B, // 0x0C0 (192) '[' -> grd_Ise_1
    0x5B, // 0x0C1 (193) '[' -> grd_Ise_2
    0x5C, // 0x0C2 (194)     -> grd_Is_0
    0x5C, // 0x0C3 (195)     -> grd_Is_1
    0x5C, // 0x0C4 (196)     -> grd_Is_2
    0x5D, // 0x0C5 (197) ']' -> grd_Isw_0
    0x5D, // 0x0C6 (198) ']' -> grd_Isw_1
    0x5D, // 0x0C7 (199) ']' -> grd_Isw_2
    0x5E, // 0x0C8 (200) '^' -> grd_Iw_0
    0x5E, // 0x0C9 (201) '^' -> grd_Iw_1
    0x5E, // 0x0CA (202) '^' -> grd_Iw_2
    0x5F, // 0x0CB (203) '_' -> grd_Inw_0
    0x5F, // 0x0CC (204) '_' -> grd_Inw_1
    0x5F, // 0x0CD (205) '_' -> grd_Inw_2
    0x60, // 0x0CE (206) '`' -> grd_If_0
    0x60, // 0x0CF (207) '`' -> grd_If_1
    0x60, // 0x0D0 (208) '`' -> grd_If_2
    0x60, // 0x0D1 (209) '`' -> grd_If_3
    0x60, // 0x0D2 (210) '`' -> grd_If_4
    0x60, // 0x0D3 (211) '`' -> grd_If_5
    0x61, // 0x0D4 (212) 'a' -> grd_If_H_0
    0x61, // 0x0D5 (213) 'a' -> grd_If_H_1
    0x61, // 0x0D6 (214) 'a' -> grd_If_H_2
    0x05, // 0x0D7 (215)     -> grd_F_F_0
    0x05, // 0x0D8 (216)     -> grd_F_F_1
    0x05, // 0x0D9 (217)     -> grd_F_F_2
    0x05, // 0x0DA (218)     -> grd_F_F_3
    0x06, // 0x0DB (219)     -> grd_F_M_0
    0x06, // 0x0DC (220)     -> grd_F_M_1
    0x06, // 0x0DD (221)     -> grd_F_M_2
    0x06, // 0x0DE (222)     -> grd_F_M_3
    0x06, // 0x0DF (223)     -> grd_F_M_4
    0x06, // 0x0E0 (224)     -> grd_F_M_5
    0x06, // 0x0E1 (225)     -> grd_F_M_6
    0x06, // 0x0E2 (226)     -> grd_F_M_7
    0x07, // 0x0E3 (227)     -> grd_F_T_0
    0x57, // 0x0E4 (228) 'W' -> grd_O_demo_0
    0x62, // 0x0E5 (229) 'b' -> grd_Dtn_nw_0
    0x62, // 0x0E6 (230) 'b' -> grd_Dtn_nw_1
    0x63, // 0x0E7 (231) 'c' -> grd_Dtn_nc_0
    0x63, // 0x0E8 (232) 'c' -> grd_Dtn_nc_1
    0x64, // 0x0E9 (233) 'd' -> grd_Dtn_ne_0
    0x64, // 0x0EA (234) 'd' -> grd_Dtn_ne_1
    0x65, // 0x0EB (235) 'e' -> grd_Dtn_sw_0
    0x65, // 0x0EC (236) 'e' -> grd_Dtn_sw_1
    0x66, // 0x0ED (237) 'f' -> grd_Dtn_sc_0
    0x66, // 0x0EE (238) 'f' -> grd_Dtn_sc_1
    0x67, // 0x0EF (239) 'g' -> grd_Dtn_se_0
    0x67, // 0x0F0 (240) 'g' -> grd_Dtn_se_1
    0x68, // 0x0F1 (241) 'h' -> grd_Ex_c_0
    0x69, // 0x0F2 (242) 'i' -> grd_Ex_n_nw_0
    0x6A, // 0x0F3 (243) 'j' -> grd_Ex_n_ne_0
    0x6B, // 0x0F4 (244) 'k' -> grd_Ex_n_sw_0
    0x6C, // 0x0F5 (245) 'l' -> grd_Ex_n_se_0
    0x6D, // 0x0F6 (246) 'm' -> grd_Ex_w_nw_0
    0x6E, // 0x0F7 (247) 'n' -> grd_Ex_w_ne_0
    0x6F, // 0x0F8 (248) 'o' -> grd_Ex_w_sw_0
    0x70, // 0x0F9 (249) 'p' -> grd_Ex_w_se_0
    0x71, // 0x0FA (250) 'q' -> grd_Ex_e_nw_0
    0x72, // 0x0FB (251) 'r' -> grd_Ex_e_ne_0
    0x73, // 0x0FC (252) 's' -> grd_Ex_e_sw_0
    0x74, // 0x0FD (253) 't' -> grd_Ex_e_se_0
    0x75, // 0x0FE (254) 'u' -> grd_Ex_d_0
    0x75, // 0x0FF (255) 'u' -> grd_Ex_d_1
    0x75, // 0x100 (256) 'u' -> grd_Ex_d_2
    0x75, // 0x101 (257) 'u' -> grd_Ex_d_3
    0x75, // 0x102 (258) 'u' -> grd_Ex_d_4
    0x75, // 0x103 (259) 'u' -> grd_Ex_d_5
    0x75, // 0x104 (260) 'u' -> grd_Ex_d_6
    0x75, // 0x105 (261) 'u' -> grd_Ex_d_7
    0x75, // 0x106 (262) 'u' -> grd_Ex_d_8
    0x76, // 0x107 (263) 'v' -> grd_Camp_0
    0x76, // 0x108 (264) 'v' -> grd_Camp_1
    0x77, // 0x109 (265) 'w' -> idr_room_1T_4_s
    0x77, // 0x10A (266) 'w' -> idr_room_1C_4_s
    0x77, // 0x10B (267) 'w' -> idr_room_1C_6_s
    0x77, // 0x10C (268) 'w' -> idr_room_1C_8_s
    0x77, // 0x10D (269) 'w' -> idr_room_1C_8_su
    0x77, // 0x10E (270) 'w' -> idr_room_1C_8_swu
    0x77, // 0x10F (271) 'w' -> idr_room_1C_8_seu
    0x77, // 0x110 (272) 'w' -> idr_room_1C_8_nsu
    0x77, // 0x111 (273) 'w' -> idr_room_1C_8_sud
    0x77, // 0x112 (274) 'w' -> idr_room_1C_8_sweu
    0x77, // 0x113 (275) 'w' -> idr_room_1C_8_nswu
    0x77, // 0x114 (276) 'w' -> idr_room_1C_8_swud
    0x77, // 0x115 (277) 'w' -> idr_room_1C_8_nseu
    0x77, // 0x116 (278) 'w' -> idr_room_1C_8_seud
    0x77, // 0x117 (279) 'w' -> idr_room_1C_8_nsud
    0x77, // 0x118 (280) 'w' -> idr_room_1C_8_nsweu
    0x77, // 0x119 (281) 'w' -> idr_room_1C_8_sweud
    0x77, // 0x11A (282) 'w' -> idr_room_1C_8_nswud
    0x77, // 0x11B (283) 'w' -> idr_room_1C_8_nseud
    0x77, // 0x11C (284) 'w' -> idr_room_1C_8_nsweud
    0x77, // 0x11D (285) 'w' -> idr_room_1W_4_e
    0x77, // 0x11E (286) 'w' -> idr_room_1W_6_e
    0x77, // 0x11F (287) 'w' -> idr_room_1W_8_e
    0x77, // 0x120 (288) 'w' -> idr_room_1E_4_w
    0x77, // 0x121 (289) 'w' -> idr_room_1E_6_w
    0x77, // 0x122 (290) 'w' -> idr_room_1E_8_w
    0x77, // 0x123 (291) 'w' -> idr_room_1N_4_s
    0x77, // 0x124 (292) 'w' -> idr_room_1N_6_s
    0x77, // 0x125 (293) 'w' -> idr_room_1N_8_s
    0x77, // 0x126 (294) 'w' -> idr_room_BC_4_u
    0x77, // 0x127 (295) 'w' -> idr_room_BC_6_u
    0x77, // 0x128 (296) 'w' -> idr_room_BC_8_u
    0x77, // 0x129 (297) 'w' -> idr_room_2C_4_d
    0x77, // 0x12A (298) 'w' -> idr_room_2C_6_d
    0x77, // 0x12B (299) 'w' -> idr_room_2C_8_d
    0x77, // 0x12C (300) 'w' -> idr_room_NPC
    0x77, // 0x12D (301) 'w' -> idr_shop_grocery
    0x77, // 0x12E (302) 'w' -> idr_office_A
    0x77, // 0x12F (303) 'w' -> idr_office_B
    0x77, // 0x130 (304) 'w' -> idr_office_C
    0x77, // 0x131 (305) 'w' -> idr_office_D
    0x77, // 0x132 (306) 'w' -> idr_tourdesk
    0x77, // 0x133 (307) 'w' -> idr_flw_01
    0x77, // 0x134 (308) 'w' -> idr_flw_02
    0x77, // 0x135 (309) 'w' -> idr_recycle
    0x77, // 0x136 (310) 'w' -> idr_shoeshop
    0x77, // 0x137 (311) 'w' -> idr_tailor
    0x77, // 0x138 (312) 'w' -> idr_accessory
    0x77, // 0x139 (313) 'w' -> idr_realestate
    0x77, // 0x13A (314) 'w' -> idr_station_A
    0x77, // 0x13B (315) 'w' -> idr_station_B
    0x77, // 0x13C (316) 'w' -> idr_station_C
    0x77, // 0x13D (317) 'w' -> idr_station_D
    0x77, // 0x13E (318) 'w' -> idr_postoffice
    0x77, // 0x13F (319) 'w' -> idr_shop_conveni
    0x77, // 0x140 (320) 'w' -> idr_shop_super
    0x77, // 0x141 (321) 'w' -> idr_shop_homecenter
    0x77, // 0x142 (322) 'w' -> idr_shop_depart_1F
    0x77, // 0x143 (323) 'w' -> idr_shop_depart_2F
    0x77, // 0x144 (324) 'w' -> idr_grace_normal
    0x77, // 0x145 (325) 'w' -> idr_grace_bargain
    0x77, // 0x146 (326) 'w' -> idr_dream
    0x77, // 0x147 (327) 'w' -> idr_fortune
    0x77, // 0x148 (328) 'w' -> idr_barber
    0x77, // 0x149 (329) 'w' -> idr_livehouse
    0x77, // 0x14A (330) 'w' -> idr_museum_ent
    0x77, // 0x14B (331) 'w' -> idr_museum_fish_0
    0x77, // 0x14C (332) 'w' -> idr_museum_fish_1
    0x77, // 0x14D (333) 'w' -> idr_museum_fish_2
    0x77, // 0x14E (334) 'w' -> idr_museum_insect_0
    0x77, // 0x14F (335) 'w' -> idr_museum_insect_1
    0x77, // 0x150 (336) 'w' -> idr_museum_insect_2
    0x77, // 0x151 (337) 'w' -> idr_museum_art_0
    0x77, // 0x152 (338) 'w' -> idr_museum_art_1
    0x77, // 0x153 (339) 'w' -> idr_museum_fossil_0
    0x77, // 0x154 (340) 'w' -> idr_museum_fossil_1
    0x77, // 0x155 (341) 'w' -> idr_museum_fossil_2
    0x77, // 0x156 (342) 'w' -> idr_museum_shop
    0x77, // 0x157 (343) 'w' -> idr_museum_p1
    0x77, // 0x158 (344) 'w' -> idr_museum_p2
    0x77, // 0x159 (345) 'w' -> idr_museum_p3
    0x77, // 0x15A (346) 'w' -> idr_museum_p4
    0x77, // 0x15B (347) 'w' -> idr_police_A
    0x77, // 0x15C (348) 'w' -> idr_police_B
    0x77, // 0x15D (349) 'w' -> idr_cafe
    0x77, // 0x15E (350) 'w' -> idr_reset
    0x77, // 0x15F (351) 'w' -> idr_gallery
    0x77, // 0x160 (352) 'w' -> idr_tent
    0x77, // 0x161 (353) 'w' -> idr_igloo
    0x77, // 0x162 (354) 'w' -> idr_livehouse_ent
    0x77, // 0x163 (355) 'w' -> idr_photo
    0x77, // 0x164 (356) 'w' -> idr_player_select
    0x77, // 0x165 (357) 'w' -> idr_train
    0x77, // 0x166 (358) 'w' -> idr_tent_insect
    0x77, // 0x167 (359) 'w' -> idr_tent_fish
    0x77, // 0x168 (360) 'w' -> idr_campingcar
};

inline const char* getAcreModelName(uint16_t acreId) {
    if (acreId < ACRE_MODEL_COUNT && AcreModelNames[acreId] != nullptr) {
        return AcreModelNames[acreId];
    }
    return "grd_F_0"; // Default fallback
}

inline uint8_t getAcreCategory(uint16_t acreId) {
    if (acreId < ACRE_MODEL_COUNT) {
        return AcreCategoryTable[acreId];
    }
    return 0;
}

/**
 * @brief Resolves an Acre Category Code into a specific random Acre ID variant.
 * [TOOL] Town_ResolveAcreCategoryToModelId (0x0020201c).
 */
inline uint16_t resolveAcreCategoryToModelId(uint8_t category, uint32_t randomVal) {
    uint16_t candidates[8];
    uint32_t count = 0;
    for (uint32_t i = 0; i < ACRE_MODEL_COUNT; ++i) {
        if (AcreCategoryTable[i] == category && count < 8) {
            candidates[count++] = static_cast<uint16_t>(i);
        }
    }
    if (count == 0) return 0;
    uint32_t pick = static_cast<uint32_t>((static_cast<uint64_t>(count) * randomVal) >> 32);
    return candidates[pick];
}

} // namespace acnl::world
