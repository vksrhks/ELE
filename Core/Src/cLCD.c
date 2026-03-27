/*
 * cLCD_SD1311.c
 *
 *  Created on: Mar 4, 2020
 *      Author: user
 */
#include "cLCD.h"

#if defined(SD1311)

extern Main_Register OSRegister[20000];

void cLCD_Init(void)
{
	/* OLED GPIO Pin Initialization */
	HAL_GPIO_WritePin(CLCD_REGVDD_Port, CLCD_REGVDD_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(CLCD_SHLC_Port, CLCD_SHLC_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(CLCD_SHLS_Port, CLCD_SHLS_Pin, GPIO_PIN_SET);

	/* BS: MCU bus interface selection pins */
	/* 101 : 6800 4bit */
	HAL_GPIO_WritePin(CLCD_BS0_Port, CLCD_BS0_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(CLCD_BS1_Port, CLCD_BS1_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(CLCD_BS2_Port, CLCD_BS2_Pin, GPIO_PIN_SET);

	/* CS: Active Low */
	HAL_GPIO_WritePin(CLCD_NRST_Port, CLCD_NRST_Pin, GPIO_PIN_RESET);
	HAL_Delay(250);
	HAL_GPIO_WritePin(CLCD_NRST_Port, CLCD_NRST_Pin, GPIO_PIN_SET);
	HAL_Delay(250);

	HAL_GPIO_WritePin(CLCD_NCS_Port, CLCD_NCS_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(CLCD_E_Port, CLCD_E_Pin, GPIO_PIN_RESET);

	// Display off
	cLCD_Display_Control(BIT_DISPLAY_OFF, BIT_CURSOR_OFF, BIT_BLINK_OFF);

	// Function Set
	cLCD_Function_Set(BIT_LINE_NBR_EVEN, BIT_DOUBLE_HEIGHT_OFF, BIT_RE_HIGH, BIT_IS_LOW);

	// RE=1, SD=0, IS=0
	// Function Selection A
	// Internal VDD Regulator OFF
	cLCD_Function_Selection_A(0x00);

	// Function Selection B
	// Select Font table
	cLCD_Function_Selection_B(0x00, 0x00);

	// OLED characterization ON
	cLCD_OLED_Characterization(BIT_SD_HIGH);

//	// RE=1, SD=1, IS=0
//	// Set Contrast
//	cLCD_Set_Contrast(0x70);
//
//	// Set display clock divide Ratio
//	cLCD_Set_Display_Clock_Divide_Ratio(0x10);

	// Set phase Length
	if(((*OSRegister[OS_SERIALNUM0].addr & 0b1111111100000000) >> 8) == 0x48 )
	{
		// RE=1, SD=1, IS=0
		// Set Contrast
		cLCD_Set_Contrast(0xB0);

		// Set display clock divide Ratio
		cLCD_Set_Display_Clock_Divide_Ratio(0x60);

		cLCD_Set_Phase_Length(0x2F);   // 2F
	}
	else
	{
		if((*OSRegister[OS_SERIALNUM5].addr & 0b0000000011111111) == 0x31)
		{
			// RE=1, SD=1, IS=0
			// Set Contrast
			cLCD_Set_Contrast(0x70);

			// Set display clock divide Ratio
			cLCD_Set_Display_Clock_Divide_Ratio(0x10);
			cLCD_Set_Phase_Length(0x78);   // 2F
		}
		else
		{
			// RE=1, SD=1, IS=0
			// Set Contrast
			cLCD_Set_Contrast(0xB0);

			// Set display clock divide Ratio
			cLCD_Set_Display_Clock_Divide_Ratio(0x60);

			cLCD_Set_Phase_Length(0x2F);   // 2F
		}
	}

	// Set SEG pin Hardware Config
	cLCD_Set_SEG_Pin_HW_Config(0x10);

	// Set VcomH Deselect Level
	cLCD_Set_Vcomh_Deselect_Level(0x40);

	// Function Selection C
	cLCD_Function_Selection_C(0x03);
	HAL_Delay(10);

	// OLED characterization OFF
	cLCD_OLED_Characterization(BIT_SD_LOW);

	// scan direction
	cLCD_Scan_Direction(BIT_BDC_ACSE, BIT_BDS_DESC);
	// RE=1, SD=0, IS=0
	// Extended function set
	cLCD_Extended_Function_Set(BIT_FONT_WIDTH_5, BIT_BW_INVERT_OFF, BIT_LINE_NBR_12);
	// Extended command Set ending

	// Function Set
	cLCD_Function_Set(BIT_LINE_NBR_EVEN, BIT_DOUBLE_HEIGHT_OFF, BIT_RE_LOW, BIT_IS_LOW);


	cLCD_Reset_Cursor();
	// entry mode set
	// RE=0, SD=0, IS=0
	// Return home
	cLCD_Entry_Mode_Set(BIT_DIRECTION_RIGHT, BIT_SHIFT_DISABLE);

	// clear display
	cLCD_Clear_Display();
	// display on
	cLCD_Display_Control(BIT_DISPLAY_ON, BIT_CURSOR_OFF, BIT_BLINK_OFF);

//	cLCD_Print_nth_line(" LCD Initialized", 1);
//	cLCD_Print_nth_line("                ", 2);
}

void cLCD_Print(char *str, uint8_t addr, uint8_t cols)
{
//	cLCD_Set_Cursor_To_Addr(addr);
////	for(uint8_t i = 0; i < cols; i++)
////	{
//		cLCD_DR_Write(' ');


	cLCD_Set_Cursor_To_Addr(addr);
	for(uint8_t i = 0; i < cols; i++)
	{
		if(str[i] == '\0')
		{
			cLCD_DR_Write(' ');
		}

		if(cols == 16 && str[i] == '*')
		{
			cLCD_Set_Cursor_To_Addr(addr + i + 1);
		}
		else
		{
			cLCD_DR_Write(str[i]);
		}
	}

}
void cLCD_Print_Cursor(uint8_t addr)
{
	cLCD_Set_Cursor_To_Addr(addr);
	HAL_GPIO_WritePin(CLCD_RS_Port, CLCD_RS_Pin, GPIO_PIN_SET);
	cLCD_Send_4Bits(0b1101);
	cLCD_Send_4Bits(0b1101);
}

void cLCD_Print_nth_line(char *str, uint8_t n)
{
	uint8_t rba;
	switch(n) {
		case 1:
		{
			rba = LCD_FIRST;
			break;
		}
		case 2:
		{
			rba = LCD_SECOND;
			break;
		}
#if defined(ROW_BASE_ADDR_THIRD)
		case 3:
		{
			rba = ROW_BASE_ADDR_THIRD;
			break;
		}
#endif
#if defined(ROW_BASE_ADDR_FOURTH)
		case 4:
		{
			rba = ROW_BASE_ADDR_FOURTH;
			break;
		}

#endif
		default:
		{
			// incorrect 'n'
			return;
		}
	}
	cLCD_Print(str, rba, COLS);
}


#if defined(ROWS_3)
void cLCD_Print_Thirdline(char *str)

#endif


void cLCD_IR_Write(uint8_t cmd)
{
	HAL_GPIO_WritePin(CLCD_RS_Port, CLCD_RS_Pin, GPIO_PIN_RESET);
	//HAL_GPIO_WritePin(CLCD_RW_Port, CLCD_RW_Pin, GPIO_PIN_RESET);
	//HAL_Delay(1);
//	cLCD_Delay();

	cLCD_Send_4Bits(cmd >> 4);
	cLCD_Send_4Bits(cmd);

}

void cLCD_DR_Write(char c)
{
	HAL_GPIO_WritePin(CLCD_RS_Port, CLCD_RS_Pin, GPIO_PIN_SET);
	//HAL_GPIO_WritePin(CLCD_RW_Port, CLCD_RW_Pin, GPIO_PIN_RESET);
	//HAL_Delay(1);
//	cLCD_Delay();

	cLCD_Send_4Bits(c >> 4);
	cLCD_Send_4Bits(c);
	//HAL_Delay(1);
//	cLCD_Delay();
}

void cLCD_Send_4Bits(uint8_t bits)
{
	HAL_GPIO_WritePin(CLCD_E_Port, CLCD_E_Pin, GPIO_PIN_SET);
//	HAL_Delay(1);
//	cLCD_Delay();

	HAL_GPIO_WritePin(CLCD_D7_Port, CLCD_D7_Pin, (GPIO_PinState)(bits >> 3) & 0x01);
	HAL_GPIO_WritePin(CLCD_D6_Port, CLCD_D6_Pin, (GPIO_PinState)(bits >> 2) & 0x01);
	HAL_GPIO_WritePin(CLCD_D5_Port, CLCD_D5_Pin, (GPIO_PinState)(bits >> 1) & 0x01);
	HAL_GPIO_WritePin(CLCD_D4_Port, CLCD_D4_Pin, (GPIO_PinState)(bits & 0x01));

//	HAL_Delay(1);
//	cLCD_Delay();
	HAL_GPIO_WritePin(CLCD_E_Port, CLCD_E_Pin, GPIO_PIN_RESET);

//	HAL_Delay(1);
	cLCD_Delay();
}

void cLCD_Clear_Display(void)
{
	cLCD_IR_Write(CMD_CLEAR_DISPLAY);
	HAL_Delay(2);
}

void cLCD_Reset_Cursor(void)
{
	cLCD_IR_Write(CMD_RETURN_HOME);
}

void cLCD_Entry_Mode_Set(uint8_t ID, uint8_t S)
{
	cLCD_IR_Write(CMD_ENTRY_MODE_SET | ID | S);
}

void cLCD_Display_Control(uint8_t D, uint8_t C, uint8_t B)
{
	cLCD_IR_Write(CMD_DISPLAY_CONTROL | D | C | B);
}

void cLCD_Shift_Type(uint8_t SC, uint8_t RL)
{
	cLCD_IR_Write(CMD_DATA_SHIFT | SC | RL);
}

void cLCD_Function_Set(uint8_t N, uint8_t DH, uint8_t RE, uint8_t IS)
{
	cLCD_IR_Write(CMD_FUNCTION_SET | N | DH | RE | IS);
}

void cLCD_Scan_Direction(uint8_t BDC, uint8_t BDS)
{
	cLCD_IR_Write(CMD_SCAN_DIRRECTION | BDC | BDS);
}

void cLCD_Extended_Function_Set(uint8_t FW, uint8_t BW, uint8_t NW)
{
	cLCD_IR_Write(CMD_EX_FUNCTION_SET | FW | BW | NW);
}

void cLCD_Set_Cursor_To_Addr(uint8_t addr)
{
	cLCD_IR_Write(CMD_SET_DDRAM_ADDR | addr);
}

void cLCD_Function_Selection_A(uint8_t data)
{
	cLCD_IR_Write(CMD_FUNC_SEL_A);
	cLCD_DR_Write(data);
}

void cLCD_Function_Selection_B(uint8_t RO, uint8_t OP)
{
	cLCD_IR_Write(CMD_FUNC_SEL_B);
	cLCD_DR_Write(RO << 2 | OP);
}

void cLCD_OLED_Characterization(uint8_t SD)
{
	cLCD_IR_Write(CMD_OLED_CHARACTERIZATION | SD);
}

void cLCD_Set_Contrast(uint8_t cmd)
{
	cLCD_IR_Write(CMD_SET_CONSTRAST);
	cLCD_IR_Write(cmd);
}

void cLCD_Set_Display_Clock_Divide_Ratio(uint8_t cmd)
{
	cLCD_IR_Write(CMD_SET_DCLK_FOSC);
	cLCD_IR_Write(cmd);
}

void cLCD_Set_Phase_Length(uint8_t cmd)
{
	cLCD_IR_Write(CMD_SET_PHASE_LEN);
	cLCD_IR_Write(cmd);
}

void cLCD_Set_SEG_Pin_HW_Config(uint8_t cmd)
{
	cLCD_IR_Write(CMD_SET_SEG_HW_CONFIG);
	cLCD_IR_Write(cmd);
}

void cLCD_Set_Vcomh_Deselect_Level(uint8_t cmd)
{
	cLCD_IR_Write(CMD_SET_VCOMH_DESELECT_LVL);
	cLCD_IR_Write(cmd);
}

void cLCD_Function_Selection_C(uint8_t cmd)
{
	cLCD_IR_Write(CMD_FUNC_SEL_C);
	cLCD_IR_Write(cmd);
}

void cLCD_Set_Fade_In_Out(uint8_t cmd)
{
	cLCD_IR_Write(CMD_SET_FADE_IN_OUT);
	cLCD_IR_Write(cmd);
}

void cLCD_Delay()
{
	uint8_t cnt = 4;
	while(cnt)
	{
		cnt--;
	}
}

void cLCD_Change_Brightness(int16_t b)
{
	cLCD_Function_Set(BIT_LINE_NBR_EVEN, BIT_DOUBLE_HEIGHT_OFF, BIT_RE_HIGH, BIT_IS_LOW);
	cLCD_OLED_Characterization(BIT_SD_HIGH);

	if(((*OSRegister[OS_SERIALNUM0].addr & 0b1111111100000000) >> 8) == 0x48 )
	{
		cLCD_Set_Contrast( 0xB0 * b / 100);
	}
	else
	{
		if((*OSRegister[OS_SERIALNUM5].addr & 0b0000000011111111) == 0x31)
		{
			cLCD_Set_Contrast( 0xCF * b / 100);
		}
		else
		{
			cLCD_Set_Contrast( 0xB0 * b / 100);
		}
	}

	//cLCD_Set_Contrast(0x00 + ((uint8_t) b << 4));
	cLCD_OLED_Characterization(BIT_SD_LOW);
	cLCD_Function_Set(BIT_LINE_NBR_EVEN, BIT_DOUBLE_HEIGHT_OFF, BIT_RE_LOW, BIT_IS_LOW);
}

#endif
