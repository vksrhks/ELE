/*
 * Display_new.c
 *
 *  Version : 1.0
 *
 *  Created on: Apr 23, 2020
 *      Author: Yoon-whoi Kim
 */

#include "Display.h"
#include "main.h"

Row_TypeDef rt[] = {
    {SHOW, "R ****A S ****A ", 0x01},
    {SHOW, "T ****A Z*****mA", 0x01},
    {SHOW, "RS       *****V ", 0x01},
    {SHOW, "ST       *****V ", 0x01},
    {SHOW, "TR       *****V ", 0x01},
    {SHOW, "UNB       ****% ", 0x01},
    {SHOW, "P ****kW ****kVA", 0x01},
    {SHOW, "PF****% *****KWh", 0x01},
    {SHOW, "PF****% *****MWh", 0x01},
    {SHOW, " F1 **%  F3 **% ", 0x01},
    {SHOW, " F5 **%  F7 **% ", 0x01},
    {SHOW, " F9 **% F11 **% ", 0x01},
    {SHOW, "F13 **% F15 **% ", 0x01},
    {SHOW, "F17 **% F19 **% ", 0x01},
    {SHOW, "F21 **% F23 **% ", 0x01},
    {SHOW, "F25 **% F27 **% ", 0x01},
    {SHOW, "F29 **% F31 **% ", 0x01},
    {SHOW, "F33 **% F35 **% ", 0x01},
    {SHOW, "F37 **% F39 **% ", 0x01},
    {SHOW, "F41 **% F43 **% ", 0x01},
    {SHOW, "F45 **% F47 **% ", 0x01},
    {SHOW, "F49 **% F51 **% ", 0x01},
    {SHOW, "TEMP *****C ***%", 0x01},
    {SHOW, "T-PT100 *****C  ", 0x01},
    {SHOW, "ANALOG I1:****mA", 0x01},
    {SHOW, "ANALOG I2:****mA", 0x01},
    {SHOW, "I ****% Z ****% ", 0x01},
    {SHOW, "V ****% P ****% ", 0x01},
    {SHOW, "M.RUN: ****D**hr", 0x01},
    {SHOW, "M.START CNT:****", 0x01},
    {SHOW, "LOGIC IN 1:* 2:*", 0x01},
    {SHOW, "LOGIC OUT1:* 2:*", 0x01},
    {MENU, " CURRENT PROTECT", 0x00},
    {MENU, " VOLTAGE PROTECT", 0x00},
    {MENU, " POWER PROTECT  ", 0x00},
    {MENU, " HARMONICS      ", 0x00},
    {MENU, " DISPLAY        ", 0x00},
    {MENU, " CONFIG         ", 0x00},
    {MENU, " INFO           ", 0x00},
    {MENU, " TRIP RECORDS   ", 0x00},
    {
        MENU,
        " TRIP TEST      ",
    },
    {MENU, " RESTORE       \x1C", 0x00},
    {MENU, " BACK          \x1C", 0x08},
    {PCURRENT, " REV:  ***s     ", 0x11},
    {PCURRENT, " THRESHOLD: ***A", 0x10},
    {PCURRENT, " STARTING T:***s", 0x11},
    {PCURRENT, " OC:************", 0x10},
    {PCURRENT, "      ****A ***s", 0x15},
    {PCURRENT, "      ****A  **x", 0x15},

    {PCURRENT, " UC:  ****A ***s", 0x11},
    {PCURRENT, " SHORT:***A****s", 0x10},
    {PCURRENT, " PLOSS:***  ***s", 0x10},
    {PCURRENT, " UNBAL:***% ***s", 0x11},
    {PCURRENT, " STALL:***x ***s", 0x10},
    {PCURRENT, " JAM:  ***x ***s", 0x10},
    {PCURRENT, " ZI:*****mA****s", 0x10},
    {PCURRENT, " ZCT: *** *:*** ", 0x10},
    {PCURRENT, " CT 2nd:  *:****", 0x10},
    {PCURRENT, " BACK          \x1C", 0x08},
    {PVOLTAGE, " RATED V: *****V", 0x10},
    {PVOLTAGE, " REV:  ***s     ", 0x11},
    {PVOLTAGE, " OV: *****V ***s", 0x10},
    {PVOLTAGE, " UV: *****V ***s", 0x10},
    {PVOLTAGE, " PL: *****V ***s", 0x10},
    {PVOLTAGE, " UNBAL:***% ***s", 0x11},
    {PVOLTAGE, " OFRQ: ***\xCE  **s", 0x10},
    {PVOLTAGE, " PT:         ***", 0x10},
    {PVOLTAGE, " PT2nd:***:*****", 0x11},
    {PVOLTAGE, " BACK          \x1C", 0x08},
    {PPOWER, " RATED P: ****kW", 0x10},
    {PPOWER, " OP:   ***% ***s", 0x10},
    {PPOWER, " UP:   ***% ***s", 0x10},
    {PPOWER, " OPF:  ***% ***s", 0x10},
    {PPOWER, " UPF:  ***% ***s", 0x10},
    {PPOWER, " BACK          \x1C", 0x08},
    {PHARMONIC, " FUND.FREQ.:**Hz", 0x10},
    {PHARMONIC, " I TARGET:   ***", 0x10},
    {PHARMONIC, " V TARGET:   ***", 0x10},
    {PHARMONIC, " BACK          \x1C", 0x08},
    {PDISPLAY, " CURRENT:    ***", 0x00},
    {PDISPLAY, " VOLTAGE:    ***", 0x00},
    {PDISPLAY, " POWER:      ***", 0x00},
    {PDISPLAY, " POWERDISP: ***", 0x00},
    {PDISPLAY, " HARMONICS:  ***", 0x00},
    {PDISPLAY, " TEMP & HUM: ***", 0x00},
    {PDISPLAY, " ANALOG IN:  ***", 0x00},
    {PDISPLAY, " LOAD FACTOR:***", 0x00},
    {PDISPLAY, " MOTOR LIFE: ***", 0x00},
    {
        PDISPLAY,
        " LOGIC:      ***",
    },
    {PDISPLAY, " A.SCROLL:  ****", 0x00},
    {PDISPLAY, " SCREEN SAVE:***", 0x00},
    {PDISPLAY, " BRIGHTNESS:***%", 0x00},
    {PDISPLAY, " BACK          \x1C", 0x08},
    {PCONFIG, " PHASES:   *****", 0x10},
    {PCONFIG, " ALR:***********", 0x10},
    {PCONFIG, "  \x8d **%         ", 0x15},
    {PCONFIG, "  \x8d***** \x8E*****C", 0x15},
    {PCONFIG, "  \x8d***   \x8E***%  ", 0x15},
    {PCONFIG, "  \x8d***** \x8E*****C", 0x15},
    {PCONFIG, "  \x8d****mA       ", 0x15},
    {PCONFIG, "  \x8d****mA       ", 0x15},
    {PCONFIG, "  TGT * F** \x8d**%", 0x15},
    {PCONFIG, "  D\x8d****  C\x8d****", 0x15},
    {PCONFIG, "  MODE:*********", 0x15},
    {PCONFIG, " DATE:20**/**/**", 0x02},
    {PCONFIG, " TIME:  **:**:**", 0x02},

    {PCONFIG, " ANALOG OUT: ***", 0x10},
    {PCONFIG, " MODBUS:  ******", 0x00},
    {PCONFIG, "  IP************", 0x05},
    {PCONFIG, "  SB************", 0x05},
    {PCONFIG, "  GT************", 0x05},
    {PCONFIG, "  ID:***SPD:****", 0x05},
    {PCONFIG, " R.MODE:*** ***s", 0x00},
    {PCONFIG, " ETC\xDD           ", 0x00},
    {PCONFIG, "  Y-DELTA:   ***", 0x14},
    {PCONFIG, "  FAIL SAFE: ***", 0x14},
    {PCONFIG, "  ANALOG: ****mA", 0x14},
    {PCONFIG, " SECURITY\xDD      ", 0x00},
    {PCONFIG, "  REMOTE:    ***", 0x14},
    {PCONFIG, "  PW MODE:   ***", 0x04},
    {PCONFIG, "  PASSCODE: ****", 0x05},
    {PCONFIG, "  M.LIFE RESET**", 0x04},
    {PCONFIG, "  FACT. RST   **", 0x15},
    {PCONFIG, "  RESTART     **", 0x04},
    {PCONFIG, " BACK          \x1C", 0x08},
    {PINFO, " UYeG-SE80U\xDD    ", 0x00},

    {PINFO, " RUN T:****D**hr", 0x00},
#if OS_VERSION == 1
    {PINFO, " FIRMWARE:v1.2E5", 0x00},
#else
    {PINFO, " FIRMWARE:v1.1d8", 0x00},
#endif
	{PINFO, "    20 JUL 2026", 0x00 },
    {PINFO, " UYeG.CO.KR     ", 0x00},
    {PINFO, " MAC ADDRESS\xDD   ", 0x00},
    {PINFO, "  F469:D53*:****", 0x00},
    {PINFO, " SN:************", 0x00},
    {PINFO, " BACK          \x1C", 0x08},
    {PEVENT, " 0:***** ****.**", 0x00},
    {PEVENT, " ****** ********", 0x00},
    {PEVENT, " 1:***** ****.**", 0x00},
    {PEVENT, " ****** ********", 0x00},
    {PEVENT, " 2:***** ****.**", 0x00},
    {PEVENT, " ****** ********", 0x00},
    {PEVENT, " BACK          \x1C", 0x08},
    {PASSWORD, " PASSCODE:  ****", 0x00},
    {PASSWORD, " BACK          \x1C", 0x08},
    {PTEST, " 97-98 TEST RUN ", 0x00},
    {PTEST, " 57-58 TEST RUN ", 0x00},
    {PTEST, " 07-08 TEST RUN ", 0x00},
    {PTEST, " RESTORE        ", 0x00},
    {PTEST, " BACK          \x1C", 0x08},
};

//   pid, DV,   min, max,   inc, SV,   CR,   SR
WC_TypeDef wt[] = {
    {I1, OS_IL1, 0, 0, 0, 0, 0, 0x00, 0x24},
    {I1, OS_IL2, 0, 0, 0, 0, 0, 0x00, 0xA4},
    {I2, OS_IL3, 0, 0, 0, 0, 0, 0x00, 0x24},
    {I2, OS_Current_exZI, 0, 0, 32000, 0, 0, 0x20, 0x95},
    {V1, OS_Voltage_R, 0, 0, 32000, 0, 0, 0x20, 0x95},
    {V2, OS_Voltage_S, 0, 0, 32000, 0, 0, 0x20, 0x95},
    {V3, OS_Voltage_T, 0, 0, 32000, 0, 0, 0x20, 0x95},
    {UB, OS_Voltage_UB, 0, 0, 0, 0, 0, 0x00, 0xA4},
    {P1, OS_POWER_ACT, 0, 0, 0, 0, 0, 0x00, 0x24},
    {P1, OS_POWER_APP, 0, 0, 0, 0, 0, 0x00, 0x94},
    {P2, OS_POWER_F, 0, 0, 0, 0, 0, 0x00, 0x24},
    {P2, OS_Active_KWH, 0, 0, 1000, 0, 0, 0x20, 0x85},
    {P3, OS_POWER_F, 0, 0, 0, 0, 0, 0x00, 0x24},
    {P3, OS_POWER_H, 0, 0, 9999, 0, 0, 0x00, 0x85},
    {H1, OS_F1, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H1, OS_F3, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H2, OS_F5, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H2, OS_F7, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H3, OS_F9, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H3, OS_F11, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H4, OS_F13, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H4, OS_F15, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H5, OS_F17, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H5, OS_F19, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H6, OS_F21, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H6, OS_F23, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H7, OS_F25, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H7, OS_F27, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H8, OS_F29, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H8, OS_F31, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H9, OS_F33, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H9, OS_F35, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H11, OS_F37, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H11, OS_F39, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H12, OS_F41, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H12, OS_F43, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H13, OS_F45, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H13, OS_F47, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {H14, OS_F49, 0, 0, 0, 0, 0, 0x00, 0x42},
    {H14, OS_F51, 0, 0, 0, 0, 0, 0x00, 0xC2},
    {TEMP, OS_ADC_TEMP, 0, 0, 0, 0, 0, 0x00, 0x55},
    {TEMP, OS_ADC_HUMI, 0, 0, 0, 0, 0, 0x20, 0xC3},
    {PT100, OS_PT_TEMP, 0, -32768, 0, 0, 0, 0x80, 0x85},
    {AI4201, OS_AI0, 0, 0, 0, 0, 0, 0x00, 0xA4},
    {AI4202, OS_AI1, 0, 0, 0, 0, 0, 0x00, 0xA4},
    {LOAD1, OS_LOAD_I, 0, 0, 0, 0, 0, 0x00, 0x24},
    {LOAD1, OS_LOAD_ZI, 0, 0, 0, 0, 0, 0x00, 0xA4},
    {LOAD2, OS_LOAD_V, 0, 0, 0, 0, 0, 0x00, 0x24},
    {LOAD2, OS_LOAD_P, 0, 0, 0, 0, 0, 0x00, 0xA4},
    {MTR_LIFE, OS_MTR_LIFE_Days, 0, 0, 0, 0, 0, 0x20, 0x74},
    {MTR_LIFE, OS_MTR_LIFE_Hrs, 0, 0, 0, 0, 0, 0x20, 0xC2},
    {MTR_CNT, OS_MTR_CNT_Starts, 0, 0, 0, 0, 0, 0x20, 0xC4},
    {LOGIC_IN, OS_LOGIC_IN1, 0, 0, 0, 0, 0, 0x40, 0xB1},
    {LOGIC_IN, OS_LOGIC_IN2, 0, 0, 0, 0, 0, 0x40, 0xF1},
    {LOGIC_OUT, OS_LOGIC_OUT1, 0, 0, 0, 0, 0, 0x40, 0xB1},
    {LOGIC_OUT, OS_LOGIC_OUT2, 0, 0, 0, 0, 0, 0x40, 0xF1},
    {REV, OS_REV_ONOFF, 50, 0, 200, 10, 50, 0x82, 0x73},
    {THRES, OS_REV_Threshold, 40, 10, 8000, 10, 40, 0x12, 0xC3},
    {DELAY, OS_REV_Duration, 500, 0, 30000, 10, 500, 0x82, 0xC3},
    {OC, OS_OC_STATUS, 0, 0, 2, 1, 0, 0x42, 0x4C},
    {DEF, OS_OC_Threshold, 500, 40, 8000, 10, 500, 0x02, 0x64},
    {DEF, OS_OC_Duration, 500, 10, 12000, 10, 500, 0x02, 0xC3},
    {INV, OS_INV_Threshold, 50, 40, 4000, 10, 50, 0x02, 0x64},
    {INV, OS_INV_CLASS, 10, 1, 30, 1, 10, 0x22, 0xD2},

    {UC, OS_UC_Threshold, 40, 40, 8000, 10, 40, 0x92, 0x64},
    {UC, OS_UC_Duration, 500, 10, 12000, 10, 500, 0x03, 0xC3},
    {ISHORT, OS_SC_Threshold, 40, 40, 30000, 10, 40, 0x82, 0x73},
    {ISHORT, OS_SC_Duration, 5, 3, 5, 1, 5, 0x03, 0xB4},
    {PL, OS_I_PL_ONOFF, 0, 0, 1, 1, 0, 0xC2, 0x73},
    {PL, OS_I_PL_Duration, 50, 50, 1000, 10, 50, 0x03, 0xC3},
    {UNB, OS_I_UB_Threshold, 2, 2, 90, 1, 2, 0xA2, 0x73},
    {UNB, OS_I_UB_Duration, 100, 10, 1000, 10, 100, 0x03, 0xC3},
    {STALL, OS_STALL_Threshold, 190, 190, 800, 10, 190, 0x82, 0x73},
    {STALL, OS_STALL_Duration, 50, 50, 50, 10, 50, 0x03, 0xC3},
    {JAM, OS_JAM_Threshold, 100, 100, 800, 50, 100, 0x82, 0x73},
    {JAM, OS_JAM_Duration, 100, 20, 1000, 10, 100, 0x03, 0xC3},
    {EF_Current, OS_EF_Threshold, 10, 10, 10000, 10, 10, 0xA2, 0x45},
    {EF_Current, OS_EF_Duration, 10, 3, 1000, 1, 10, 0x03, 0xB4},
    {EF, OS_EF_InEX, 1, 1, 2, 1, 1, 0xC2, 0x63},
    {EF, OS_EF_CT_Numer, 3, 1, 5, 1, 3, 0x23, 0xA1},
    {EF, OS_EF_CT_Denom, 400, 1, 800, 1, 400, 0x27, 0xC3},
    {CT, OS_CT_Numer, 1, 1, 5, 1, 1, 0x22, 0xA1},
    {CT, OS_CT_Denom, 1, 1, 3600, 1, 1, 0x26, 0xC4},
    {V, OS_V_REV_Rate, 380, 100, 30000, 10, 380, 0x22, 0xA5},
    {VREV, OS_V_REV_STATUS, 50, 0, 200, 10, 50, 0x82, 0x73},
    {OV, OS_OV_Threshold, 440, 20, 30000, 10, 440, 0xA2, 0x55},
    {OV, OS_OV_Duration, 500, 10, 3000, 10, 500, 0x03, 0xC3},
    {UV, OS_UV_Threshold, 19, 19, 30000, 10, 19, 0xB2, 0x55},
    {UV, OS_UV_Duration, 500, 10, 3000, 10, 500, 0x03, 0xC3},
    {VPL, OS_V_PL_Threshold, 20, 20, 30000, 10, 20, 0xB2, 0x55},
    {VPL, OS_V_PL_Duration, 500, 10, 3000, 10, 500, 0x03, 0xC3},
    {VUNB, OS_V_UB_Threshold, 2, 2, 90, 1, 2, 0xA2, 0x73},
    {VUNB, OS_V_UB_Duration, 500, 10, 3000, 10, 500, 0x03, 0xC3},
    {OF, OS_OF_FREQ, 70, 19, 120, 1, 70, 0xA2, 0x73},
    {OF, OS_OF_Duration, 2, 2, 10, 1, 2, 0x23, 0xD2},
    {PT, OS_PT_OnOff, 0, 0, 1, 1, 0, 0xC2, 0xD3},
    {PT_2nd, OS_PT_2nd_Numer, 110, 0, 400, 10, 110, 0x22, 0x73},
    {PT_2nd, OS_PT_2nd_Denom, 6600, 1000, 30000, 100, 6600, 0x22, 0xB5},
    {P, OS_POWER_RATE, 750, 1, 30000, 1, 750, 0x02, 0xA4},
    {OP, OS_OP_Threshold, 100, 100, 800, 1, 100, 0xA2, 0x73},
    {OP, OS_OP_Duration, 500, 10, 12000, 10, 500, 0x03, 0xC3},
    {UP, OS_UP_Threshold, 19, 19, 99, 1, 19, 0xB2, 0x73},
    {UP, OS_UP_Duration, 500, 10, 3000, 10, 500, 0x03, 0xC3},
    {HPF, OS_OPF_Threshold, 0, 0, 100, 1, 0, 0xA2, 0x73},
    {HPF, OS_OPF_Duration, 500, 100, 3000, 10, 500, 0x03, 0xC3},
    {LPF, OS_UPF_Threshold, 0, 0, 100, 1, 0, 0xB2, 0x73},
    {LPF, OS_UPF_Duration, 500, 100, 3000, 10, 500, 0x03, 0xC3},
    {HF, OS_F_Rated, 60, 50, 60, 10, 60, 0x22, 0xC2},
    {HTARGET, OS_SHOW_HDISPLAY, 1, 1, 3, 1, 1, 0x42, 0xD3},
    {HTARGET_V, OS_SHOW_HDISPLAY_V, 1, 1, 3, 1, 1, 0x42, 0xD3},
    {SHOWI, OS_SHOW_I, 1, 0, 1, 1, 1, 0xC2, 0xD3},
    {SHOWV, OS_SHOW_V, 1, 0, 1, 1, 1, 0xC2, 0xD3},
    {SHOWP, OS_SHOW_P, 1, 0, 1, 1, 1, 0xC2, 0xD3},
    {SHOWP_Wh, OS_SHOW_P_MWh_KWh, 1, 0, 1, 1, 1, 0x42, 0xD3},
    {SHOWH, OS_SHOW_H, 0, 0, 3, 1, 0, 0xC2, 0xD3},
    {SHOWT, OS_SHOW_T, 1, 0, 1, 1, 1, 0xC2, 0xD3},
    {SHOW420, OS_SHOW_420, 0, 0, 1, 1, 0, 0xC2, 0xD3},
    {SHOWL, OS_SHOW_LOAD, 1, 0, 1, 1, 1, 0xC2, 0xD3},
    {SHOWM, OS_SHOW_Motor, 1, 0, 1, 1, 1, 0xC2, 0xD3},
    {SHOWLGC, OS_SHOW_LOGIC, 0, 0, 1, 1, 0, 0xC2, 0xD3},
    {SHOWSPEED, OS_SHOW_Speed, 1, 0, 2, 1, 1, 0x42, 0xC4},
    {SCRSAVE, OS_SHOW_EnergySave, 0, 0, 3, 1, 0, 0xC2, 0xD3},
    {DISP_BRIGHT, OS_Brightness, 50, 0, 100, 10, 50, 0x22, 0xC3},
    {PHASES, OS_PHASES_Nbr, 1, 0, 1, 1, 1, 0x42, 0xB5},
    {ALR, OS_ALR_STATUS, 0, 0, 11, 1, 0, 0xC2, 0x5B},
    {ALR_OC, OS_ALR_OC, 60, 50, 99, 1, 60, 0x26, 0x42},
    {ALR_TEMP, OS_ALR_TempOver, 6000, -4000, 12000, 10, 6000, 0x06, 0x35},
    {ALR_TEMP, OS_ALR_TempUnder, -2000, -4000, 12000, 10, -2000, 0x16, 0xA5},
    {ALR_HUMID, OS_ALR_HumOver, 90, 0, 100, 1, 90, 0x26, 0x33},
    {ALR_HUMID, OS_ALR_HumUnder, 10, 0, 100, 1, 10, 0x36, 0xA3},
    {ALR_PT100, OS_ALR_PT100Over, 6000, -4000, 30000, 10, 6000, 0x06, 0x35},
    {ALR_PT100, OS_ALR_PT100Under, -2000, -4000, 30000, 10, -2000, 0x16, 0xA5},
    {ALR_AI0, OS_ALR_420AOver, 1600, 400, 2000, 10, 1600, 0x06, 0x34},

    {ALR_AI1, OS_ALR_420BOver, 1600, 400, 2000, 10, 1600, 0x06, 0x34},

    {ALR_HARMONIC, OS_ALR_HarmonicTarget, 1, 0, 2, 1, 1, 0x42, 0x61},
    {ALR_HARMONIC, OS_ALR_HarmonicOder, 3, 1, 51, 2, 3, 0x26, 0x92},
    {ALR_HARMONIC, OS_ALR_HarmonicPercent, 10, 0, 99, 1, 10, 0x26, 0xD2},
    {ALR_MOTOR, OS_ALR_MotorDay, 60, 0, 9999, 1, 60, 0x26, 0x44},
    {ALR_MOTOR, OS_ALR_MotorCount, 10, 0, 9999, 1, 10, 0x26, 0xC4},
    {ALR_MODE, OS_ALR_MODE, 0, 0, 2, 1, 0, 0x42, 0x79},
    {DATE, OS_EOCR_Year, 20, 20, 99, 1, 20, 0x3A, 0x82},
    {DATE, OS_EOCR_Month, 1, 1, 12, 1, 1, 0x2A, 0xB2},
    {DATE, OS_EOCR_Day, 1, 1, 31, 1, 1, 0x2A, 0xE2},
    {TIME, OS_EOCR_Hour, 0, 0, 23, 1, 0, 0x2A, 0x82},
    {TIME, OS_EOCR_Min, 0, 0, 59, 1, 0, 0x2A, 0xB2},
    {TIME, OS_EOCR_SEC, 0, 0, 59, 1, 0, 0x2A, 0xE2},

    {CURLOOP_AO, OS_EOCR_Curloop, 0, 0, 4, 1, 0, 0xC2, 0xD3},
    {MODBUS, OS_Modbus_Select, 0, 0, 1, 1, 0, 0x42, 0xA6},
    {IP, OS_Modbus_IP1, 192, 0, 255, 1, 192, 0x2A, 0x43},
    {IP, OS_Modbus_IP2, 168, 0, 255, 1, 168, 0x2A, 0x73},
    {IP, OS_Modbus_IP3, 200, 0, 255, 1, 200, 0x2A, 0xA3},
    {IP, OS_Modbus_IP4, 2, 0, 255, 1, 254, 0x2A, 0xD3},
    {SUB, OS_Modbus_Sub1, 255, 0, 255, 1, 255, 0x2A, 0x43},
    {SUB, OS_Modbus_Sub2, 255, 0, 255, 1, 255, 0x2A, 0x73},
    {SUB, OS_Modbus_Sub3, 255, 0, 255, 1, 255, 0x2A, 0xA3},
    {SUB, OS_Modbus_Sub4, 0, 0, 255, 1, 0, 0x2A, 0xD3},
    {GATEWAY, OS_Modbus_Gate1, 192, 0, 255, 1, 192, 0x2A, 0x43},
    {GATEWAY, OS_Modbus_Gate2, 168, 0, 255, 1, 168, 0x2A, 0x73},
    {GATEWAY, OS_Modbus_Gate3, 200, 0, 255, 1, 200, 0x2A, 0xA3},
    {GATEWAY, OS_Modbus_Gate4, 1, 0, 255, 1, 1, 0x2A, 0xD3},
    {ADDR_RTU, OS_Modbus_ID, 32, 0, 255, 1, 32, 0x26, 0x53},
    {ADDR_RTU, OS_Modbus_Boardrate, 0, 0, 1, 1, 0, 0x62, 0xC4},
    {RSTCONFIG, OS_RST_Mode, 0, 0, 1, 1, 0, 0xC2, 0x83},
    {RSTCONFIG, OS_RST_Duration, 1000, 50, 30000, 10, 1000, 0x03, 0xC3},
    {YD, OS_YD_OnOff, 0, 0, 1, 1, 0, 0xE2, 0xD3},
    {FAILSAFE, OS_FAIL_SAFE, 0, 0, 1, 1, 0, 0xE2, 0xD3},
    {CURRENTLOOP, OS_CurrentLoop_Rage, 0, 0, 1, 1, 0, 0x42, 0xA4},
    {REMOTE, OS_Remote_ONOFF, 1, 0, 1, 1, 1, 0xC2, 0xD3},
    {PWCONFIG, OS_PW_STATUS, 0, 0, 1, 1, 0, 0xC2, 0xD3},
    {PIN, OS_PW_VALUE1, 0, 0, 9, 1, 0, 0x22, 0xC1},
    {PIN, OS_PW_VALUE2, 0, 0, 9, 1, 0, 0x22, 0xD1},
    {PIN, OS_PW_VALUE3, 0, 0, 9, 1, 0, 0x22, 0xE1},
    {PIN, OS_PW_VALUE4, 0, 0, 9, 1, 0, 0x22, 0xF1},
    {MTR_Reset, OS_Motor_Reset_Confirm, 0, 0, 1, 1, 0, 0x42, 0xE2},
    {FRESET, OS_FRESET, 0, 0, 1, 1, 0, 0x42, 0xE2},
    {RESTART, OS_RESTART, 0, 0, 1, 1, 0, 0x42, 0xE2},

    {RUN, OS_EOCR_RUN_day, 0, 0, 0, 0, 0, 0x20, 0x74},
    {RUN, OS_EOCR_RUN_Hour, 0, 0, 0, 0, 0, 0x20, 0xC2},
    {EVT1, OS_EVT1_TYPE, 0, 0, 0, 0, 0, 0x40, 0x35},
    {EVT1, OS_EVT1_INT, 0, 0, 0, 0, 0, 0x20, 0x94},
    {EVT1, OS_EVT1_FRACTION, 0, 0, 0, 0, 0, 0x28, 0xE2},
    {EVT1_MOMENT, OS_EVT1_HH, 0, 0, 0, 0, 0, 0x28, 0x12},
    {EVT1_MOMENT, OS_EVT1_MM, 0, 0, 0, 0, 0, 0x28, 0x32},
    {EVT1_MOMENT, OS_EVT1_SS, 0, 0, 0, 0, 0, 0x28, 0x52},
    {EVT1_MOMENT, OS_EVT1_YYYY, 0, 0, 0, 0, 0, 0x28, 0x84},
    {EVT1_MOMENT, OS_EVT1_MN, 0, 0, 0, 0, 0, 0x28, 0xC2},
    {EVT1_MOMENT, OS_EVT1_DD, 0, 0, 0, 0, 0, 0x28, 0xE2},
    {EVT2, OS_EVT2_TYPE, 0, 0, 0, 0, 0, 0x40, 0x35},
    {EVT2, OS_EVT2_INT, 0, 0, 0, 0, 0, 0x20, 0x94},
    {EVT2, OS_EVT2_FRACTION, 0, 0, 0, 0, 0, 0x28, 0xE2},
    {EVT2_MOMENT, OS_EVT2_HH, 0, 0, 0, 0, 0, 0x28, 0x12},
    {EVT2_MOMENT, OS_EVT2_MM, 0, 0, 0, 0, 0, 0x28, 0x32},
    {EVT2_MOMENT, OS_EVT2_SS, 0, 0, 0, 0, 0, 0x28, 0x52},
    {EVT2_MOMENT, OS_EVT2_YYYY, 0, 0, 0, 0, 0, 0x28, 0x84},
    {EVT2_MOMENT, OS_EVT2_MN, 0, 0, 0, 0, 0, 0x28, 0xC2},
    {EVT2_MOMENT, OS_EVT2_DD, 0, 0, 0, 0, 0, 0x28, 0xE2},
    {EVT3, OS_EVT3_TYPE, 0, 0, 0, 0, 0, 0x40, 0x35},
    {EVT3, OS_EVT3_INT, 0, 0, 0, 0, 0, 0x20, 0x94},
    {EVT3, OS_EVT3_FRACTION, 0, 0, 0, 0, 0, 0x28, 0xE2},
    {EVT3_MOMENT, OS_EVT3_HH, 0, 0, 0, 0, 0, 0x28, 0x12},
    {EVT3_MOMENT, OS_EVT3_MM, 0, 0, 0, 0, 0, 0x28, 0x32},
    {EVT3_MOMENT, OS_EVT3_SS, 0, 0, 0, 0, 0, 0x28, 0x52},
    {EVT3_MOMENT, OS_EVT3_YYYY, 0, 0, 0, 0, 0, 0x28, 0x84},
    {EVT3_MOMENT, OS_EVT3_MN, 0, 0, 0, 0, 0, 0x28, 0xC2},
    {EVT3_MOMENT, OS_EVT3_DD, 0, 0, 0, 0, 0, 0x28, 0xE2},
    {PW, OS_PW1, 0, 0, 9, 1, 0, 0x22, 0xC1},
    {PW, OS_PW2, 0, 0, 9, 1, 0, 0x22, 0xD1},
    {PW, OS_PW3, 0, 0, 9, 1, 0, 0x22, 0xE1},
    {PW, OS_PW4, 0, 0, 9, 1, 0, 0x22, 0xF1},

};

WC_Text_TypeDef wtt[] = {

    {REV_OnOff, 1, "ON"},
    {OC_Type, 0, "FIX"},
    {OC_Type, 1, "COLD CURVE"},
    {OC_Type, 2, "THERMAL CAPA"},
    {PL_OnOff, 1, "ON"},
    {EF_InEx, 1, "INT"},
    {EF_InEx, 2, "EXT"},
    {VREV_OnOff, 1, "ON"},
    {PT_OnOff, 1, "ON"},
    {HTARGET_Channel, 1, "R"},
    {HTARGET_Channel, 2, "S"},
    {HTARGET_Channel, 3, "T"},
    {HTARGET_V_Channel, 1, "RS"},
    {HTARGET_V_Channel, 2, "ST"},
    {HTARGET_V_Channel, 3, "TR"},
    {SHOWI_OnOff, 1, "ON"},
    {SHOWV_OnOff, 1, "ON"},
    {SHOWP_OnOff, 1, "ON"},
    {SHOWP_MWh_KWh, 0, "KWh"},
    {SHOWP_MWh_KWh, 1, "MWh"},
    {SHOWH_OnOff, 1, "I"},
    {SHOWH_OnOff, 2, "V"},
    {SHOWH_OnOff, 3, "Z"},
    {SHOWT_OnOff, 1, "ON"},
    {SHOW420_OnOff, 1, "ON"},
    {SHOWL_OnOff, 1, "ON"},
    {SHOWM_OnOff, 1, "ON"},
    {SHOWSPEED_NorFast, 0, " OFF"},
    {SHOWSPEED_NorFast, 1, "SLOW"},
    {SHOWSPEED_NorFast, 2, "FAST"},
    {SCRSAVE_OnOff, 1, "1m"},
    {SCRSAVE_OnOff, 2, "10m"},
    {SCRSAVE_OnOff, 3, "60m"},
    {EVT1_TYPE, 0, "NONE"},
    {EVT1_TYPE, 1, "OC"},
    {EVT1_TYPE, 2, "UC"},
    {EVT1_TYPE, 3, "SHORT"},
    {EVT1_TYPE, 4, "PL"},
    {EVT1_TYPE, 5, "UNB"},
    {EVT1_TYPE, 6, "STALL"},
    {EVT1_TYPE, 7, "JAM"},
    {EVT1_TYPE, 8, "EF"},
    {EVT1_TYPE, 9, "OV"},
    {EVT1_TYPE, 10, "UV"},
    {EVT1_TYPE, 11, "PL\xC4V"},
    {EVT1_TYPE, 12, "UNB\xC4V"},
    {EVT1_TYPE, 13, "OVERF"},
    {EVT1_TYPE, 14, "OP"},
    {EVT1_TYPE, 15, "UP"},
    {EVT1_TYPE, 16, "OPF"},
    {EVT1_TYPE, 17, "UPF"},
    {EVT1_TYPE, 18, "REV"},
    {EVT1_TYPE, 19, "REV\xC4V"},
    {EVT2_TYPE, 0, "NONE"},
    {EVT2_TYPE, 1, "OC"},
    {EVT2_TYPE, 2, "UC"},
    {EVT2_TYPE, 3, "SHORT"},
    {EVT2_TYPE, 4, "PL"},
    {EVT2_TYPE, 5, "UNB"},
    {EVT2_TYPE, 6, "STALL"},
    {EVT2_TYPE, 7, "JAM"},
    {EVT2_TYPE, 8, "EF"},
    {EVT2_TYPE, 9, "OV"},
    {EVT2_TYPE, 10, "UV"},
    {EVT2_TYPE, 11, "PL\xC4V"},
    {EVT2_TYPE, 12, "UNB\xC4V"},
    {EVT2_TYPE, 13, "OVERF"},
    {EVT2_TYPE, 14, "OP"},
    {EVT2_TYPE, 15, "UP"},
    {EVT2_TYPE, 16, "OPF"},
    {EVT2_TYPE, 17, "UPF"},
    {EVT2_TYPE, 18, "REV"},
    {EVT2_TYPE, 19, "REV\xC4V"},
    {EVT3_TYPE, 0, "NONE"},
    {EVT3_TYPE, 1, "OC"},
    {EVT3_TYPE, 2, "UC"},
    {EVT3_TYPE, 3, "SHORT"},
    {EVT3_TYPE, 4, "PL"},
    {EVT3_TYPE, 5, "UNB"},
    {EVT3_TYPE, 6, "STALL"},
    {EVT3_TYPE, 7, "JAM"},
    {EVT3_TYPE, 8, "EF"},
    {EVT3_TYPE, 9, "OV"},
    {EVT3_TYPE, 10, "UV"},
    {EVT3_TYPE, 11, "PL\xC4V"},
    {EVT3_TYPE, 12, "UNB\xC4V"},
    {EVT3_TYPE, 13, "OVERF"},
    {EVT3_TYPE, 14, "OP"},
    {EVT3_TYPE, 15, "UP"},
    {EVT3_TYPE, 16, "OPF"},
    {EVT3_TYPE, 17, "UPF"},
    {EVT3_TYPE, 18, "REV"},
    {EVT3_TYPE, 19, "REV\xC4V"},
    {PHASES_Nbr, 0, "R-T"},
    {PHASES_Nbr, 1, "R-S-T"},
    {ALR_OnOff, 1, "OC"},
    {ALR_OnOff, 2, "UC"},
    {ALR_OnOff, 3, "OV"},
    {ALR_OnOff, 4, "UV"},
    {ALR_OnOff, 5, "TEMP IN"},
    {ALR_OnOff, 6, "HUMIDITY IN"},
    {ALR_OnOff, 7, "TEMP PT100"},
    {ALR_OnOff, 8, "ANALOG I1"},
    {ALR_OnOff, 9, "ANALOG I2"},
    {ALR_OnOff, 10, "HARMONICS"},
    {ALR_OnOff, 11, "MOTOR LIFE"},
    {ALR_HarmonicTarget, 0, "I"},
    {ALR_HarmonicTarget, 1, "V"},
    {ALR_HarmonicTarget, 2, "Z"},
    {ALR_ModeNorInvPul, 0, "POSITIVE"},
    {ALR_ModeNorInvPul, 1, "NEGATIVE"},
    {ALR_ModeNorInvPul, 2, "PULSE"},
    {CURLOOP_AO_Target, 1, "I"},
    {CURLOOP_AO_Target, 2, "V"},
    {CURLOOP_AO_Target, 3, "P"},
    {CURLOOP_AO_Target, 4, "Z"},
    {MODBUS_TCPRTU, 0, "TCP/IP"},
    {MODBUS_TCPRTU, 1, "RTU"},
    {RTU_Speed, 0, "NORM"},
    {RTU_Speed, 1, "FAST"},
    {RST_Mode, 0, "BTN"},
    {RST_Mode, 1, "DUR"},
    {YD_OnOff, 1, "ON"},
    {FAILSAFE_OnOff, 1, "ON"},
    {CURRENTLOOP_Range, 0, "4-20"},
    {CURRENTLOOP_Range, 1, "0-20"},
    {REMOTE_OnOff, 1, "ON"},
    {PWCONFIG_OnOff, 1, "ON"},
    {FRESET_Confirm, 0, "\x2D\xDF"},
    {FRESET_Confirm, 1, "OK"},
    {RESTART_Confirm, 0, "\x2D\xDF"},
    {RESTART_Confirm, 1, "OK"},
    {MTR_Reset_Confirm, 0, "\x2D\xDF"},
    {MTR_Reset_Confirm, 1, "OK"},
    {LOGIC_IN1, 0, "\x2D"},
    {LOGIC_IN1, 1, "\xD0"},
    {LOGIC_IN2, 0, "\x2D"},
    {LOGIC_IN2, 1, "\xD0"},
    {LOGIC_OUT1, 0, "\x2D"},
    {LOGIC_OUT1, 1, "\xD0"},
    {LOGIC_OUT2, 0, "\x2D"},
    {LOGIC_OUT2, 1, "\xD0"},
    {SHOWLGC_OnOff, 1, "ON"},
};

//   id, rid, rVal
Rel_TypeDef wrt[] = {

    {(uint8_t)THRES_Threshold, DEF_Threshold},
    {(uint8_t)UC_Threshold, DEF_Threshold},
    {(uint8_t)UV_Threshold, OV_Threshold},
    {(uint8_t)VPL_Threshold, V_Rated},
    {(uint8_t)UP_Threshold, OP_Threshold},
    {(uint8_t)LPF_Threshold, HPF_Threshold},
    {(uint8_t)ALR_TempUnder, ALR_TempOver},
    {(uint8_t)ALR_HumidUnder, ALR_HumidOver},
    {(uint8_t)ALR_PT100Under, ALR_PT100Over},

    {(uint8_t)DEF_Duration, DEF_Threshold},
    {(uint8_t)INV_Class, INV_Threshold},
    {(uint8_t)UC_Duration, UC_Threshold},
    {(uint8_t)SHORT_Duration, SHORT_Threshold},
    {(uint8_t)PL_Duration, PL_OnOff},
    {(uint8_t)UNB_Duration, UNB_Threshold},
    {(uint8_t)STALL_Duration, STALL_Threshold},
    {(uint8_t)JAM_Duration, JAM_Threshold},
    {(uint8_t)EF_Duration, EF_Threshold},
    {(uint8_t)OV_Duration, OV_Threshold},
    {(uint8_t)UV_Duration, UV_Threshold},
    {(uint8_t)VPL_Duration, VPL_Threshold},
    {(uint8_t)VUNB_Duration, VUNB_Threshold},
    {(uint8_t)OP_Duration, OP_Threshold},
    {(uint8_t)UP_Duration, UP_Threshold},
    {(uint8_t)HPF_Duration, HPF_Threshold},
    {(uint8_t)LPF_Duration, LPF_Threshold},
    {(uint8_t)RST_Duration, RST_Mode},
    {(uint8_t)EF_CT_Numer, EF_InEx},
    {(uint8_t)EF_CT_Denom, EF_InEx},
    {(uint8_t)OF_Freq_Duration, OF_Frequency},
};

Rel_TypeDef rrt[] = {

    {V1, SHOWV_OnOff, 1},
    {V2, SHOWV_OnOff, 1},
    {V3, SHOWV_OnOff, 1},
    {UB, SHOWV_OnOff, 1},
    {I1, SHOWI_OnOff, 1},
    {I2, SHOWI_OnOff, 1},
    {P1, SHOWP_OnOff, 1},
    {P2, SHOWP_MWh_KWh, 0},
    {P3, SHOWP_MWh_KWh, 1},
    {H1, SHOWH_OnOff, 1},
    {H2, SHOWH_OnOff, 1},
    {H3, SHOWH_OnOff, 1},
    {H4, SHOWH_OnOff, 1},
    {H5, SHOWH_OnOff, 1},
    {H6, SHOWH_OnOff, 1},
    {H7, SHOWH_OnOff, 1},
    {H8, SHOWH_OnOff, 1},
    {H9, SHOWH_OnOff, 1},
    {H11, SHOWH_OnOff, 1},
    {H12, SHOWH_OnOff, 1},
    {H13, SHOWH_OnOff, 1},
    {H14, SHOWH_OnOff, 1},
    {H1, SHOWH_OnOff, 2},
    {H2, SHOWH_OnOff, 2},
    {H3, SHOWH_OnOff, 2},
    {H4, SHOWH_OnOff, 2},
    {H5, SHOWH_OnOff, 2},
    {H6, SHOWH_OnOff, 2},
    {H7, SHOWH_OnOff, 2},
    {H8, SHOWH_OnOff, 2},
    {H9, SHOWH_OnOff, 2},
    {H11, SHOWH_OnOff, 2},
    {H12, SHOWH_OnOff, 2},
    {H13, SHOWH_OnOff, 2},
    {H14, SHOWH_OnOff, 2},
    {H1, SHOWH_OnOff, 3},
    {H2, SHOWH_OnOff, 3},
    {H3, SHOWH_OnOff, 3},
    {H4, SHOWH_OnOff, 3},
    {H5, SHOWH_OnOff, 3},
    {H6, SHOWH_OnOff, 3},
    {H7, SHOWH_OnOff, 3},
    {H8, SHOWH_OnOff, 3},
    {H9, SHOWH_OnOff, 3},
    {H11, SHOWH_OnOff, 3},
    {H12, SHOWH_OnOff, 3},
    {H13, SHOWH_OnOff, 3},
    {H14, SHOWH_OnOff, 3},
    {PT100, SHOWT_OnOff, 1},
    {TEMP, SHOWT_OnOff, 1},
    {AI4201, SHOW420_OnOff, 1},
    {AI4202, SHOW420_OnOff, 1},
    {LOAD1, SHOWL_OnOff, 1},
    {LOAD2, SHOWL_OnOff, 1},
    {MTR_LIFE, SHOWM_OnOff, 1},
    {MTR_CNT, SHOWM_OnOff, 1},
    {DELAY, OC_Type, 0},
    {DEF, OC_Type, 0},
    {INV, OC_Type, 1},
    {INV, OC_Type, 2},
    {UC, OC_Type, 0},
    {REV, PHASES_Nbr, 1},
    {VREV, PHASES_Nbr, 1},
    {UNB, PHASES_Nbr, 1},
    {VUNB, PHASES_Nbr, 1},
    {ALR_MODE, ALR_OnOff, 1},
    {ALR_MODE, ALR_OnOff, 2},
    {ALR_MODE, ALR_OnOff, 3},
    {ALR_MODE, ALR_OnOff, 4},
    {ALR_MODE, ALR_OnOff, 5},
    {ALR_MODE, ALR_OnOff, 6},
    {ALR_MODE, ALR_OnOff, 7},
    {ALR_MODE, ALR_OnOff, 8},
    {ALR_MODE, ALR_OnOff, 9},
    {ALR_MODE, ALR_OnOff, 10},
    {ALR_MODE, ALR_OnOff, 11},
    {ALR_OC, ALR_OnOff, 1},
    {ALR_TEMP, ALR_OnOff, 5},
    {ALR_HUMID, ALR_OnOff, 6},
    {ALR_PT100, ALR_OnOff, 7},
    {ALR_AI0, ALR_OnOff, 8},
    {ALR_AI1, ALR_OnOff, 9},
    {ALR_HARMONIC, ALR_OnOff, 10},
    {ALR_MOTOR, ALR_OnOff, 11},
    {IP, MODBUS_TCPRTU, 0},
    {SUB, MODBUS_TCPRTU, 0},
    {GATEWAY, MODBUS_TCPRTU, 0},
    {ADDR_RTU, MODBUS_TCPRTU, 1},
    {PIN, PWCONFIG_OnOff, 1},
    {LOGIC_IN, SHOWLGC_OnOff, 1},
    {LOGIC_OUT, SHOWLGC_OnOff, 1},
    {FRESET, PWCONFIG_OnOff, 1},
    {PT_2nd, PT_OnOff, 1},
};

Menu_Rel_TypeDef mrt[] = {
    {CURRENT, PCURRENT},   {VOLTAGE, PVOLTAGE}, {POWER, PPOWER},
    {HARMONIC, PHARMONIC}, {DISPLAY, PDISPLAY}, {CONFIG, PCONFIG},
    {INFO, PINFO},         {EVENT, PEVENT},     {TEST, PTEST},
};

void DISP_CT_Update() {

  if (wt[EF_InEx].setValue == 1) {
    wt[CT_Denom].max = 1;
    wt[CT_Denom].setValue = 1;
    if (rba == LCD_FIRST) {
      DISP_Print_Row(row + 1, rba ^ ROW_BASE_TOGGLE);
    }
  } else {
    wt[CT_Denom].max = 3600;
  }
}
void DISP_Init() {
  TIM4->CNT = 27000;
  encPrev = TIM4->CNT;
  encCurr = TIM4->CNT;
  cntPrs = 0;
  cntRls = 0;
  cntIdle = 0;
  page = SHOW;
  row = I1;
  rba = LCD_FIRST;
  editing = 0;
  idle = 0;
  dispTrip = 0;
  pChange = 0;
  writeProtect = 0;
  dediting = 0;
  tediting = 0;
  btn = DEFAULT;
  cLCD_Change_Brightness(wt[BRIGHTNESS].setValue);

  DISP_CT_Update();
  //	DISP_Print_Row(V1, rba);
  //	DISP_Print_Row(V2, rba ^ ROW_BASE_TOGGLE);
}

void DISP_Update() {
  encCurr = TIM4->CNT;
  DISP_Button_Input_Handler();
  DISP_Aux_Btn_Classify();
  static uint16_t tripCnt = 0;

  if (dispTrip) {
    if (wt[RST_Mode].setValue == 1) {
      tripCnt++;
      if (tripCnt * 10 >= wt[RST_Duration].setValue) {
        DISP_Write_Release();
        DISP_Restore();
        dispTrip = 0;
        tripCnt = 0;
      }
    }
  }

  switch (page) {
  case SHOW:
    DISP_Show_Page();
    break;
  case MENU:
    DISP_Menu_Page();
    break;
  default:
    DISP_Child_Page();
  }
}

void DISP_Show_Page() {
  static uint8_t scroll = 0;
  ;
  switch (btn) {
  case CLICKED:
    scroll = 0;
    if (idle) {
      cLCD_Display_Control(BIT_DISPLAY_ON, BIT_CURSOR_OFF, BIT_BLINK_OFF);
      idle = 0;
    } else {
      Row_Enum rowFirst;
      if (DISP_Aux_Find_First_Row(&rowFirst, MENU)) {
        row = rowFirst;
      }
      DISP_Change_Page(MENU, row, LCD_FIRST);
      DISP_Print_Cursor(row, rba, CURSOR);
    }
    cntIdle = 0;
    cntPrs = 0;
    return;
  case PRESSED:
    if (dispTrip) {
      DISP_Write_Release();
      DISP_Restore();
      dispTrip = 0;
    }
    if (isPressed == 0) {
      cntPrs = 0;
    }
    break;
  case IDLE:
    scroll = 1;
    break;
  default:
    if (isPressed == 0) {
      cntPrs = 0;
    }
  }
  int8_t encDiff = (int8_t)(encCurr - encPrev) / 4;
  if (encDiff) {
    scroll = 0;
    DISP_Navigate_Row();
  }
  // No Encoder Input
  else {
    // Handle Idle Operation
    if (wt[SCRSAVE_OnOff].setValue) {
      if (idle) {
        return;
      } else {
        // Check Idle state
        uint8_t scrOff = wt[SCRSAVE_OnOff].setValue;
        uint16_t idleTime = scrOff == 1   ? 600
                            : scrOff == 2 ? 6000
                            : scrOff == 3 ? 36000
                                          : 0;
        if (cntIdle > idleTime) {
          // Start Idle mode
          cLCD_Display_Control(BIT_DISPLAY_OFF, BIT_CURSOR_OFF, BIT_BLINK_OFF);
          Row_Enum rowFirst;
          if (DISP_Aux_Find_First_Row(&rowFirst, page)) {
            row = rowFirst;
          }
          idle = 1;
          cntIdle = 0;
          return;
        } else {
          cntIdle++;
        }
      }
    }
    // Handle Scroll Operation
    if (scroll) {
      DISP_Print_Scroll(wt[SHOWSPEED_NorFast].setValue);
    }
    static uint8_t showCnt = 0;
    showCnt++;
    if (showCnt == 5) {
      DISP_Print_Screen();
      showCnt = 0;
    }
  }
}

void DISP_Menu_Page() {
  Row_Enum rowFirst;
  switch (btn) {
  case CLICKED:
    // Check current row is CONFIG
    if (row == CONFIG) {
      // Check PW OnOff
      if (wt[PWCONFIG_OnOff].setValue) {
        // store current row
        row_setup = row;
        rba_setup = rba;
        // Move to PASSWORD
        Row_Enum rowFirst;
        if (DISP_Aux_Find_First_Row(&rowFirst, PASSWORD)) {
          row = rowFirst;
        }
        DISP_Change_Page(PASSWORD, row, LCD_FIRST);
        WC_Enum wcNext;
        if (DISP_Aux_Find_First_WC(&wcNext, row) &&
            (wt[wcNext].ctrlReg &
             DISP_WC_CR_EDIT)) // exist: return 1, update wc
                               // not exist: return 0, reset wc to 0xFF;
        {
          wc = wcNext;
          // raise editing flag
          DISP_Aux_Reset_Ref(wt[wc].setValue);
          DISP_Print_Cursor(row, rba, BLANK);
          editing = 1;
          // remove cursor
        }
        // DISP_Print_Cursor(row, rba, CURSOR);
        cntPrs = 0;
        return;
      }
    } else if (rt[row].ctrlReg & DISP_ROW_CR_BACK) {
      if (DISP_Aux_Find_First_Row(&rowFirst, SHOW)) {
        row = rowFirst;
      }
      DISP_Change_Page(SHOW, row, LCD_FIRST);
      cntPrs = 0;
      return;
    } else if (row == RESTORE) {
      DISP_Write_Release();
      DISP_Restore();
      DISP_Change_Page(MENU, CURRENT, LCD_FIRST);
      DISP_Print_Cursor(row, rba, CURSOR);
      dispTrip = 0;
      cntPrs = 0;
      return;
    }
    // store current row
    row_setup = row;
    rba_setup = rba;
    // Move to Child Page
    Page_Enum menu;
    DISP_Aux_Find_Page(&menu, row);
    if (DISP_Aux_Find_First_Row(&rowFirst, menu)) {
      row = rowFirst;
    }
    DISP_Change_Page(menu, row, LCD_FIRST);
    DISP_Print_Cursor(row, rba, CURSOR);
    cntPrs = 0;
    return;
  case PRESSED:
    // move to SHOW
    if (dispTrip) {
      DISP_Write_Release();
      DISP_Restore();
      dispTrip = 0;
    }
    if (pChange) {
      if (isPressed) {
        return;
      } else {
        cntPrs = 0;
        pChange = 0;
        return;
      }
    } else {
      if (DISP_Aux_Find_First_Row(&rowFirst, SHOW)) {
        row = rowFirst;
      }
      DISP_Change_Page(SHOW, row, LCD_FIRST);
      return;
    }

  case IDLE:
    // move to SHOW
    if (DISP_Aux_Find_First_Row(&rowFirst, SHOW)) {
      row = rowFirst;
    }
    DISP_Change_Page(SHOW, row, LCD_FIRST);
    cntPrs = 0;
    return;
  default:
    if (isPressed == 0) {
      cntPrs = 0;
      pChange = 0;
    }
    break;
  }
  // Navigate
  DISP_Navigate_Row();
}

void DISP_Child_Page() {
  WC_Enum wcNext;
  Row_Enum rowFirst;
  switch (btn) {
  case CLICKED:
    // editing
    if (editing) {
      // next wc exist
      if (DISP_Aux_Find_Next_WC(&wcNext, wc)) {
        // change to next wc
        // reset refCnt, etc.
        if (wc == DATE_MM) {
          uint8_t mm = wt[wc].setValue;
          if (mm == 1 || mm == 3 || mm == 5 || mm == 7 || mm == 8 || mm == 10 ||
              mm == 12) {
            wt[DATE_DD].max = 31;
          } else if (mm == 4 || mm == 6 || mm == 9 || mm == 11) {
            wt[DATE_DD].max = 30;
            if (wt[DATE_DD].setValue > 30) {
              wt[DATE_DD].setValue = 30;
              DISP_Print_WC(DATE_DD, rba);
            }
          } else {
            uint8_t yy = wt[DATE_YYYY].setValue;
            if (((yy % 4 == 0) && (yy % 100 != 0)) || (yy % 400 == 0)) {
              wt[DATE_DD].max = 29;
              if (wt[DATE_DD].setValue > 29) {
                wt[DATE_DD].setValue = 29;
                DISP_Print_WC(DATE_DD, rba);
              }
            } else {
              wt[DATE_DD].max = 28;
              if (wt[DATE_DD].setValue > 28) {
                wt[DATE_DD].setValue = 28;
                DISP_Print_WC(DATE_DD, rba);
              }
            }
          }
        }
        DISP_Print_WC(wc, rba);
        wc = wcNext;
        DISP_Aux_Reset_Ref(wt[wc].setValue);

      }
      // next wc not exist
      else {
        /* CLICKED AFTER THE LAST WC START */
        if (row == DATE) {
          uint8_t mm = wt[DATE_MM].setValue;
          if (mm == 2) {
            uint8_t yy = wt[DATE_YYYY].setValue;
            if (yy % 4 == 0) {
              wt[DATE_DD].max = 29;
              if (wt[DATE_DD].setValue > 29) {
                wt[DATE_DD].setValue = 29;
                DISP_Print_WC(DATE_DD, rba);
              }
            } else {
              wt[DATE_DD].max = 28;
              if (wt[DATE_DD].setValue > 28) {
                wt[DATE_DD].setValue = 28;
                DISP_Print_WC(DATE_DD, rba);
              }
            }
          }
          sDate.Date = (int16_t)(wt[DATE_DD].setValue);
          sDate.Month = (int16_t)(wt[DATE_MM].setValue);
          sDate.Year = (int16_t)(wt[DATE_YYYY].setValue);
          HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
          HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
          HAL_RTCEx_BKUPWrite(&hrtc, RTC_BKP_DR1, 0xF022);
          dediting = 0;

        } else if (row == PW) {
          if (wt[PW1].setValue == wt[PIN_1].setValue &&
              wt[PW2].setValue == wt[PIN_2].setValue &&
              wt[PW3].setValue == wt[PIN_3].setValue &&
              wt[PW4].setValue == wt[PIN_4].setValue) {
            Row_Enum rowFirst;
            if (DISP_Aux_Find_First_Row(&rowFirst, PCONFIG)) {
              row = rowFirst;
            }
            DISP_Change_Page(PCONFIG, row, rba);
            DISP_Print_Cursor(row, rba, CURSOR);

            editing = 0;
            wt[PW1].setValue = 0;
            wt[PW2].setValue = 0;
            wt[PW3].setValue = 0;
            wt[PW4].setValue = 0;
            cntPrs = 0;
            return;
          } else {
            // add cursor
            wt[PW1].setValue = 0;
            wt[PW2].setValue = 0;
            wt[PW3].setValue = 0;
            wt[PW4].setValue = 0;
            DISP_Print_Row(row, rba);
            DISP_Print_Cursor(row, rba, CURSOR);
          }

        } else if (row == FRESET && wt[FRESET_Confirm].setValue == 1) {
          DISP_Init();
          for (uint16_t i = 0; i < NBR_OF_ELEMS(wt); i++) {
            wt[i].setValue = wt[i].defaultValue;
          }
          DISP_Factory_Reset();
          return;
        } else if (row == MODBUS) {
          DISP_Modbus();
        } else if (row == ADDR_RTU) {
          DISP_RTU_BaudRate();
        } else if (row == TIME) {
          sTime.Hours = (int16_t)(wt[TIME_HH].setValue);
          sTime.Minutes = (int16_t)(wt[TIME_MM].setValue);
          sTime.Seconds = (int16_t)(wt[TIME_SS].setValue);
          HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
          HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
          HAL_RTCEx_BKUPWrite(&hrtc, RTC_BKP_DR1, 0xF022);
          tediting = 0;
        } else if (row == MTR_Reset && wt[MTR_Reset_Confirm].setValue == 1) {
          DISP_MTR_Reset();

          wt[MTR_Reset_Confirm].setValue = 0;
          if (rba == LCD_SECOND) {
            Row_Enum rowNext;
            if (DISP_Aux_Find_Next_Row(&rowNext, row, -1)) {
              DISP_Print_Row(rowNext, rba ^ ROW_BASE_TOGGLE);
            }
          }
        } else if (row == RESTART) {
          DISP_Restart();
        } else if (row == CT) {
          DISP_CTChange();
        } else if (row == IP) {
          DISP_IPChange();
        } else if (row == EF) {
          if (wt[EF_InEx].setValue == 1) {
            wt[CT_Denom].max = 1;
            wt[CT_Denom].setValue = 1;
            if (rba == LCD_FIRST) {
              DISP_Print_Row(row + 1, rba ^ ROW_BASE_TOGGLE);
            }
          } else {
            wt[CT_Denom].max = 3600;
          }
          DISP_ZCTChange();

        } else if (row == FAILSAFE) {
          DISP_FailSafe();
        }
        //				else if(row == TIME_SYNC)
        //				{
        //					DISP_TimeSync();
        //				}
        editing = 0;
        DISP_Print_WC(wc, rba);
        DISP_Print_Cursor(row, rba, CURSOR);
        // DISP_Event_Return();
        /* CLICKED AFTER THE LAST WC END */
      }

    }
    // not editing
    //  Find First WC to change
    else if (DISP_Aux_Find_First_WC(&wcNext, row) &&
             (wt[wcNext].ctrlReg & DISP_WC_CR_EDIT) >> 1 &&
             ((rt[row].ctrlReg & DISP_ROW_CR_WP) == 0 ||
              writeProtect == 0)) // exist: return 1, update wc
                                  // not exist: return 0, reset wc to 0xFF;
    {
      if (row == DATE) {
        dediting = 1;
      } else if (row == TIME) {
        tediting = 1;
      }
      wc = wcNext;
      // raise editing flag
      DISP_Aux_Reset_Ref(wt[wc].setValue);
      DISP_Print_Cursor(row, rba, BLANK);
      editing = 1;
      // remove cursor
    } else if (rt[row].ctrlReg & DISP_ROW_CR_BACK) {
      // move to MENU
      DISP_Event_Return();
      if (page == PEVENT) {
        DISP_Change_Page(MENU, CURRENT, LCD_FIRST);
      } else {
        DISP_Change_Page(MENU, row_setup, LCD_FIRST);
      }
      DISP_Print_Cursor(row, rba, CURSOR);
    } else if (row == TEST_RESTORE) {
      DISP_Restore();
      dispTrip = 0;
    } else if (row == TEST_9798) {
      DISP_Test_9798();
    } else if (row == TEST_5758) {
      DISP_Test_5758();
    } else if (row == TEST_0708) {
      DISP_Test_0708();
    } else {
      DISP_Print_Cursor(row, rba, CURSOR);

      //			switch(row)
      //			{
      ////			case MTR_Reset:
      ////
      ////				wt[MTR_Days].setValue = 0;
      ////				wt[MTR_Hours].setValue = 0;
      ////				wt[MTR_CountOfStart].setValue = 0;
      ////				DISP_MTR_Reset();
      ////				DISP_Change_Page(page, MTR, LCD_FIRST);
      ////				DISP_Print_Cursor(row, rba, CURSOR);
      ////			default:
      //			}
    }

    cntPrs = 0;
    return;
  case PRESSED:
    // move to MENU
    if (row == FRESET && wt[FRESET_Confirm].setValue == 1) {
      wt[FRESET_Confirm].setValue = 0;
    }
    if (row == RESTART && wt[RESTART_Confirm].setValue == 1) {
      wt[RESTART_Confirm].setValue = 0;
    }
    if (row == MTR_Reset && wt[MTR_Reset_Confirm].setValue == 1) {
      wt[MTR_Reset_Confirm].setValue = 0;
    }
    if (row == CT) {
      DISP_CTChange();
    }
    if (dispTrip && wt[RST_Mode].setValue == 0) {
      DISP_Write_Release();
      DISP_Restore();
      dispTrip = 0;
      DISP_Event_Return();
      DISP_Change_Page(MENU, CURRENT, LCD_FIRST);
      DISP_Print_Cursor(row, rba, CURSOR);
    } else {
      DISP_Event_Return();
      DISP_Change_Page(MENU, row_setup, LCD_FIRST);
      DISP_Print_Cursor(row, rba, CURSOR);
    }

    dediting = 0;
    tediting = 0;
    editing = 0;
    pChange = 1;
    return;
  case IDLE:
    // move to SHOW
    DISP_Event_Return();
    if (DISP_Aux_Find_First_Row(&rowFirst, SHOW)) {
      row = rowFirst;
    }
    DISP_Change_Page(SHOW, row, LCD_FIRST);
    dediting = 0;
    tediting = 0;
    editing = 0;
    cntRls = 0;
    return;
  default:
    if (isPressed == 0) {
      cntPrs = 0;
    }
    break;
  }
  // Edit WC
  if (editing) {
    //		if(dispTrip)
    //		{
    //			editing = 0;
    //			dediting = 0;
    //			tediting = 0;
    //			DISP_Print_WC(wc, rba);
    //			DISP_Print_Cursor(row, rba, CURSOR);
    //		}
    static uint8_t evenOdd = 0;
    // edit WC
    DISP_Update_WC();
    if (wc == BRIGHTNESS) {
      cLCD_Change_Brightness(wt[wc].setValue);
    }
    if (evenOdd % 4 != 0) {
      DISP_Print_WC(wc, rba);
    } else {
      uint8_t startCol =
          (wt[wc].sttReg & DISP_WC_SR_STCOL) >> DISP_WC_SR_STCOL_Pos;
      uint8_t cols = wt[wc].sttReg & DISP_WC_SR_COLS;
      for (uint8_t i = 0; i < cols; i++) {
        cLCD_Print(" ", rba + startCol + i, 1);
      }
    }
    evenOdd++;
    Row_Enum rowNext;
    if (DISP_Aux_Find_Next_Row(&rowNext, row, (rba == LCD_FIRST) ? 1 : -1) &&
        (rowNext == DATE || rowNext == TIME)) {
      DISP_Print_Row(rowNext, rba ^ ROW_BASE_TOGGLE);
    }
    if (cntRls >= 600) {
      editing = 0;
      DISP_Print_WC(wc, rba);
      DISP_Print_Cursor(row, rba, CURSOR);
      cntRls = 1;
    }
    // cntRls = 0;
  }
  // Navigate
  else {
    DISP_Navigate_Row();
    if (dispTrip) {
      if (cntRls >= 599)
        cntRls = 1;
    }
  }
}

void DISP_Trip() {
  dispTrip = 1;
  editing = 0;
  dediting = 0;
  tediting = 0;
  //	DISP_Write_Protect();

  if (idle) {
    cLCD_Display_Control(BIT_DISPLAY_ON, BIT_CURSOR_OFF, BIT_BLINK_OFF);
    Row_Enum rowFirst;
    if (DISP_Aux_Find_First_Row(&rowFirst, page)) {
      row = rowFirst;
    }
    idle = 0;
    cntIdle = 0;
  }

  // Change Page to EVENT
  row_setup = EVENT;
  rba_setup = LCD_FIRST;
  Row_Enum rowFirst;
  if (DISP_Aux_Find_First_Row(&rowFirst, PEVENT)) {
    row = rowFirst;
  }
  // row = EVT1;
  DISP_Change_Page(PEVENT, row, LCD_FIRST);

  cntRls = 0;
  cntPrs = 0;

  DISP_Print_Row(row, rba);
  DISP_Print_Row(row + 1, rba ^ ROW_BASE_TOGGLE);
  DISP_Print_Cursor(row, rba, CURSOR);
}

void DISP_Write_Protect() {
  writeProtect = 1;
  if (editing && (dispTrip == 0)) {
    editing = 0;
    DISP_Print_WC(wc, rba);
    DISP_Print_Cursor(row, rba, CURSOR);
    DISP_Event_Return();
  }
}

void DISP_Write_Release() { writeProtect = 0; }

void DISP_Print_Screen() {
  Row_Enum rowNext;
  DISP_Print_Row(row, rba);
  if (DISP_Aux_Find_Next_Row(&rowNext, row, 1)) {
    DISP_Print_Row(rowNext, rba ^ ROW_BASE_TOGGLE);
  }
}

void DISP_Print_Scroll(int16_t spd) {
  Row_Enum rowNext;

  if ((spd == 1 && cntRls > 100) || (spd == 2 && cntRls > 20)) {
    if (DISP_Aux_Find_Next_Row(&rowNext, row, 1)) {
      Row_Enum next = rowNext;
      if (DISP_Aux_Find_Next_Row(&rowNext, next, 1)) {
        row = next;
        DISP_Print_Screen();
      } else {
        Row_Enum rowFirst;
        if (DISP_Aux_Find_First_Row(&rowFirst, SHOW)) {
          row = rowFirst;
        }

        DISP_Print_Screen();
      }
    }
    //		if(DISP_Aux_Find_Next_Row(&rowNext, row, 2))
    //		{
    //			row = rowNext;
    //			if(DISP_Aux_Find_Next_Row(&rowNext, row, 1))
    //			{
    //				DISP_Print_Screen();
    //			}
    //			else
    //			{
    //				DISP_Print_Row(row, rba ^ ROW_BASE_TOGGLE);
    //				DISP_Aux_Find_Next_Row(&rowNext, row, -1);
    //				row = rowNext;
    //				DISP_Print_Row(row, rba);
    //			}
    //		}
    //		else
    //		{
    //			Row_Enum rowFirst;
    //			if(DISP_Aux_Find_First_Row(&rowFirst, SHOW))
    //			{
    //				row = rowFirst;
    //			}
    //
    //			DISP_Print_Screen();
    //		}
    cntRls = 0;
  }

  //	switch(spd)
  //	{
  //	case 0:
  //		if(cntRls > 50)
  //		{
  //
  ////			if(DISP_Aux_Find_Next_Row(&rowNext, row, 1))
  ////			{
  ////				Row_Enum rowNextNext;
  ////				if(DISP_Aux_Find_Next_Row(&rowNextNext,
  /// rowNext,1)) /				{ /
  /// row = rowNext; /					DISP_Print_Screen(); /
  ///} /				else /				{ /
  /// Row_Enum rowFirst; /
  /// if(DISP_Aux_Find_First_Row(&rowFirst, SHOW)) /
  ///{ /						row = rowFirst; /
  ///}
  ////
  ////					DISP_Print_Screen();
  ////				}
  ////			}
  //			cntRls = 0;
  //		}
  //		break;
  //	case 1:
  //		if(cntRls > 30)
  //		{
  //			if(DISP_Aux_Find_Next_Row(&rowNext, row, 1))
  //			{
  //				Row_Enum rowNextNext;
  //				if(DISP_Aux_Find_Next_Row(&rowNextNext,
  // rowNext,1))
  //				{
  //					row = rowNext;
  //					DISP_Print_Screen();
  //				}
  //				else
  //				{
  //					Row_Enum rowFirst;
  //					if(DISP_Aux_Find_First_Row(&rowFirst,
  // SHOW))
  //					{
  //						row = rowFirst;
  //					}
  //
  //					DISP_Print_Screen();
  //				}
  //			}
  //			cntRls = 0;
  //		}
  //		break;
  //	case 2:
  //		if(cntRls > 15)
  //		{
  //			if(DISP_Aux_Find_Next_Row(&rowNext, row, 1))
  //			{
  //				Row_Enum rowNextNext;
  //				if(DISP_Aux_Find_Next_Row(&rowNextNext,
  // rowNext,1))
  //				{
  //					row = rowNext;
  //					DISP_Print_Screen();
  //				}
  //				else
  //				{
  //					Row_Enum rowFirst;
  //					if(DISP_Aux_Find_First_Row(&rowFirst,
  // SHOW))
  //					{
  //						row = rowFirst;
  //					}
  //
  //					DISP_Print_Screen();
  //				}
  //			}
  //			cntRls = 0;
  //		}
  //		break;
  //	}
}

void DISP_Navigate_Row() {
  int8_t encDiff = (int8_t)(encCurr - encPrev) / 4;
  if (page == SHOW) {
    if (idle) {
      cLCD_Display_Control(BIT_DISPLAY_ON, BIT_CURSOR_OFF, BIT_BLINK_OFF);
      idle = 0;
      cntIdle = 0;
    } else {
      if (encDiff < 0) {
        Row_Enum rowNext;
        if (DISP_Aux_Find_Next_Row(&rowNext, row, 1)) {
          Row_Enum rowNextNext;
          if (DISP_Aux_Find_Next_Row(&rowNextNext, rowNext, 1)) {
            row = rowNext;
            DISP_Print_Screen();
          }
        }
      } else {
        Row_Enum rowNext;
        if (DISP_Aux_Find_Next_Row(&rowNext, row, -1)) {
          row = rowNext;
          DISP_Print_Screen();
        }
      }
    }
    encPrev = encCurr;
    cntRls = 0;
  } else {
    Row_Enum rowNext;
    if (encDiff) {
      if (DISP_Aux_Find_Next_Row(&rowNext, row, encDiff > 0 ? -1 : 1)) {
        if ((rba == LCD_SECOND && encDiff > 0) ||
            (rba == LCD_FIRST && encDiff < 0)) {
          DISP_Print_Cursor(row, rba, BLANK);
          rba ^= ROW_BASE_TOGGLE;
          DISP_Print_Cursor(rowNext, rba, CURSOR);
        } else {
          DISP_Print_Row(rowNext, rba);
          DISP_Print_Cursor(rowNext, rba, CURSOR);
          DISP_Print_Row(row, rba ^ ROW_BASE_TOGGLE);
        }
        row = rowNext;
      }
      encPrev = encCurr;
      cntRls = 0;
    } else {
      if (rt[row].ctrlReg & DISP_ROW_CR_RT) {
        DISP_Print_Row(row, rba);
      }
      if (DISP_Aux_Find_Next_Row(&rowNext, row, rba == LCD_FIRST ? 1 : -1)) {
        if (rt[rowNext].ctrlReg & DISP_ROW_CR_RT) {
          DISP_Print_Row(rowNext, rba ^ ROW_BASE_TOGGLE);
        }
      }

      static uint8_t blink = 0;
      if (dispTrip) {
        if (blink % 4 != 0) {
          DISP_Print_Cursor(row, rba, CURSOR);
        } else {
          DISP_Print_Cursor(row, rba, BLANK);
        }
      } else {
        DISP_Print_Cursor(row, rba, CURSOR);
      }
      blink++;
    }
  }
}

void DISP_Change_Page(Page_Enum p, Row_Enum r, ROW_BASE_ADDRESS rb) {
  page = p;
  row = r;
  rba = rb;

  DISP_Print_Row(row, rba);
  Row_Enum rowNext;
  DISP_Aux_Find_Next_Row(&rowNext, row, rba == LCD_FIRST ? 1 : -1);
  DISP_Print_Row(rowNext, rba ^ ROW_BASE_TOGGLE);
}

void DISP_Print_Row(Row_Enum r, ROW_BASE_ADDRESS rb) {

  WC_Enum wcTemp;
  uint8_t startCol = 16;
  if (DISP_Aux_Find_First_WC(&wcTemp, r)) {
    do {
      DISP_Print_WC(wcTemp, rb);
      startCol = (wt[wcTemp].sttReg & DISP_WC_SR_STCOL) >> DISP_WC_SR_STCOL_Pos;
      //			cols = wt[wcTemp].sttReg & DISP_WC_SR_COLS;0
    } while (DISP_Aux_Find_Next_WC(&wcTemp, wcTemp));
  }
  if (wt[wcTemp].setValue == wt[wcTemp].min &&
      wt[wcTemp].ctrlReg & DISP_WC_CR_OFF) {
    cLCD_Print(rt[r].text, rb, startCol);
  } else {
    cLCD_Print(rt[r].text, rb, DISP_NBR_OF_COLS);
  }
}

void DISP_Update_WC() {
  int32_t tempDiff = (int32_t)(encCurr - encPrev) / 4;
  if (tempDiff == 0) {
    return;
  }
  int32_t encDiff = (int32_t)(encCurr - encRef) / 4;
  uint8_t fast = (abs(tempDiff)) > 2 ? 1 : 0;
  int16_t valNext = valRef;
  int16_t max, min;
  max = DISP_Aux_WC_Get_Max();
  min = wt[wc].min;
  uint8_t cols = wt[wc].sttReg & DISP_WC_SR_COLS;

  for (uint16_t i = 0; i < abs(encDiff); i++) {
    if (valNext + wt[wc].inc * (encDiff / abs(encDiff)) > max) {
      valNext = max;
      break;
    } else if (valNext + wt[wc].inc * (encDiff / abs(encDiff)) < min) {
      valNext = min;
      break;
    }
    if (wt[wc].ctrlReg & DISP_WC_CR_MULT || row == ALR_AI0 || row == ALR_AI1) {
      if (fast && wt[wc].max > 100 && wt[wc].inc < 100) {
        if (abs(tempDiff) > 6) {
          valNext += wt[wc].inc * (encDiff / abs(encDiff)) * 40;
        } else {
          valNext += wt[wc].inc * (encDiff / abs(encDiff)) * 3;
        }
      } else {
        valNext += wt[wc].inc * (encDiff / abs(encDiff));
      }
    } else if (valNext < 1000) {
      if (fast && valNext + wt[wc].inc * (encDiff / abs(encDiff)) * 4 < 1000 &&
          wt[wc].inc < 100) {
        valNext += wt[wc].inc * (encDiff / abs(encDiff)) * 3;
      } else {
        valNext += wt[wc].inc * (encDiff / abs(encDiff));
      }
    } else if (valNext == 1000 && cols < 4) {
      if (encDiff > 0) {
        valNext += wt[wc].inc * 10;
      } else {
        valNext -= wt[wc].inc;
      }
    } else if (valNext < 10000 && valNext > 1000 && cols < 4) {
      if (fast && valNext + wt[wc].inc * (encDiff / abs(encDiff)) * 4 > 1000 &&
          wt[wc].inc < 100) {
        valNext += wt[wc].inc * 10 * (encDiff / abs(encDiff)) * 3;
      } else {
        valNext += wt[wc].inc * 10 * (encDiff / abs(encDiff));
      }
    } else if (valNext < 10000 && valNext >= 1000 && cols >= 4) {
      if (fast && valNext + wt[wc].inc * (encDiff / abs(encDiff)) * 4 < 10000) {
        valNext += wt[wc].inc * (encDiff / abs(encDiff)) * 3;
      } else {
        valNext += wt[wc].inc * (encDiff / abs(encDiff));
      }
    } else if (valNext == 10000 && cols < 5) {
      if (encDiff > 0) {
        valNext += wt[wc].inc * 10;
      } else {
        valNext -= wt[wc].inc;
      }
    } else if (valNext > 10000 &&
               (cols < 5 || wc == ALR_PT100Over || wc == ALR_PT100Under ||
                wc == ALR_TempOver || wc == ALR_TempUnder)) {
      if (fast && valNext + wt[wc].inc * (encDiff / abs(encDiff)) * 4 > 10000 &&
          wt[wc].inc < 100) {
        valNext += wt[wc].inc * 10 * (encDiff / abs(encDiff)) * 3;
      } else {
        valNext += wt[wc].inc * 10 * (encDiff / abs(encDiff));
      }
    } else if (valNext >= 10000 && cols >= 5) {
      if (fast) {
        valNext += wt[wc].inc * (encDiff / abs(encDiff)) * 3;
      } else {
        valNext += wt[wc].inc * (encDiff / abs(encDiff));
      }
    }
  }

  if (valNext > min && valNext < max) {
    if (wt[wc].setValue == min && wt[wc].ctrlReg & DISP_WC_CR_OFF) {
      wt[wc].setValue = valNext;
      DISP_Print_Row(row, rba);
    } else {
      wt[wc].setValue = valNext;
    }
    if (fast) {
      DISP_Aux_Reset_Ref(wt[wc].setValue);
    }
  } else if (valNext == min) {
    wt[wc].setValue = valNext;
    if (wt[wc].ctrlReg & DISP_WC_CR_OFF) {
      DISP_Print_Row(row, rba);
    }
    DISP_Aux_Reset_Ref(min);
  } else if (valNext == max) {
    if (wt[wc].setValue == min && wt[wc].ctrlReg & DISP_WC_CR_OFF) {
      wt[wc].setValue = valNext;
      DISP_Print_Row(row, rba);
    }
    wt[wc].setValue = valNext;
    DISP_Aux_Reset_Ref(max);
  }

  for (uint8_t i = 0; i < NBR_OF_ELEMS(rrt); i++) {
    if (rrt[i].rid == wc) {
      Row_Enum rowNext;
      if (rba == LCD_FIRST) {
        if (DISP_Aux_Find_Next_Row(&rowNext, row, 1)) {
          DISP_Print_Row(rowNext, rba ^ ROW_BASE_TOGGLE);
        }
      } else {
        if (DISP_Aux_Find_Next_Row(&rowNext, row, -1)) {
          DISP_Print_Row(rowNext, rba ^ ROW_BASE_TOGGLE);
        }
      }
      break;
    }
  }

  encPrev = encCurr;
  cntRls = 0;
}

void DISP_Print_WC(WC_Enum w, ROW_BASE_ADDRESS rb) {
  uint8_t startCol = (wt[w].sttReg & DISP_WC_SR_STCOL) >> DISP_WC_SR_STCOL_Pos;
  uint8_t cols = wt[w].sttReg & DISP_WC_SR_COLS;

  if (wt[w].ctrlReg & DISP_WC_CR_HIDR) {
    for (uint8_t rel = 0; rel < NBR_OF_ELEMS(wrt); rel++) {
      if (wrt[rel].id == w) {
        if (wt[wrt[rel].rid].setValue == 0) {
          char temp[16] = "";
          cLCD_Print(temp, rb + startCol, cols + 1);
          return;
        }
        break;
      }
    }
  }

  if (wt[w].ctrlReg & DISP_WC_CR_TEXT) {
    for (uint8_t i = 0; i < NBR_OF_ELEMS(wtt); i++) {
      if (wtt[i].id == w) {
        if (wtt[i].val == wt[w].setValue) {
          // Print Text WC
          if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
            uint8_t len = strlen(wtt[i].text);
            for (uint8_t a = 0; a < cols - len; a++) {
              cLCD_Print(" ", rb + startCol + a, 1);
            }
            cLCD_Print(wtt[i].text, rb + startCol + cols - len, len);
          } else {
            cLCD_Print(wtt[i].text, rb + startCol, cols);
          }
          if ((w == RST_Mode && wt[RST_Mode].setValue == wt[RST_Mode].min) ||
              (w == EF_InEx && wt[EF_InEx].setValue == wt[EF_InEx].min)) {
            for (uint8_t a = 0; a < COLS - startCol - cols; a++) {
              cLCD_Print(" ", rb + startCol + cols + a, 1);
            }
          }
          return;
        }
      }
    }
  }

  if (wt[w].ctrlReg & DISP_WC_CR_OFF) {
    if (wt[w].setValue == wt[w].min) {
      char temp[16] = "                ";
      cLCD_Print(temp, rb + startCol + 3, COLS - startCol - 3);
      if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
        for (uint8_t a = 0; a < cols - 3; a++) {
          cLCD_Print(" ", rb + startCol + a, 1);
        }
        if (w != RST_Mode && w != EF_InEx) {
          cLCD_Print("OFF", rb + startCol + cols - 3, 3);

        } else if (w == RST_Mode) {
          cLCD_Print("BTN", rb + startCol + cols - 3, 3);
        } else if (w == EF_InEx) {
          cLCD_Print("INT", rb + startCol + cols - 3, 3);
        }

      } else {
        if (w != RST_Mode && w != EF_InEx) {
          cLCD_Print("OFF", rb + startCol + cols - 3, 3);
        } else if (w == RST_Mode) {
          cLCD_Print("BTN", rb + startCol + cols - 3, 3);
        } else if (w == EF_InEx) {
          cLCD_Print("INT", rb + startCol + cols - 3, 3);
        }
      }
      return;
    }
  }

  char insert[10] = "";
  //	DISP_Aux_WC_Get_Value_String(w, insert, wt[w].setValue, cols);
  DISP_ConvertWcToString(&wt[w], insert);

  cLCD_Print(insert, rb + startCol, cols);
}

void DISP_Print_Cursor(Row_Enum r, ROW_BASE_ADDRESS rb, Cursor_Enum c) {
  uint8_t rowLevel =
      (rt[r].ctrlReg & DISP_ROW_CR_LEVEL) >> DISP_ROW_CR_LEVEL_Pos;
  if (c == CURSOR) {
    cLCD_Print_Cursor(rb | rowLevel);
  } else {
    cLCD_Print(" ", rb | rowLevel, 1);
  }
}

void DISP_Button_Input_Handler() {
  if (isPressed) {
    cntPrs++;
    cntRls = 0;
  } else {
    cntRls++;
  }
}

__weak void DISP_Factory_Reset();

__weak void DISP_Restore();

__weak void DISP_MTR_Reset();

__weak void DISP_Event_Return();

__weak void DISP_Test_9798();

__weak void DISP_Test_5758();

__weak void DISP_Test_0708();

//__weak void DISP_Update_RTC();

__weak void DISP_Modbus();

__weak void DISP_RTU_BaudRate();

__weak void DISP_TimeSync();

__weak void DISP_Restart();

__weak void DISP_CTChange();

__weak void DISP_IPChange();

__weak void DISP_ZCTChange();

__weak void DISP_FailSafe();

void DISP_Display_Restore() {
  DISP_Write_Release();
  dispTrip = 0;
  DISP_Event_Return();
  DISP_Change_Page(MENU, CURRENT, LCD_FIRST);
  DISP_Print_Cursor(row, rba, CURSOR);
}

int8_t DISP_Aux_Find_First_Row(Row_Enum *ret, Page_Enum p) {
  for (uint8_t i = 0; i < NBR_OF_ELEMS(rt); i++) {
    if (rt[i].page == p) {
      if (rt[i].ctrlReg & DISP_ROW_CR_RELATED) {
        // check related wc value
        for (uint8_t rel = 0; rel < NBR_OF_ELEMS(rrt); rel++) {
          if (rrt[rel].id == i && rrt[rel].rval == wt[rrt[rel].rid].setValue) {
            *ret = i;
            return 1;
          }
        }
      } else {
        *ret = i;
        return 1;
      }
    }
  }
  return 0;
}

int8_t DISP_Aux_Find_Next_Row(Row_Enum *ret, Row_Enum r, uint8_t diff) {
  for (uint8_t next = r + diff; next < NBR_OF_ELEMS(rt) && next >= 0;
       next += diff) {
    if (rt[next].page == rt[r].page) {
      // check if the next row is related
      if (rt[next].ctrlReg & DISP_ROW_CR_RELATED) {
        // check related wc value
        for (uint8_t rel = 0; rel < NBR_OF_ELEMS(rrt); rel++) {
          if (rrt[rel].id == next &&
              rrt[rel].rval == wt[rrt[rel].rid].setValue) {
            *ret = next;
            return 1;
          }
        }
      } else {
        *ret = next;
        return 1;
      }
    }
  }
  return 0;
}

int8_t DISP_Aux_Find_First_WC(WC_Enum *wret, Row_Enum r) {
  for (uint8_t i = 0; i < NBR_OF_ELEMS(wt); i++) {
    if (wt[i].pid == r) {
      *wret = i;
      return 1;
    }
  }
  return 0;
}

int8_t DISP_Aux_Find_Next_WC(WC_Enum *wret, WC_Enum w) {
  for (uint8_t next = w + 1; next < NBR_OF_ELEMS(wt); next++) {
    if (wt[next].pid == wt[w].pid) {
      // check if the next wc is hide-related
      if (wt[next].ctrlReg & DISP_WC_CR_HIDR) {
        // check related wc value
        for (uint8_t rel = 0; rel < NBR_OF_ELEMS(wrt); rel++) {
          if (wrt[rel].id == next &&
              wt[wrt[rel].rid].setValue != wt[wrt[rel].rid].min) {
            *wret = next;
            return 1;
          }
        }
      } else {
        *wret = next;
        return 1;
      }
    }
  }
  // if it doesn't return, w was the last child.
  return 0;
}

int8_t DISP_Aux_Find_Page(Page_Enum *ret, Row_Enum r) {
  for (uint8_t i = 0; i < NBR_OF_ELEMS(mrt); i++) {
    if (mrt[i].row == r) {
      *ret = mrt[i].page;
      return 1;
    }
  }
  return 0;
}

// void DISP_Aux_WC_Get_Value_String(WC_Enum w, char *i, int16_t v, uint8_t c)
//{
//	char result[10] = "";
//
//	uint8_t mult = wt[w].ctrlReg & DISP_WC_CR_MULT;
//	uint8_t left = wt[w].ctrlReg & DISP_WC_CR_ALIGN;
//	uint8_t zero = wt[w].ctrlReg & DISP_WC_CR_ZERO;
//
//
//	float tempV;
//     if(mult)
//     {
//         tempV = v;
//         sprintf(result, "%d", (int16_t)tempV);
//     }
//     else
//     {
//         tempV = (float) v / 100;
//         sprintf(result, "%.2f", tempV);
//     }
//
//
//     result[c] = '\0';
//     if(left == 0)
//     {
//         char temp[10] = "";
//         sprintf(temp, "%*s", c, result);
//         memcpy(result, temp, c);
//         if(zero)
//         {
//             uint8_t a = 0;
//             while(result[a] == ' ')
//             {
//                 result[a] = '0';
//                 a++;
//             }
//         }
//     }
//
//
//     if(mult == 0)
//     {
//         switch(c)
//         {
//             case 2:
//                 if(v > 100)
//                 {
//                     result[c - 1] = '\0';
//                 }
//                 break;
//             case 3:
//                 if((v >= 1000 && v < 10000) || v <= -100)
//                 {
//                     result[c - 1] = '\0';
//                 }
//                 break;
//             case 4:
//                 if(v >= 10000 || v <= -1000)
//                 {
//                     result[c - 1] = '\0';
//                 }
//                 if((v >= 100 || v < 1000)&& wt[w].inc != 10)
//                 {
//                 	result[c - 1] = '\0';
//                 }
//                 break;
//             case 5:
//                 if(v <= -10000)
//                 {
//                     result[c - 1] = '\0';
//                 }
//                 break;
//             default:
//                 break;
//         }
//         char temp[10] = "";
//         sprintf(temp, "%*s", c, result);
//         memcpy(result, temp, c);
//     }
//     sprintf(i, "%s", result);
//     while(strlen(result) < c)
//     {
//     	strcat(i, " ");
//     }
// }

void DISP_ConvertWcToString(WC_TypeDef *wc, char *str) {
  //	uint8_t startCol = (wc->sttReg & DISP_WC_SR_STCOL) >>
  // DISP_WC_SR_STCOL_Pos;
  uint8_t cols, x100, lenInteger = 1;
  int16_t value, temp;
  int8_t strIndex = 0, signBit = 0, lenDecimal = 0;
  uint8_t updateNo;

  if (wc->setValue < 0) {
    signBit = 1;
  }
  value = (int16_t)abs((int)wc->setValue);

  cols = (wc->sttReg & DISP_WC_SR_COLS) - signBit;

  for (uint8_t i = 0; i < cols; i++) {
    str[i] = ' ';
  }

  if (wc->ctrlReg & DISP_WC_CR_MULT) {
    x100 = 1;
  } else {
    x100 = 100;
  }

  temp = value / x100 / 10;
  while (temp) {
    lenInteger++;
    temp /= 10;
  }

  if (x100 == 100) {
    lenDecimal = cols - lenInteger - 1;
    if (lenDecimal > 2) {
      lenDecimal = 2;
    }
  } else {
    lenDecimal = -1;
  }

  if (wc->ctrlReg & DISP_WC_CR_ALIGN) {
    strIndex = lenInteger + signBit + lenDecimal + 1 - 1;
  } else {
    strIndex = cols + signBit - 1;
  }

  if (lenDecimal > 0) {
    temp = value % 100;
    for (uint8_t i = 0; i < 2; i++) {
      str[strIndex] = 0x30 + temp % 10;
      temp /= 10;
      if (i > 2 - lenDecimal - 1) // Exception
      {
        strIndex--;
      }
    }
    str[strIndex--] = '.';
  }

  if (cols < lenInteger) {
    for (uint8_t i = 0; i < cols; i++) {
      str[i] = '9';
    }
  } else {
    if (wc->ctrlReg & DISP_WC_CR_ZERO) {
      updateNo = cols - signBit;
    } else {
      updateNo = lenInteger;
    }
    temp = value / x100;
    for (uint8_t i = 0; i < updateNo; i++) {
      str[strIndex--] = 0x30 + temp % 10;
      temp /= 10;
    }

    //		temp = value / x100;
    //		for(uint8_t i = 0; i < lenInteger; i++)
    //		{
    //			str[strIndex--] = 0x30 + temp % 10;
    //			temp /= 10;
    //		}
  }

  if (wc->setValue < 0) {
    str[strIndex--] = '-';
  }
}

void DISP_Aux_WC_Get_Value_String(WC_Enum w, char *i, int16_t v, uint8_t c) {
  char temp[10] = "";
  int16_t overDp, underDp;
  if (wt[w].ctrlReg & DISP_WC_CR_MULT) {
    overDp = v;
  } else {
    overDp = v / DISP_WC_MULTIPLIER;
    underDp = abs(v % DISP_WC_MULTIPLIER);
  }
  uint8_t order = 0;
  int16_t tempOrder = overDp;
  while (tempOrder / 10) {
    order++;
    tempOrder /= 10;
  }

  if (v < 0) // c = 5
  {
    if (wt[w].ctrlReg & DISP_WC_CR_MULT) {
      if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
        for (uint8_t a = 0; a < c - order - 2; a++) {
          strcat(i, " ");
        }
        strcat(i, itoa(v, temp, 10));
      } else {
        strcat(i, itoa(v, temp, 10));
        while (c - order > 2) {
          strcat(i, " ");
          order++;
        }
      }
    } else {
      if (v > -10000) {
        if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
          for (uint8_t a = 0; a < c - order - 4; a++) {
            strcat(i, " ");
          }
        }
        if (overDp == 0) {
          strcat(i, "-0.");
        } else {
          strcat(i, itoa(overDp, temp, 10));
          strcat(i, ".");
        }
        strcat(i, itoa(underDp / 10, temp, 10));
        if (wt[w].ctrlReg & DISP_WC_CR_ALIGN) {
          for (uint8_t a = 0; a < c - order - 4; a++) {
            strcat(i, " ");
          }
        }
      } else {
        if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
          for (uint8_t a = 0; a < c - order - 2; a++) {
            strcat(i, " ");
          }
          strcat(i, itoa(v, temp, 10));
        } else {
          strcat(i, itoa(v, temp, 10));
          while (c - order > 2) {
            strcat(i, " ");
            order++;
          }
        }
      }
    }
  } else {
    if (wt[w].ctrlReg & DISP_WC_CR_MULT) {
      overDp = v;
      uint8_t order = 0;
      while (overDp / 10) {
        order++;
        overDp /= 10;
      }
      if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
        if (v < 0) {
          for (uint8_t a = 0; a < c - order - 2; a++) {
            strcat(i, " ");
          }
        } else {
          if (wt[w].ctrlReg & DISP_WC_CR_ZERO) {
            for (uint8_t a = 0; a < c - order - 1; a++) {
              strcat(i, "0");
            }
          } else {
            for (uint8_t a = 0; a < c - order - 1; a++) {
              strcat(i, " ");
            }
          }
        }
        strcat(i, itoa(v, temp, 10));
      } else {
        strcat(i, itoa(v, temp, 10));
        while (c - order > 2) {
          strcat(i, " ");
          order++;
        }
      }
    } else {
      if (v < 1000) {
        if (c < 3) {
          if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
            for (uint8_t a = 0; a < c - 1; a++) {
              strcat(i, " ");
            }
          }
          strcat(i, itoa(overDp, temp, 10));
        } else {
          if (underDp % 10) {
            if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
              for (uint8_t a = 0; a < c - 4; a++) {
                strcat(i, " ");
              }
            }
            strcat(i, itoa(overDp, temp, 10));
            if ((wt[w].ctrlReg & DISP_WC_CR_MULT) == 0) {
              strcat(i, ".");
              strcat(i, itoa(underDp / 10, temp, 10));
              strcat(i, itoa(underDp % 10, temp, 10));
            }
          } else {
            if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
              for (uint8_t a = 0; a < c - 3; a++) {
                strcat(i, " ");
              }
            }
            strcat(i, itoa(overDp, temp, 10));
            if ((wt[w].ctrlReg & DISP_WC_CR_MULT) == 0) {
              strcat(i, ".");
              strcat(i, itoa(underDp / 10, temp, 10));
            }
          }
        }
      } else if (v < 10000) {
        if (c < 4) {
          if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
            for (uint8_t a = 0; a < c - 2; a++) {
              strcat(i, " ");
            }
          }
          strcat(i, itoa(overDp, temp, 10));
        } else {
          if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
            for (uint8_t a = 0; a < c - 4; a++) {
              strcat(i, " ");
            }
          }
          strcat(i, itoa(overDp, temp, 10));
          if ((wt[w].ctrlReg & DISP_WC_CR_MULT) == 0) {
            strcat(i, ".");
            strcat(i, itoa(underDp / 10, temp, 10));
          }
        }
      } else {
        if ((wt[w].ctrlReg & DISP_WC_CR_ALIGN) == 0) {
          for (uint8_t a = 0; a < c - 3; a++) {
            strcat(i, " ");
          }
        }
        strcat(i, itoa(overDp, temp, 10));
      }
    }
  }
}

int16_t DISP_Aux_WC_Get_Max() {
  if (wt[wc].ctrlReg & DISP_WC_CR_MAXR) {
    for (uint8_t rel = 0; rel < NBR_OF_ELEMS(wrt); rel++) {
      if (wrt[rel].id == wc) {
        return wt[wrt[rel].rid].setValue;
      }
    }
  } else {
    return wt[wc].max;
  }
  return wt[wc].max;
}

void DISP_Aux_Reset_Ref(int16_t v) {
  encRef = encCurr;
  valRef = v;
}

void DISP_Aux_Btn_Classify() {
  if (cntPrs) {
    if (cntRls) {
      //  button clicked
      if (cntPrs <= 6) {
        btn = CLICKED;
        return;
      }

    } else {
      // button pressed > 3s
      if (cntPrs > 6) {
        btn = PRESSED;
        return;
      }
    }
  } else {
    // button released > 20s
    if (cntRls > 600 && editing == 0) {
      btn = IDLE;
      return;
    }
  }
  btn = DEFAULT;
}
