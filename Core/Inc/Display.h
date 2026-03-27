/*
 * Display_new.h
 *
 *  Version : 1.0
 *
 *  Created on: Apr 23, 2020
 *      Author: Yoon-whoi Kim
 */

#ifndef HANSL_DISPLAY_NEW_H_
#define HANSL_DISPLAY_NEW_H_

#include "cLCD.h"
#include "main.h"
#include "math.h"
#include "stdio.h"
#include "stdlib.h"
#include "stm32f746xx.h"
#include "string.h"

/* Type Definitions */
typedef enum Page_Enum {
  SHOW = 0,
  MENU,
  PASSWORD,
  PCURRENT,
  PVOLTAGE,
  PPOWER,
  PHARMONIC,
  PDISPLAY,
  PCONFIG,
  PINFO,
  PEVENT,
  PTEST,
} Page_Enum;

typedef enum Row_Enum {
  I1,
  I2,
  V1,
  V2,
  V3,
  UB,
  P1,
  P2,
  P3,
  H1,
  H2,
  H3,
  H4,
  H5,
  H6,
  H7,
  H8,
  H9,
  H11,
  H12,
  H13,
  H14,
  TEMP,
  PT100,
  AI4201,
  AI4202,
  LOAD1,
  LOAD2,
  MTR_LIFE,
  MTR_CNT,
  LOGIC_IN,
  LOGIC_OUT,
  CURRENT,
  VOLTAGE,
  POWER,
  HARMONIC,
  DISPLAY,
  CONFIG,
  INFO,
  EVENT,
  TEST,
  RESTORE,
  BACK,
  REV,
  THRES,
  DELAY,
  OC,
  DEF,
  INV,

  UC,
  ISHORT,
  PL,
  UNB,
  STALL,
  JAM,
  EF_Current,
  EF,
  CT,
  I_BACK,
  V,
  VREV,
  OV,
  UV,
  VPL,
  VUNB,
  OF,
  PT,
  PT_2nd,
  V_BACK,
  P,
  OP,
  UP,
  HPF,
  LPF,
  P_BACK,
  HF,
  HTARGET,
  HTARGET_V,
  HARMONIC_BACK,
  SHOWI,
  SHOWV,
  SHOWP,
  SHOWP_Wh,
  SHOWH,
  SHOWT,
  SHOW420,
  SHOWL,
  SHOWM,
  SHOWLGC,
  SHOWSPEED,
  SCRSAVE,
  DISP_BRIGHT,
  SHOW_BACK,
  PHASES,
  ALR,
  ALR_OC,
  ALR_TEMP,
  ALR_HUMID,
  ALR_PT100,
  ALR_AI0,
  ALR_AI1,
  ALR_HARMONIC,
  ALR_MOTOR,
  ALR_MODE,
  DATE,
  TIME,

  CURLOOP_AO,
  MODBUS,
  IP,
  SUB,
  GATEWAY,
  ADDR_RTU,
  RSTCONFIG,
  ETC,
  YD,
  FAILSAFE,
  CURRENTLOOP,
  SECURITY,
  REMOTE,
  PWCONFIG,
  PIN,
  MTR_Reset,
  FRESET,
  RESTART,
  CONFIG_BACK,
  MODELID,

  RUN,
  VER,
  RELEASE,
  WEBSITE,
  MAC_ADDRESS,
  MAC_ADDR,
  SERIAL_NUMBER,
  INFO_BACK,
  EVT1,
  EVT1_MOMENT,
  EVT2,
  EVT2_MOMENT,
  EVT3,
  EVT3_MOMENT,
  EVT_BACK,
  PW,
  PASS_BACK,
  TEST_9798,
  TEST_5758,
  TEST_0708,
  TEST_RESTORE,
  TEST_BACK,
} Row_Enum;

typedef enum WC_Enum {
  IR,
  IS,
  IT,
  IZ,
  V_L12,
  V_L23,
  V_L31,
  V_un,
  P_Active,
  P_Appearance,
  PF_KWh,
  P_Hours_KWh,
  PF,
  P_Hours,
  F1,
  F3,
  F5,
  F7,
  F9,
  F11,
  F13,
  F15,
  F17,
  F19,
  F21,
  F23,
  F25,
  F27,
  F29,
  F31,
  F33,
  F35,
  F37,
  F39,
  F41,
  F43,
  F45,
  F47,
  F49,
  F51,
  TEMP_Temperature,
  TEMP_Humidity,
  TEMP_PT100,
  AI0,
  AI1,
  LOAD_I,
  LOAD_Z,
  LOAD_V,
  LOAD_P,
  MTR_LIFE_Days,
  MTR_LIFE_Hrs,
  MTR_CNT_Starts,
  LOGIC_IN1,
  LOGIC_IN2,
  LOGIC_OUT1,
  LOGIC_OUT2,
  REV_OnOff,
  THRES_Threshold,
  DELAY_Duration,
  OC_Type,
  DEF_Threshold,
  DEF_Duration,
  INV_Threshold,
  INV_Class,

  UC_Threshold,
  UC_Duration,
  SHORT_Threshold,
  SHORT_Duration,
  PL_OnOff,
  PL_Duration,
  UNB_Threshold,
  UNB_Duration,
  STALL_Threshold,
  STALL_Duration,
  JAM_Threshold,
  JAM_Duration,
  EF_Threshold,
  EF_Duration,
  EF_InEx,
  EF_CT_Numer,
  EF_CT_Denom,
  CT_Numer,
  CT_Denom,
  V_Rated,
  VREV_OnOff,
  OV_Threshold,
  OV_Duration,
  UV_Threshold,
  UV_Duration,
  VPL_Threshold,
  VPL_Duration,
  VUNB_Threshold,
  VUNB_Duration,
  OF_Frequency,
  OF_Freq_Duration,
  PT_OnOff,
  PT_2nd_Numer,
  PT_2nd_Denom,
  P_Rated,
  OP_Threshold,
  OP_Duration,
  UP_Threshold,
  UP_Duration,
  HPF_Threshold,
  HPF_Duration,
  LPF_Threshold,
  LPF_Duration,
  HF_Rated,
  HTARGET_Channel,
  HTARGET_V_Channel,
  SHOWI_OnOff,
  SHOWV_OnOff,
  SHOWP_OnOff,
  SHOWP_MWh_KWh,
  SHOWH_OnOff,
  SHOWT_OnOff,
  SHOW420_OnOff,
  SHOWL_OnOff,
  SHOWM_OnOff,
  SHOWLGC_OnOff,
  SHOWSPEED_NorFast,
  SCRSAVE_OnOff,
  BRIGHTNESS,
  PHASES_Nbr,
  ALR_OnOff,
  ALR_OverCurrent,
  ALR_TempOver,
  ALR_TempUnder,
  ALR_HumidOver,
  ALR_HumidUnder,
  ALR_PT100Over,
  ALR_PT100Under,
  ALR_CurrentLoop0Over,

  ALR_CurrentLoop1Over,

  ALR_HarmonicTarget,
  ALR_HarmonicOrder,
  ALR_HarmonicPercentage,
  ALR_MotorDays,
  ALR_MotorCountOfRun,
  ALR_ModeNorInvPul,
  DATE_YYYY,
  DATE_MM,
  DATE_DD,
  TIME_HH,
  TIME_MM,
  TIME_SS,

  CURLOOP_AO_Target,
  MODBUS_TCPRTU,
  IP_1,
  IP_2,
  IP_3,
  IP_4,
  SUB_1,
  SUB_2,
  SUB_3,
  SUB_4,
  GATEWAY_1,
  GATEWAY_2,
  GATEWAY_3,
  GATEWAY_4,
  RTU_Id,
  RTU_Speed,
  RST_Mode,
  RST_Duration,
  YD_OnOff,
  FAILSAFE_OnOff,
  CURRENTLOOP_Range,
  REMOTE_OnOff,
  PWCONFIG_OnOff,
  PIN_1,
  PIN_2,
  PIN_3,
  PIN_4,
  MTR_Reset_Confirm,
  FRESET_Confirm,
  RESTART_Confirm,

  RUN_Days,
  RUN_Hours,
  EVT1_TYPE,
  EVT1_INT,
  EVT1_FRACTION,
  EVT1_HH,
  EVT1_MM,
  EVT1_SS,
  EVT1_YYYY,
  EVT1_MN,
  EVT1_DD,
  EVT2_TYPE,
  EVT2_INT,
  EVT2_FRACTION,
  EVT2_HH,
  EVT2_MM,
  EVT2_SS,
  EVT2_YYYY,
  EVT2_MN,
  EVT2_DD,
  EVT3_TYPE,
  EVT3_INT,
  EVT3_FRACTION,
  EVT3_HH,
  EVT3_MM,
  EVT3_SS,
  EVT3_YYYY,
  EVT3_MN,
  EVT3_DD,
  PW1,
  PW2,
  PW3,
  PW4,

} WC_Enum;

typedef enum Cursor_Enum { CURSOR, BLANK } Cursor_Enum;

typedef enum Btn_Enum {
  CLICKED,
  PRESSED,
  HOME,
  RELEASED,
  IDLE,
  DEFAULT,
} Btn_Enum;

typedef struct Row_TypeDef {
  Page_Enum page;
  char text[16];
  uint8_t ctrlReg;
} Row_TypeDef;

typedef struct WC_TypeDef {
  Row_Enum pid;
  uint16_t midx;
  int16_t defaultValue;
  int16_t min;
  int16_t max;
  int16_t inc;
  int16_t setValue;
  uint8_t ctrlReg;
  uint8_t sttReg;
} WC_TypeDef;

typedef struct WC_Text_TypeDef {
  WC_Enum id;
  int8_t val;
  char text[13];
} WC_Text_TypeDef;

typedef struct Rel_TypeDef {
  uint8_t id;
  WC_Enum rid;
  uint8_t rval;
} Rel_TypeDef;

typedef struct Menu_Rel_TypeDef {
  Row_Enum row;
  Page_Enum page;
} Menu_Rel_TypeDef;

#define ROW_BASE_TOGGLE 0x40

#define DISP_ROW_CR_WP_Pos (4U)
#define DISP_ROW_CR_WP_Msk (0x1U << DISP_ROW_CR_WP_Pos)
#define DISP_ROW_CR_WP DISP_ROW_CR_WP_Msk
#define DISP_ROW_CR_BACK_Pos (3U)
#define DISP_ROW_CR_BACK_Msk (0x1U << DISP_ROW_CR_BACK_Pos)
#define DISP_ROW_CR_BACK DISP_ROW_CR_BACK_Msk
#define DISP_ROW_CR_LEVEL_Pos (2U)
#define DISP_ROW_CR_LEVEL_Msk (0x1U << DISP_ROW_CR_LEVEL_Pos)
#define DISP_ROW_CR_LEVEL DISP_ROW_CR_LEVEL_Msk
#define DISP_ROW_CR_RT_Pos (1U)
#define DISP_ROW_CR_RT_Msk (0x1U << DISP_ROW_CR_RT_Pos)
#define DISP_ROW_CR_RT DISP_ROW_CR_RT_Msk
#define DISP_ROW_CR_RELATED_Pos (0U)
#define DISP_ROW_CR_RELATED_Msk (0x1U << DISP_ROW_CR_RELATED_Pos)
#define DISP_ROW_CR_RELATED DISP_ROW_CR_RELATED_Msk

#define DISP_WC_CR_OFF_Pos (7U)
#define DISP_WC_CR_OFF_Msk (0x1U << DISP_WC_CR_OFF_Pos)
#define DISP_WC_CR_OFF DISP_WC_CR_OFF_Msk
#define DISP_WC_CR_TEXT_Pos (6U)
#define DISP_WC_CR_TEXT_Msk (0x1U << DISP_WC_CR_TEXT_Pos)
#define DISP_WC_CR_TEXT DISP_WC_CR_TEXT_Msk
#define DISP_WC_CR_MULT_Pos (5U)
#define DISP_WC_CR_MULT_Msk (0x1U << DISP_WC_CR_MULT_Pos)
#define DISP_WC_CR_MULT DISP_WC_CR_MULT_Msk
#define DISP_WC_CR_MAXR_Pos (4U)
#define DISP_WC_CR_MAXR_Msk (0x1U << DISP_WC_CR_MAXR_Pos)
#define DISP_WC_CR_MAXR DISP_WC_CR_MAXR_Msk
#define DISP_WC_CR_ZERO_Pos (3U)
#define DISP_WC_CR_ZERO_Msk (0x1U << DISP_WC_CR_ZERO_Pos)
#define DISP_WC_CR_ZERO DISP_WC_CR_ZERO_Msk
#define DISP_WC_CR_ALIGN_Pos (2U)
#define DISP_WC_CR_ALIGN_Msk (0x1U << DISP_WC_CR_ALIGN_Pos)
#define DISP_WC_CR_ALIGN DISP_WC_CR_ALIGN_Msk
#define DISP_WC_CR_EDIT_Pos (1U)
#define DISP_WC_CR_EDIT_Msk (0x1U << DISP_WC_CR_EDIT_Pos)
#define DISP_WC_CR_EDIT DISP_WC_CR_EDIT_Msk
#define DISP_WC_CR_HIDR_Pos (0U)
#define DISP_WC_CR_HIDR_Msk (0x1U << DISP_WC_CR_HIDR_Pos)
#define DISP_WC_CR_HIDR DISP_WC_CR_HIDR_Msk

#define DISP_WC_SR_STCOL_Pos (4U)
#define DISP_WC_SR_STCOL_Msk (0xFU << DISP_WC_SR_STCOL_Pos)
#define DISP_WC_SR_STCOL DISP_WC_SR_STCOL_Msk
#define DISP_WC_SR_COLS_Pos (0U)
#define DISP_WC_SR_COLS_Msk (0xFU << DISP_WC_SR_COLS_Pos)
#define DISP_WC_SR_COLS DISP_WC_SR_COLS_Msk
#define DISP_WC_MULTIPLIER 100
#define DISP_NBR_OF_COLS 16

#ifndef NBR_OF_ELEMS
#define NBR_OF_ELEMS(x) (sizeof(x) / sizeof((x)[0]))
#endif

extern uint8_t isPressed;
extern RTC_HandleTypeDef hrtc;
extern RTC_TimeTypeDef sTime;
extern RTC_DateTypeDef sDate;
extern uint8_t B2D(uint8_t byte);
extern uint8_t D2B(uint8_t byte);

/* External, Global Variables */

Page_Enum page;

Row_Enum row;
WC_Enum wc;
ROW_BASE_ADDRESS rba;
Row_Enum row_setup;
ROW_BASE_ADDRESS rba_setup;

uint8_t editing;
uint8_t idle;
uint8_t dispTrip;
uint8_t pChange;
uint8_t writeProtect;
uint8_t dediting;
uint8_t tediting;

uint16_t encPrev;
uint16_t encCurr;
uint16_t encRef;
int16_t valRef;

uint8_t cntPrs;
uint16_t cntRls;
uint16_t cntIdle;

Btn_Enum btn;

/* Function Prototypes */
void DISP_Init();
void DISP_Update();
void DISP_Show_Page();
void DISP_Menu_Page();
void DISP_Child_Page();

void DISP_Print_Screen();
void DISP_Print_Scroll(int16_t spd);
void DISP_Navigate_Row();
void DISP_Print_Row(Row_Enum r, ROW_BASE_ADDRESS rb);
void DISP_Update_WC();
void DISP_Print_WC(WC_Enum w, ROW_BASE_ADDRESS rb);
void DISP_Print_Cursor(Row_Enum r, ROW_BASE_ADDRESS rba, Cursor_Enum c);
void DISP_Print_No_Disp();
void DISP_Change_Page(Page_Enum p, Row_Enum r, ROW_BASE_ADDRESS rb);
void DISP_Button_Input_Handler();
void DISP_Setup_Mode_Click_Handler();
void DISP_Trip();
void DISP_Write_Protect();
void DISP_Write_Release();
void DISP_CT_Update();
__weak void DISP_Factory_Reset();
__weak void DISP_Restore();
__weak void DISP_MTR_Reset();
__weak void DISP_Event_Return();
__weak void DISP_Modbus();
__weak void DISP_TimeSync();
__weak void DISP_Restart();
__weak void DISP_RTU_BaudRate();
__weak void DISP_CTChange();
__weak void DISP_IPChange();
__weak void DISP_ZCTChange();
__weak void DISP_FailSafe();
__weak void DISP_Test_9798();
__weak void DISP_Test_5758();
__weak void DISP_Test_0708();
void DISP_Display_Restore();

int8_t DISP_Aux_Find_First_Row(Row_Enum *ret, Page_Enum p);
int8_t DISP_Aux_Find_Next_Row(Row_Enum *ret, Row_Enum r, uint8_t diff);
int8_t DISP_Aux_Find_First_WC(WC_Enum *wret, Row_Enum r);
int8_t DISP_Aux_Find_Next_WC(WC_Enum *wret, WC_Enum w);
int8_t DISP_Aux_Find_Page(Page_Enum *ret, Row_Enum r);
void DISP_Aux_Reset_Ref(int16_t v);
int16_t DISP_Aux_WC_Get_Max();

void DISP_ConvertWcToString(WC_TypeDef *wc, char *str);
void DISP_Aux_WC_Get_Value_String(WC_Enum w, char *i, int16_t v, uint8_t c);
void DISP_Aux_Btn_Classify();

#endif /* HANSL_DISPLAY_NEW_H_ */
