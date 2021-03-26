/*
 * cLCD.h
 *
 *  Created on: Mar 4, 2020
 *      Author: user
 */

#ifndef HANSL_CLCD_H_
#define HANSL_CLCD_H_

#include "stm32f7xx_hal.h"
#include "main.h"

/* Driver Category */
#define SD1311
// #define ST7066
// #define US2066

/* Communication Category */
#define COM_6800
// #define COM_8080
// #define COM_I2C
// #define COM_SPI
#define COM_BIT_4
// #define COM_BIT_8

/* Display Category */
#define ROWS_NBR_2							(2U)
#define ROWS_NBR_3							(3U)
#define ROWS_NBR_4							(4U)
#define COLS_NBR_16							(16U)
// #define COLS_20							(20U)
#define FONT_WIDTH_5
//#define FONT_WIDTH_6

/* Set Number of Rows & Number of Columns */
#define ROWS								ROWS_NBR_2
#define COLS								COLS_NBR_16

/* Set Row Base Addresses */

typedef enum ROW_BASE_ADDRESS {
	LCD_FIRST = 0x00,
//#if ROWS == ROWS_NBR_2
	LCD_SECOND = 0x40,
//#else
//	LCD_SECOND = 0x20,
//	LCD_THIRD = 0x40,
//#endif
//#if ROWS == ROWS_NBR_4
//	LCD_FOURTH = 0x60,
//#endif
} ROW_BASE_ADDRESS;



#if ROWS == ROWS_NBR_3
#define ROW_BASE_ADDR_SECOND					(0x20)
#define ROW_BASE_ADDR_THIRD						(0x40)

#if ROWS == ROWS_NBR_4
#define ROW_BASE_ADDR_FOURTH					(0x60)
#endif

#endif



/* Pin / Port Setting */
#if defined(SD1311)
#define CLCD_REGVDD_Pin						OLED_REGVDD_Pin				//GPIO_PIN_0
#define CLCD_REGVDD_Port					OLED_REGVDD_GPIO_Port		//GPIOD
#define CLCD_SHLC_Pin						OLED_SHLC_Pin				//GPIO_PIN_1
#define CLCD_SHLC_Port						OLED_SHLC_GPIO_Port			//GPIOD
#define CLCD_SHLS_Pin						OLED_SHLS_Pin				//GPIO_PIN_2
#define CLCD_SHLS_Port						OLED_SHLS_GPIO_Port			//GPIOD
#endif

#if defined(COM_BIT_8)
#define CLCD_D0_Pin
#define CLCD_D0_Port
#define CLCD_D1_Pin
#define CLCD_D1_Port
#define CLCD_D2_Pin
#define CLCD_D2_Port
#define CLCD_D3_Pin
#define CLCD_D3_Port
#endif

#define CLCD_D4_Pin							OLED_D4_Pin					//GPIO_PIN_9
#define CLCD_D4_Port						OLED_D4_GPIO_Port			//GPIOD
#define CLCD_D5_Pin							OLED_D5_Pin					//GPIO_PIN_8
#define CLCD_D5_Port						OLED_D5_GPIO_Port			//GPIOD
#define CLCD_D6_Pin							OLED_D6_Pin					//GPIO_PIN_14
#define CLCD_D6_Port						OLED_D6_GPIO_Port			//GPIOB
#define CLCD_D7_Pin							OLED_D7_Pin					//GPIO_PIN_15
#define CLCD_D7_Port						OLED_D7_GPIO_Port			//GPIOB

#if defined(SD1311) || defined(US2066)
#define CLCD_BS0_Pin 						OLED_BS0_Pin				//GPIO_PIN_3			// SET
#define CLCD_BS0_Port 						OLED_BS0_GPIO_Port			//GPIOD
#define CLCD_BS1_Pin 						OLED_BS1_Pin				//GPIO_PIN_8			// RESET
#define CLCD_BS1_Port 						OLED_BS1_GPIO_Port			//GPIOC
#define CLCD_BS2_Pin 						OLED_BS2_Pin				//GPIO_PIN_7			// SET
#define CLCD_BS2_Port 						OLED_BS2_GPIO_Port			//GPIOC
#endif

//#define CLCD_GPIO_Pin 						GPIO_PIN_10			// ?
//#define CLCD_GPIO_Port 						GPIOE
#define CLCD_NCS_Pin 						OLED_NCS_Pin				//GPIO_PIN_6			// RESET
#define CLCD_NCS_Port 						OLED_NCS_GPIO_Port			//GPIOC
#define CLCD_NRST_Pin 						OLED_NRES_Pin				//GPIO_PIN_15			// SET
#define CLCD_NRST_Port 						OLED_NRES_GPIO_Port			//GPIOD
#define CLCD_RS_Pin							OLED_NDC_Pin				//GPIO_PIN_14
#define CLCD_RS_Port						OLED_NDC_GPIO_Port			//GPIOD
#define CLCD_RW_Pin							OLED_NRW_Pin				//GPIO_PIN_11			// SET
#define CLCD_RW_Port						OLED_NRW_GPIO_Port			//GPIOD
#define CLCD_E_Pin							OLED_EN_Pin					//GPIO_PIN_10
#define CLCD_E_Port							OLED_EN_GPIO_Port			//GPIOD


#if defined(SD1311)
/* SD1311 Command Sets */
/* Fundamental Command Set : RE=0, SD=0, IS=0 */
/* Clear Display */
#define CMD_CLEAR_DISPLAY					((uint8_t) 0x01U)

/* Set DDRAM addr to 0x00 */
#define CMD_RETURN_HOME						((uint8_t) 0x02U)

/* Entry Mode Set */
#define CMD_ENTRY_MODE_SET					((uint8_t) 0x04U)
#define BIT_DIRECTION_RIGHT		 			((uint8_t) 0x02U)  	//	cursor moves right
#define BIT_DIRECTION_LEFT   				((uint8_t) 0x00U)
#define BIT_SHIFT_ENABLE					((uint8_t) 0x01U)	//	shift enable
#define BIT_SHIFT_DISABLE					((uint8_t) 0x00U)

/* Display On/Off Control */
#define CMD_DISPLAY_CONTROL					((uint8_t) 0x08U)
#define BIT_DISPLAY_ON						((uint8_t) 0x04U)		// display on
#define BIT_DISPLAY_OFF						((uint8_t) 0x00U)
#define BIT_CURSOR_ON						((uint8_t) 0x02U)		// cursor on
#define BIT_CURSOR_OFF						((uint8_t) 0x00U)
#define BIT_BLINK_ON						((uint8_t) 0x01U)		// blink on
#define BIT_BLINK_OFF						((uint8_t) 0x00U)

/* Cursor or Display Shift w/o change of DDRAM */
#define CMD_DATA_SHIFT						((uint8_t) 0x10U)
#define BIT_SHIFT_DISPLAY					((uint8_t) 0x08U)		// shift display
#define BIT_SHIFT_CURSOR					((uint8_t) 0x00U)		// shift cursor
#define BIT_SHIFT_RIGHT						((uint8_t) 0x04U)		// shift to right
#define BIT_SHIFT_LEFT						((uint8_t) 0x00U)		// shift to left

/* Function Set */
#define CMD_FUNCTION_SET					((uint8_t) 0x20U)
#define BIT_LINE_NBR_EVEN					((uint8_t) 0x08U)
#define BIT_LINE_NBR_ODD					((uint8_t) 0x00U)
#define BIT_DOUBLE_HEIGHT_ON				((uint8_t) 0x04U)
#define BIT_DOUBLE_HEIGHT_OFF				((uint8_t) 0x00U)
#define BIT_RE_HIGH							((uint8_t) 0x02U)
#define BIT_RE_LOW							((uint8_t) 0x00U)
#define BIT_IS_HIGH							((uint8_t) 0x01U)
#define BIT_IS_LOW							((uint8_t) 0x00U)

/* Set CGRAM address */
#define CMD_SET_CGRAM_ADDR					((uint8_t) 0x40U)

/* Set DDRAM address */
#define CMD_SET_DDRAM_ADDR					((uint8_t) 0x80U)


/* Extended Command Set : RE=1, SD=0, IS=0 */
/* Extended Function Set */
#define CMD_EX_FUNCTION_SET					((uint8_t) 0x08U)
#define BIT_FONT_WIDTH_6					((uint8_t) 0x04U)
#define BIT_FONT_WIDTH_5					((uint8_t) 0x00U)
#define BIT_BW_INVERT_ON					((uint8_t) 0x02U)
#define BIT_BW_INVERT_OFF					((uint8_t) 0x00U)
#if ROWS == ROWS_NBR_4 || ROWS == ROWS_NBR_3
#define BIT_LINE_NBR_34						((uint8_t) 0x01U)
#endif
#define BIT_LINE_NBR_12						((uint8_t) 0x00U)

/* Function Selection A */
#define CMD_FUNC_SEL_A						((uint8_t) 0x71U)

/* Function Selection B */
#define CMD_FUNC_SEL_B						((uint8_t) 0x72U)

/* OLED Chracterization */
#define CMD_OLED_CHARACTERIZATION			((uint8_t) 0x78U)
#define BIT_SD_HIGH							((uint8_t) 0x01U)
#define BIT_SD_LOW							((uint8_t) 0x00U)

/* Scan Direction */
#define CMD_SCAN_DIRRECTION					((uint8_t) 0x04U)
#define BIT_BDC_DESC						((uint8_t) 0x00U)
#define BIT_BDC_ACSE						((uint8_t) 0x02U)
#define BIT_BDS_DESC						((uint8_t) 0x00U)
#define BIT_BDS_ACSE						((uint8_t) 0x01U)

///* Extended Command Set : RE=1, SD=0, IS=1 */
///* Shift Enable */
//#define CMD_SHIFT_ENABLE					((uint8_t) 0x10U)
//#define BIT_DS1_HIGH						((uint8_t) 0x08U)
//#define BIT_DS1_LOW						((uint8_t) 0x00U)
//#define BIT_DS2_HIGH						((uint8_t) 0x04U)
//#define BIT_DS2_LOW						((uint8_t) 0x00U)
//#define BIT_DS3_HIGH						((uint8_t) 0x02U)
//#define BIT_DS3_LOW						((uint8_t) 0x00U)
//#define BIT_DS4_HIGH						((uint8_t) 0x01U)
//#define BIT_DS4_LOW						((uint8_t) 0x00U)
//
///* Scroll Enable */
//#define CMD_SCROLL_ENABLE					((uint8_t) 0x20U)
//#define BIT_HS1_HIGH						((uint8_t) 0x20U)
//#define BIT_HS1_LOW						((uint8_t) 0x20U)
//#define BIT_HS2_HIGH						((uint8_t) 0x20U)
//#define BIT_HS2_LOW						((uint8_t) 0x20U)
//#define BIT_HS3_HIGH						((uint8_t) 0x20U)
//#define BIT_HS3_LOW						((uint8_t) 0x20U)
//#define BIT_HS4_HIGH						((uint8_t) 0x20U)
//#define BIT_HS4_LOW						((uint8_t) 0x20U)

/* OLED COMMAND Set : RE=1, SD=1, IS=0 */
/* Set Constrast Control */
#define CMD_SET_CONSTRAST					((uint8_t) 0x81U)

/* Set Display Clock Divide Ratio/Oscillator Frequency */
#define CMD_SET_DCLK_FOSC					((uint8_t) 0xD5U)

/* Set Phase Length */
#define CMD_SET_PHASE_LEN					((uint8_t) 0xD9U)

/* Set SEG Pins Hardware Configuration */
#define CMD_SET_SEG_HW_CONFIG				((uint8_t) 0xDAU)

/* Set Vcomh Deselect Level */
#define CMD_SET_VCOMH_DESELECT_LVL			((uint8_t) 0xDBU)

/* Function Selection C */
#define CMD_FUNC_SEL_C						((uint8_t) 0xDCU)

/* Set Fade Out and Fade in / out */
#define CMD_SET_FADE_IN_OUT					((uint8_t) 0x23U)
#endif

#ifndef NBR_OF_ELEMS
#define NBR_OF_ELEMS(x)		(sizeof(x) / sizeof((x)[0]))
#endif

/* Private Variables */

uint8_t cLCD_row;
uint8_t cLCD_col;

/* Function Prototypes */
void cLCD_Init(void);
void cLCD_Print(char *str, uint8_t addr, uint8_t cols);
void cLCD_Print_Cursor(uint8_t addr);
void cLCD_Print_nth_line(char *str, uint8_t n);


void cLCD_IR_Write(uint8_t cmd);
void cLCD_DR_Write(char c);
void cLCD_Send_4Bits(uint8_t bits);

void cLCD_Clear_Display(void);
void cLCD_Reset_Cursor(void);
void cLCD_Entry_Mode_Set(uint8_t ID, uint8_t S);
void cLCD_Display_Control(uint8_t D, uint8_t C, uint8_t B);
void cLCD_Shift_Type(uint8_t SC, uint8_t RL);
void cLCD_Function_Set(uint8_t N, uint8_t DH, uint8_t RE, uint8_t IS);
void cLCD_Scan_Direction(uint8_t BDC, uint8_t BDS);
void cLCD_Extended_Function_Set(uint8_t FW, uint8_t BW, uint8_t NW);
void cLCD_Set_Cursor_To_Addr(uint8_t addr);
void cLCD_Function_Selection_A(uint8_t data);
void cLCD_Function_Selection_B(uint8_t RO, uint8_t OP);
void cLCD_OLED_Characterization(uint8_t SD);
void cLCD_Set_Contrast(uint8_t cmd);
void cLCD_Set_Display_Clock_Divide_Ratio(uint8_t cmd);
void cLCD_Set_Phase_Length(uint8_t cmd);
void cLCD_Set_SEG_Pin_HW_Config(uint8_t cmd);
void cLCD_Set_Vcomh_Deselect_Level(uint8_t cmd);
void cLCD_Function_Selection_C(uint8_t cmd);
void cLCD_Set_Fade_In_Out(uint8_t cmd);
void cLCD_Delay();
void cLCD_Change_Brightness(int16_t b);

#endif//HANSL_CLCD_H_
