/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2020 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  * ELEv1.1c1 update  16 JUN 2020
  * RTOS 제거 Timer 변경
  *ELEv1.1c2 update  18 JUN 2020
  * timer2 -> timer6 transmit
  *ELEv1.1c3 update  22 Sep 2020
  * MX_LWIP_Process Flag 적용
  * LWIP BUF MAX 적용
  *
  *ELEv1.1c4 update  25 Sep 2020
  * ModbusRTU 시  MX_Process
  * EOCR MIN 단상적용
  * CUR MOTOR RUN HOUR 적용
  *
  *ELEv1.1c5 update  25 Oct 2020 HAL_ADC_ErrorCallback
  *ELEv1.1c6
  *ANALOG UPDATE, 10/12  5EA itROOM
  *
  * ELEv1.1c7
  *QSPI SEctor 1,2
  *CT 100이상일시 적용
  *Reverse 수정
  *OVF OFF 적용
  *70ea 생산
  *Validatation 완료
  *IAP Reset 적용
  *0x08020000 변경
  *
  *ELEv1.1c8
  *Modbus Value MAX 값 저용
  *ARLAM 0.5 적용
  *ELE LIFE 추가
  *Motor CNT Reset bug 수정(Display CNT 초기화안되는 버그)
  *PT100 -32768 변경
  *DIPLAY.c , cLcd Lib 변경
  *
  *ELEv1.1c9
  *Cnt 순서변경
  *cnt write 변경
  *Starting time 부터 CNT 증가변경
  *
  *
  *ELEv1.1d0
  *Voltage protect RMS/ 3 으로변경
  *
  *  *ELEv1.1d2
  *LWIP Link callback
  *OVF Debug
  *display INIT 제거
  *display exZct 변경 및 Week 함수
  *Modbus exZct 추가
   *ELEv1.1d3
   *EOCR overFreq 버그 변경
   * fail store 변경
   *
   *
   *
   *
   * ELEv1.1d4
   * CAL_SLOPE_TOL 0.1 -> 0.2 Update
   *
   *
   *
   * ELEv.1.2a0
   * CAL_SLOPE_TOL 0.2 -> 0.1 Update
   * ELE_Analog.h: CL_IN_Constant_A 54.9 -> 49.9
   * ELEv.1.2a1
   * d4 , a1 통합, CT 배율 수정 UI 수정
   *
   *E LEv.1.2a1
   * ELEv1.1d5
   * IAPv1.1a2 적용버전
   *
   * ELEv.1.2a2
   * 전류적산 적용
   *  Reverse , OVF 적용
   * auto trip Relese x10 수정
   * Display 수정 적용
   * peek to peek 30000 적용
   * restart시 failsafe 판단
   * SHift 주석처리
   * display Auto Release cnt issue 수정
   *
   * ELEv.1.2a3
   * Auto Release CNT INIT 추가
   * CT Diplay Register FAC RESET에도 추가
   *
   * ELEv.1.2a4
   * history Debug
   *
   * ELEv.1.2a5
   * sntp 추가 sntp.c 함수추가(Genertion 할때 확인)
   * IAP 아이피 세팅 저장 추가
   * RTC 버그 수정
   *
   * ELEv1.2b1
   * Serial Num Init Factory Reset시
   * Factory Reset 시 Network_SAVE 추가
   *
   * ELEv1.2b2
   * ModbusRTU Rework main
   *
   *
   * ELEv1.2b6
   * Remap 적용
   *
   * ELEv1.2b7
   * 누적적산전력 변경 및 Hadware Defult softreset 추가
   *
   * ELEv1.2b8
   * 통신초기화 추가
   * -	실시간으로 Motor STATUS 저장 및 부팅 시 저장된 Motor STATUS 확인 후 tirp 혹은 정상동작 진행
-	Remap 관련 이슈 수정
   *
   * ELEv1.2b9
   * 무효적산적련 초기화 추가
   *
   * ELEv1.2C0
   * YD 변경, remap 121 Min 추가, reset 시 트립 수정
   *
   *
   *
   *ELEv1.2C1
   *Kwh update 추가
   *Kwh diplay bug 수정
   *
   *ELEv1.2C2
   *ELEv1.2C3
   *disconnect 이슈 해결
   *trip 통신불량 soft reset hard resert으로 변경
   *
   *
   *ELEv1.2C4
   *CT 배율알고리즘 1, 9999로 고정
   *
   *ELEv1.2C5
   *CT배율 알고리즘 버그수정
   *STARTING TIME 자료형 변경
   *
   *ELEv1.2c6
   *Voltage Avg 버그 수정
   *factory reset bug 수정
   *무효 적잔전력 sqrt 함수 음수 처리
   *무효
   *무효
   *
   *ELEv1.2c7
   *: active, reactive  KWH Save
   *
   *ELEv1.2c8
   *전압 없을시도 하모니 측정
   *전압
   *전압
   *ELEv1.2c9
   *전압 없을시도 전류 주파수 측정
   *ELEv1.2d0
   *단상 전류 평균 수정
   *단상 계산 변경
   *
   *ELEv1.2d1
   *KWH 음수 수정
   *KWH
   *KWH
   *KWH
   *
   *
   *ELEv1.2d2
   *단상 일때도 전력적산 및 하모닉 분석 가능 분석 진행
   * 역률 개선 알고리즘 추가
   *
   *ELEv1.2D3
   *SHOW화면에서도 RETORE기능 추가
   *FAILSFE 기능 변경
   *
   *ELEv1.2d4
   *FailSafe 버그수정
   *KWH, MWH Display 수정
   *
   *
   *ELEv1.2E1
   *PT배율 추가
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "lwip.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "cLCD.h"
#include <stdio.h>
#include "ELE_Analog.h"
#include "EOCR.h"
#include "ELE_QSPI.h"
#include "Display.h"
#include "mb.h"
#include "math.h"
#include "sntp.h"
#include "inet.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#define INIT_TEMP 33
#define CAL_ADDR 1
#define BACKUP_ADDR 2
#define OS_INIT_TEMP 2047
/* USER CODE END PTD */
/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
TIM_OC_InitTypeDef sConfigOC = {0};
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;
ADC_HandleTypeDef hadc2;
DMA_HandleTypeDef hdma_adc1;
DMA_HandleTypeDef hdma_adc2;

DAC_HandleTypeDef hdac;

I2C_HandleTypeDef hi2c1;

QSPI_HandleTypeDef hqspi;

RTC_HandleTypeDef hrtc;

SPI_HandleTypeDef hspi2;
DMA_HandleTypeDef hdma_spi2_rx;
DMA_HandleTypeDef hdma_spi2_tx;

TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim4;
TIM_HandleTypeDef htim5;
TIM_HandleTypeDef htim6;
TIM_HandleTypeDef htim7;
TIM_HandleTypeDef htim8;
TIM_HandleTypeDef htim10;

UART_HandleTypeDef huart8;
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
extern void modbusRTUOn(void);
extern void modbuTcpOn(void);
void ModbusInit();
void Authority_Init(void);
void sntp_requestOper();
void sntp_init(void);
void MotorCheck(void);
void ELE_SNTP_INIT(void);;
extern void vMBTCPPortClose(  );
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_DAC_Init(void);
static void MX_I2C1_Init(void);
static void MX_QUADSPI_Init(void);
static void MX_SPI2_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM5_Init(void);
static void MX_TIM8_Init(void);
static void MX_UART8_Init(void);
void MX_USART2_UART_Init(void);
static void MX_TIM2_Init(void);
static void MX_ADC1_Init(void);
static void MX_TIM7_Init(void);
static void MX_RTC_Init(void);
static void MX_ADC2_Init(void);
static void MX_IWDG_Init(void);
static void MX_TIM10_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM6_Init(void);
/* USER CODE BEGIN PFP */
extern int16_t notflashBuf[2046];
//extern void ANA_ADS_Ratio_Update(void);
void Analog_FFT();
/*DISPLAY BEGIN*/
extern uint8_t dediting;
extern uint8_t tediting;
uint8_t isPressed = 0;

/*DISPLAY END*/
extern uint8_t CDC_Transmit_FS(uint8_t* Buf, uint16_t Len);

RTC_TimeTypeDef sTime = {0};
RTC_DateTypeDef sDate = {0};


Main_Register OSRegister[20000];
extern WC_TypeDef wt[];
extern Row_TypeDef rt[];
extern protect_buffer protectBuf[30];
extern WC_TypeDef wt[];


/*Flag BEGIN*/
extern uint8_t flagADSDMA;
uint8_t ModbusFlag = 0;
extern uint8_t invFlag;
uint8_t sntpFlag = 0;
extern uint8_t acceptFlag;
extern uint8_t ethlinkFlag;
uint32_t rtu_tx_start_tick = 0; 
/*Flag END*/


/*QSPI BEGIN*/
int16_t aTxBuffer[2048] = {0};
int16_t aRxBuffer[2048] = {0};
int16_t aTempBuffer[2048] = {0};
uint8_t CmdCplt, RxCplt, TxCplt, StatusMatch, TimeOut;
uint8_t QSPI_Write_flag = 0;
ELE_QSPI_Buffer QSPI_Buf;
/*QSPI END*/

/*Protect BEGIN*/
 float Psum , Rpsum;
 extern float loadPercent;
 extern uint8_t statusCount , startflag , reversCnt;


/*modbus */
extern uint8_t modbusFlag;
uint32_t ModbusRTUSpeed = 19200;
extern void ELE_LWIP_ReInit(void);
extern struct tcp_pcb *tcp_active_pcbs;
extern uint8_t LwipReinitFlag;
extern struct netif gnetif;
extern uint8_t modbusDataFlag;


uint8_t lwipWatchDog = 0;
uint8_t modbusWatchDog = 0;
uint8_t pcbindex = 0;


/*timer qspi*/
uint8_t write_step = 0;
uint32_t end_addr, current_size, current_addr;
uint16_t PAGE_SIZE= 0x100;
uint8_t *aTxAddr = (uint8_t*)aTxBuffer;
uint8_t resetFlag = 0;
uint8_t bkflag = 0;
uint16_t cur_kwh_addr = 0;

/**PT100*/
uint8_t testFlag = 0;
//                                      22.43662077	175.3947806	-107.0590803
//#define PT100_A			       	 	15.2293562F 142.768399F -107.992589F

float PT100_A;
float PT100_B;
float PT100_C;

/*RTC BACKUP*/
uint32_t aBKPDataReg[32] =
{
  RTC_BKP_DR0,  RTC_BKP_DR1,  RTC_BKP_DR2,
  RTC_BKP_DR3,  RTC_BKP_DR4,  RTC_BKP_DR5,
  RTC_BKP_DR6,  RTC_BKP_DR7,  RTC_BKP_DR8,
  RTC_BKP_DR9,  RTC_BKP_DR10, RTC_BKP_DR11,
  RTC_BKP_DR12, RTC_BKP_DR13, RTC_BKP_DR14,
  RTC_BKP_DR15, RTC_BKP_DR16, RTC_BKP_DR17,
  RTC_BKP_DR18, RTC_BKP_DR19, RTC_BKP_DR20,
  RTC_BKP_DR21, RTC_BKP_DR22, RTC_BKP_DR23,
  RTC_BKP_DR24, RTC_BKP_DR25, RTC_BKP_DR26,
  RTC_BKP_DR27, RTC_BKP_DR28, RTC_BKP_DR29,
  RTC_BKP_DR30, RTC_BKP_DR31
};
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void TRIP_CHECK_INIT()
{
	if(*OSRegister[OS_FAIL_SAFE].addr == 1)
	{
		OSRegister[OS_RLY_PRTOECT].value = ERR;

		if(HAL_RTCEx_BKUPRead(&hrtc, aBKPDataReg[MOTOR_STATUS]) == ERR)
		{

			HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[MOTOR_STATUS], 0);
			OSRegister[OS_Relay_Status].value = Relay_Tripped;
			OSRegister[OS_RLY_PRTOECT].value = noERR;
			DISP_Trip();
		}

		if(HAL_RTCEx_BKUPRead(&hrtc, aBKPDataReg[Z_STATUS]) == ERR)
		{
			HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[MOTOR_STATUS], 0);
			OSRegister[OS_Relay_Status].value = Relay_Tripped;
			OSRegister[OS_RLY_Z].value = noERR;
			DISP_Trip();
		}

	}
	else
	{
		OSRegister[OS_RLY_PRTOECT].value = noERR;

		if(HAL_RTCEx_BKUPRead(&hrtc, aBKPDataReg[MOTOR_STATUS]) == ERR)
		{
			HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[MOTOR_STATUS], 0);
			OSRegister[OS_Relay_Status].value = Relay_Tripped;
			OSRegister[OS_RLY_PRTOECT].value = ERR;
			DISP_Trip();
		}

		if(HAL_RTCEx_BKUPRead(&hrtc, aBKPDataReg[Z_STATUS]) == ERR)
		{
			HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[MOTOR_STATUS], 0);
			OSRegister[OS_Relay_Status].value = Relay_Tripped;
			OSRegister[OS_RLY_Z].value = ERR;
			DISP_Trip();
		}

	}

}
void PT100_INIT()
{

	// Serial Change Carr
	if(((*OSRegister[OS_SERIALNUM0].addr & 0b1111111100000000) >> 8) == 0x48 )
	{
	    PT100_A = 27.23974255;
		PT100_B = 185.2389976;
		PT100_C =-104.0999178;

		OSRegister[2000].value = 1;
	}
	else
	{
		if((*OSRegister[OS_SERIALNUM5].addr & 0b0000000011111111) >= 0x33)
		{
		    PT100_A = 27.23974255;
			PT100_B = 185.2389976;
			PT100_C =-104.0999178;

			OSRegister[2000].value = 1;
		}
		else
		{
			if((*OSRegister[OS_SERIALNUM1].addr & 0b0000000011111111) == 0x43   && ((*OSRegister[OS_SERIALNUM2].addr & 0b1111111100000000) >> 8) == 0x4C )
			{
			    PT100_A = 38.51768546;
				PT100_B = 150.2279388;
				PT100_C =-93.83410059;
				OSRegister[2000].value = 2;
			}
			else
			{
				PT100_A = 15.2293562;
				PT100_B = 142.768399;
				PT100_C =-107.992589;
				OSRegister[2000].value = 3;
			}
		}
	}

}
void DISP_FailSafe()
{
//	if(Safety_Test() == noERR && *OSRegister[OS_FAIL_SAFE].addr == 1)
//	{
//		*OSRegister[OS_FAIL_SAFE].addr = 1;
//	}
//	else
//	{
//		*OSRegister[OS_FAIL_SAFE].addr = 0;
//	}



	if(*OSRegister[OS_FAIL_SAFE].addr == 1)
	{
		OSRegister[OS_RLY_PRTOECT].value = ERR;
	}
	else
	{
		OSRegister[OS_RLY_PRTOECT].value = noERR;
	}


	if(*OSRegister[OS_FAIL_SAFE].addr == 1)
	{
		OSRegister[OS_RLY_Z].value = ERR;
	}
	else
	{
		OSRegister[OS_RLY_Z].value = noERR;
	}

}
void Network_SAVE(void)
{

	uint32_t saveData;

	for(uint8_t i = 0; i <3 ; i ++)
	{
		saveData = 0;
		for(uint8_t j = 0 ; j < 4 ; j ++ )
		{
			saveData = (saveData << 8) | *OSRegister[OS_Modbus_IP1 + (4*i) + j].addr;
		}
		HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[IP_ADDR + i], saveData);
	}

	saveData = 0;

	for(uint8_t j = 0 ; j < 4 ; j ++ )
	{
		saveData = (saveData << 8) | *OSRegister[OS_Modbus_MAC3 + j].addr;
	}
	HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[ELE_MAC_ADDR], saveData);
}
void DISP_IPChange()
{
		Network_SAVE();
     	ELE_LWIP_ReInit();
}
void DISP_ZCTChange()
{
	ANA_ADS_Ratio_Update();
}
void DISP_VALUE_INIT()
{
	if(*OSRegister[OS_CTRatio_Value].addr != 0)
	{
		if((*OSRegister[OS_CT_Denom].addr/(*OSRegister[OS_CT_Numer].addr)) >= *OSRegister[OS_CTRatio_Value].addr)
		{

			int16_t minValue = 2;

//			int16_t minValue = (uint16_t)(((float)*OSRegister[OS_CT_Denom].addr) * 0.03 + 0.5);
//
//			if(minValue < 2)
//			{
//				minValue = 2;
//			}

			//DEF
			wt[DEF_Threshold].ctrlReg = wt[DEF_Threshold].ctrlReg | UI_X100_MSK;
			wt[DEF_Threshold].inc = 1;
			wt[DEF_Threshold].min = minValue;
			//wt[DEF_Threshold].min = minValue * 4;
			//wt[DEF_Threshold].max = *OSRegister[OS_CT_Denom].addr;
			wt[DEF_Threshold].max = 9999;


			//INV
			wt[INV_Threshold].ctrlReg = wt[INV_Threshold].ctrlReg | UI_X100_MSK;
			wt[INV_Threshold].inc = 1;
			wt[INV_Threshold].min = minValue;
			//wt[INV_Threshold].min = minValue;
			//wt[INV_Threshold].max = *OSRegister[OS_CT_Denom].addr;
			wt[INV_Threshold].max = 9999;

			//UC
			wt[UC_Threshold].ctrlReg = wt[UC_Threshold].ctrlReg | UI_X100_MSK;
			wt[UC_Threshold].inc = 1;
			//wt[UC_Threshold].min = minValue - 1;
			wt[UC_Threshold].min = minValue - 1;
			wt[UC_Threshold].max = 9999;

			//short
			wt[SHORT_Threshold].ctrlReg = wt[SHORT_Threshold].ctrlReg | UI_X100_MSK;
			wt[SHORT_Threshold].inc = 1;
		//	wt[SHORT_Threshold].min = 0;
			wt[SHORT_Threshold].min = minValue - 1;
		//	wt[SHORT_Threshold].max = *OSRegister[OS_CT_Denom].addr;
			wt[SHORT_Threshold].max = 9999;

			//starting time
			wt[THRES_Threshold].ctrlReg = wt[THRES_Threshold].ctrlReg | UI_X100_MSK;
			wt[THRES_Threshold].inc = 1;
			//wt[].min = 1;
			wt[THRES_Threshold].min = minValue;
			//wt[THRES_Threshold].setValue = wt[THRES_Threshold].min;
			//wt[THRES_Threshold].max = *OSRegister[OS_CT_Denom].addr;
			wt[THRES_Threshold].max  = 9999;


			wt[P_Rated].ctrlReg = wt[P_Rated].ctrlReg | UI_X100_MSK;
			wt[P_Rated].inc = 1;
			wt[P_Rated].min = 1;
			wt[P_Rated].max = 4200;

			wt[P_Active].ctrlReg = wt[P_Active].ctrlReg | UI_X100_MSK;
			wt[P_Appearance].ctrlReg = wt[P_Appearance].ctrlReg | UI_X100_MSK;


			wt[IT].ctrlReg = wt[I1].ctrlReg | UI_X100_MSK;
			wt[IR].ctrlReg = wt[IR].ctrlReg | UI_X100_MSK;
			wt[IS].ctrlReg = wt[IS].ctrlReg | UI_X100_MSK;
		}
		else
		{

			//DEF
			wt[DEF_Threshold].ctrlReg = wt[DEF_Threshold].ctrlReg & ~UI_X100_MSK;
			wt[DEF_Threshold].inc = 10;
			wt[DEF_Threshold].min = 40;
			wt[DEF_Threshold].max = 30000;


			//INV
			wt[INV_Threshold].ctrlReg = wt[INV_Threshold].ctrlReg & ~UI_X100_MSK;
			wt[INV_Threshold].inc = 10;
			wt[INV_Threshold].min = 40;
			wt[INV_Threshold].max = 30000;


			wt[UC_Threshold].ctrlReg = wt[UC_Threshold].ctrlReg & ~UI_X100_MSK;
			wt[UC_Threshold].inc = 10;
			wt[UC_Threshold].min = 40;


			wt[SHORT_Threshold].ctrlReg = wt[SHORT_Threshold].ctrlReg & ~UI_X100_MSK;
			wt[SHORT_Threshold].inc = 10;
			wt[SHORT_Threshold].min = 40;
			wt[SHORT_Threshold].max = 30000;



			wt[P_Rated].ctrlReg = wt[P_Rated].ctrlReg & ~UI_X100_MSK;
			wt[P_Rated].inc = 1;
			wt[P_Rated].min = 1;
			wt[P_Rated].max = 30000;


			wt[THRES_Threshold].ctrlReg = wt[THRES_Threshold].ctrlReg & ~UI_X100_MSK;
			wt[THRES_Threshold].inc = 10;
			wt[THRES_Threshold].min = 20;
			wt[THRES_Threshold].max = 30000;



			wt[P_Active].ctrlReg = wt[P_Active].ctrlReg & ~UI_X100_MSK;
			wt[P_Appearance].ctrlReg = wt[P_Appearance].ctrlReg & ~UI_X100_MSK;


			wt[IT].ctrlReg = wt[I1].ctrlReg & ~UI_X100_MSK;
			wt[IR].ctrlReg = wt[IR].ctrlReg & ~UI_X100_MSK;
			wt[IS].ctrlReg = wt[IS].ctrlReg & ~UI_X100_MSK;

		}

		ANA_ADS_Ratio_Update();
	}
}
void DISP_CTChange()
{

	if((*OSRegister[OS_CT_Denom].addr/(*OSRegister[OS_CT_Numer].addr)) >= *OSRegister[OS_CTRatio_Value].addr && wt[DEF_Threshold].inc == 10)
	{
		int16_t minValue = 2;
//		int16_t minValue = (uint16_t)(((float)*OSRegister[OS_CT_Denom].addr) * 0.03 + 0.5);;
//		if(minValue < 2)
//		{
//			minValue = 2;
//		}
		//DEF
		wt[DEF_Threshold].ctrlReg = wt[DEF_Threshold].ctrlReg | UI_X100_MSK;
		wt[DEF_Threshold].inc = 1;
		wt[DEF_Threshold].min = 1;
		if(wt[DEF_Threshold].setValue <= wt[DEF_Threshold].min)
		{
		//	wt[DEF_Threshold].min = minValue * 4;
			wt[DEF_Threshold].min = minValue;
			wt[DEF_Threshold].setValue = wt[DEF_Threshold].min;
		}
		else
		{
		//	wt[DEF_Threshold].min = minValue * 4;
			wt[DEF_Threshold].min = minValue;
			wt[DEF_Threshold].setValue= wt[DEF_Threshold].min + wt[DEF_Threshold].inc ;
		}
		//wt[DEF_Threshold].max = *OSRegister[OS_CT_Denom].addr;
		wt[DEF_Threshold].max = 9999;


		//INV
		wt[INV_Threshold].ctrlReg = wt[INV_Threshold].ctrlReg | UI_X100_MSK;
		wt[INV_Threshold].inc = 1;
	//	wt[INV_Threshold].min = 1;
		if(wt[INV_Threshold].setValue <= wt[INV_Threshold].min)
		{
			wt[INV_Threshold].min = minValue - 1;
			wt[INV_Threshold].setValue = wt[INV_Threshold].min;
		}//
		else
		{
			wt[INV_Threshold].min = minValue - 1;
			wt[INV_Threshold].setValue= wt[INV_Threshold].min + wt[INV_Threshold].inc ;
		}
		wt[INV_Threshold].max = *OSRegister[OS_CT_Denom].addr;


		//UC
		wt[UC_Threshold].ctrlReg = wt[UC_Threshold].ctrlReg | UI_X100_MSK;
		wt[UC_Threshold].inc = 1;
		//wt[UC_Threshold].min = 0;
		if(wt[UC_Threshold].setValue <= wt[UC_Threshold].min)
		{
			wt[UC_Threshold].min = minValue - 1;
			wt[UC_Threshold].setValue = wt[UC_Threshold].min;
 		}
		else
		{
			wt[UC_Threshold].min = minValue - 1;
			wt[UC_Threshold].setValue= wt[UC_Threshold].min + wt[UC_Threshold].inc ;
		}


		//short
		wt[SHORT_Threshold].ctrlReg = wt[SHORT_Threshold].ctrlReg | UI_X100_MSK;
		wt[SHORT_Threshold].inc = 1;
	//	wt[SHORT_Threshold].min = 1;
		if(wt[SHORT_Threshold].setValue <= wt[SHORT_Threshold].min)
		{
			wt[SHORT_Threshold].min = minValue - 1;
			wt[SHORT_Threshold].setValue = wt[SHORT_Threshold].min;
		}
		else
		{
			wt[SHORT_Threshold].min = minValue - 1;
			wt[SHORT_Threshold].setValue= wt[SHORT_Threshold].min + wt[SHORT_Threshold].inc ;
		}
		wt[SHORT_Threshold].max = *OSRegister[OS_CT_Denom].addr;


		//starting time
		wt[THRES_Threshold].ctrlReg = wt[THRES_Threshold].ctrlReg | UI_X100_MSK;
		wt[THRES_Threshold].inc = 1;
	//	wt[THRES_Threshold].min = 1;
		if(wt[THRES_Threshold].setValue <= minValue)
		{
			wt[THRES_Threshold].min = minValue;
			wt[THRES_Threshold].setValue = wt[THRES_Threshold].min;
		}
		else
		{
			wt[THRES_Threshold].min = minValue;
			wt[THRES_Threshold].setValue= wt[THRES_Threshold].min + wt[THRES_Threshold].inc ;
		}
		wt[THRES_Threshold].max = *OSRegister[OS_CT_Denom].addr;



		wt[P_Rated].ctrlReg = wt[P_Rated].ctrlReg | UI_X100_MSK;
		wt[P_Rated].inc = 1;
		wt[P_Rated].min = 1;
		wt[P_Rated].max = 4200;
		wt[P_Rated].setValue = wt[P_Rated].min;


		wt[P_Active].ctrlReg = wt[P_Active].ctrlReg | UI_X100_MSK;
		wt[P_Appearance].ctrlReg = wt[P_Appearance].ctrlReg | UI_X100_MSK;


		wt[IT].ctrlReg = wt[I1].ctrlReg | UI_X100_MSK;
		wt[IR].ctrlReg = wt[IR].ctrlReg | UI_X100_MSK;
		wt[IS].ctrlReg = wt[IS].ctrlReg | UI_X100_MSK;
	}
	else if((*OSRegister[OS_CT_Denom].addr/(*OSRegister[OS_CT_Numer].addr) < *OSRegister[OS_CTRatio_Value].addr) && wt[DEF_Threshold].inc == 1)
	{

		//DEF
		wt[DEF_Threshold].ctrlReg = wt[DEF_Threshold].ctrlReg & ~UI_X100_MSK;
		wt[DEF_Threshold].inc = 10;
		if(wt[DEF_Threshold].setValue <= wt[DEF_Threshold].min)
		{
			wt[DEF_Threshold].min = 40;
			wt[DEF_Threshold].setValue = wt[DEF_Threshold].min;
		}
		else
		{
			wt[DEF_Threshold].min = 40;
			wt[DEF_Threshold].setValue= wt[DEF_Threshold].min + wt[DEF_Threshold].inc ;
		}
		wt[DEF_Threshold].max = 30000;


		//INV
		wt[INV_Threshold].ctrlReg = wt[INV_Threshold].ctrlReg & ~UI_X100_MSK;
		wt[INV_Threshold].inc = 10;
		if(wt[INV_Threshold].setValue <= wt[INV_Threshold].min)
		{
			wt[INV_Threshold].min = 40;
			wt[INV_Threshold].setValue = wt[INV_Threshold].min;
		}
		else
		{
			wt[INV_Threshold].min = 40;
			wt[INV_Threshold].setValue= wt[INV_Threshold].min + wt[INV_Threshold].inc ;
		}
		wt[INV_Threshold].max = 30000;


		wt[UC_Threshold].ctrlReg = wt[UC_Threshold].ctrlReg & ~UI_X100_MSK;
		wt[UC_Threshold].inc = 10;
		if(wt[UC_Threshold].setValue <= wt[UC_Threshold].min)
		{
			wt[UC_Threshold].min = 40;
			wt[UC_Threshold].setValue = wt[UC_Threshold].min;
		}
		else
		{
			wt[UC_Threshold].min = 40;
			wt[UC_Threshold].setValue= wt[UC_Threshold].min + wt[UC_Threshold].inc ;
		}


		wt[SHORT_Threshold].ctrlReg = wt[SHORT_Threshold].ctrlReg & ~UI_X100_MSK;
		wt[SHORT_Threshold].inc = 10;
		if(wt[SHORT_Threshold].setValue <= wt[SHORT_Threshold].min)
		{
			wt[SHORT_Threshold].min = 40;
			wt[SHORT_Threshold].setValue = wt[SHORT_Threshold].min;
		}
		else
		{
			wt[SHORT_Threshold].min = 40;
			wt[SHORT_Threshold].setValue= wt[SHORT_Threshold].min + wt[SHORT_Threshold].inc ;
		}
		wt[SHORT_Threshold].max = 30000;



		wt[P_Rated].ctrlReg = wt[P_Rated].ctrlReg & ~UI_X100_MSK;
		wt[P_Rated].inc = 1;
		wt[P_Rated].min = 1;
		wt[P_Rated].max = 30000;
		wt[P_Rated].setValue = wt[P_Rated].min;


		wt[THRES_Threshold].ctrlReg = wt[THRES_Threshold].ctrlReg & ~UI_X100_MSK;
		wt[THRES_Threshold].inc = 10;
		if(wt[THRES_Threshold].setValue <= wt[THRES_Threshold].min)
		{
			wt[THRES_Threshold].min = 20;
			wt[THRES_Threshold].setValue = wt[THRES_Threshold].min;
		}
		else
		{
			wt[THRES_Threshold].min = 20;
			wt[THRES_Threshold].setValue= wt[THRES_Threshold].min + wt[THRES_Threshold].inc ;
		}
		wt[THRES_Threshold].max = 30000;



		wt[P_Active].ctrlReg = wt[P_Active].ctrlReg & ~UI_X100_MSK;
		wt[P_Appearance].ctrlReg = wt[P_Appearance].ctrlReg & ~UI_X100_MSK;


		wt[IT].ctrlReg = wt[I1].ctrlReg & ~UI_X100_MSK;
		wt[IR].ctrlReg = wt[IR].ctrlReg & ~UI_X100_MSK;
		wt[IS].ctrlReg = wt[IS].ctrlReg & ~UI_X100_MSK;

	}

	ANA_ADS_Ratio_Update();
}
void SoftReset(void)
{
	//while(QSPI_Buf.Qspi_Command != qspi_idle);

	HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[MOTOR_STATUS], OSRegister[OS_RLY_PRTOECT].value);

	HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[Z_STATUS], OSRegister[OS_RLY_Z].value);
	#define AIRCR_VECTKEY_MASK (0x05FA0000)

	SCB->AIRCR= AIRCR_VECTKEY_MASK |0x04;
}
uint8_t Safety_Test(void)
{

	//if(*OSRegister[OS_Current_MAX].addr  > 0)
	{
		if(HAL_GPIO_ReadPin(RLY2C_GPIO_Port, RLY2C_Pin) == GPIO_PIN_SET)
		{
			return ERR;
		}
		else if(HAL_GPIO_ReadPin(GPIOE, RLY1C_0_Pin) == GPIO_PIN_SET)
		{
			return ERR;
		}
		else if(HAL_GPIO_ReadPin(GPIOE, RLY1C_1_Pin) == GPIO_PIN_SET)
		{
			return ERR;
		}
		else if(HAL_GPIO_ReadPin(GPIOC, RLY1A_1_Pin) == GPIO_PIN_SET)
		{
			return ERR;
		}
		else if(HAL_GPIO_ReadPin(GPIOC, RLY1A_0_Pin) == GPIO_PIN_SET)
		{
			return ERR;
		}
	}


	return noERR;
}
void DISP_Restart(void)
{
	uint8_t resetTest = 0;
	if( *OSRegister[OS_Current_MAX].addr == 0)
	{
		resetFlag = 1;
		Register_Write();
	}
	else
	{
		if(*OSRegister[OS_RESTART].addr == 1 && Safety_Test() == noERR)
		{
			for(uint16_t i = OS_RLY_PRTOECT ; i < OS_RLY_PRTOECT + 5; i ++)
			{
				if(OSRegister[i].value >= ERR)
				{
					resetTest++;
				}
			}
			if(resetTest == 0)
			{
				resetFlag = 1;
				Register_Write();
			}
		}
	}
	*OSRegister[OS_RESTART].addr = 0 ;
//	ELE_LWIP_Reset();
}
void DISP_Restore()
{
	for(uint8_t i  = 0 ; i < 20 ; i ++)
	{
		protectBuf[i].Duration = 0;
		*OSRegister[OS_OC_FAULT + i].addr = 0;
	}
	if(*OSRegister[OS_OC_STATUS].addr == 1) loadPercent = 0;

	startflag = 1;
	reversCnt = 0;
	OSRegister[OS_Relay_Status].value = Relay_idle;




	DISP_Display_Restore();

	DISP_FailSafe();
	// Weak Function for Trip Restore
}

void DISP_Test_9798()
{
    if(OSRegister[OS_MOTOR_STATUS].value == Stopped)
    {
		if(testFlag == 1)
		{
			testFlag = 0;
			HAL_GPIO_WritePin(RLY2C_GPIO_Port, RLY2C_Pin, GPIO_PIN_RESET);
		}
		else
		{
			testFlag = 1;
			HAL_GPIO_WritePin(RLY2C_GPIO_Port, RLY2C_Pin, GPIO_PIN_SET);
		}
    }
}

void DISP_Test_5758()
{
    if(OSRegister[OS_MOTOR_STATUS].value == Stopped)
    {
		if(testFlag == 1)
		{
			testFlag = 0;
			HAL_GPIO_WritePin(GPIOC,RLY1A_1_Pin, GPIO_PIN_RESET);
		}
		else
		{
			testFlag = 1;
			HAL_GPIO_WritePin(GPIOC,RLY1A_1_Pin, GPIO_PIN_SET);
		}
    }
}

void DISP_Test_0708()
{


    if(OSRegister[OS_MOTOR_STATUS].value == Stopped)
    {
		if(testFlag == 1)
		{
			testFlag = 0;
			HAL_GPIO_WritePin(GPIOC,RLY1A_0_Pin , GPIO_PIN_RESET);
		}
		else
		{
			testFlag = 1;
			HAL_GPIO_WritePin(GPIOC,RLY1A_0_Pin , GPIO_PIN_SET);
		}
    }

}




void DISP_Event_Return()
{
	Register_Write();
}
void KWH_Write(void)
{
	if(QSPI_Buf.Qspi_Command == qspi_idle)
	{
		aTxBuffer[0] = cur_kwh_addr;
		aTxBuffer[1] = Psum;
		aTxBuffer[2] = Rpsum;
		aTxBuffer[3] = *OSRegister[OS_Remap_12].addr;
		aTxBuffer[4] = *OSRegister[OS_Remap_13].addr;

		aTxBuffer[5] = 0;
		aTxBuffer[6] = 0;
		aTxBuffer[7] = 0;
		aTxBuffer[8] = 0;

		QSPI_Buf.QSPI_addr = (4096 * (qspi_KWH_ADDR + cur_kwh_addr));
		QSPI_Buf.size = 4096;
		QSPI_Buf.Qspi_Command = qspi_KWH;

		HAL_TIM_Base_Start_IT(&htim3);
	}
}
void Register_Write(void)
{

	DISP_CTChange();
	if(resetFlag == 1 && *OSRegister[OS_Current_MAX].addr > 0)
	{
		if(Safety_Test() == ERR)
		{
			resetFlag = 0;
		}
	}
	if(QSPI_Buf.Qspi_Command == qspi_idle)
	{
		for(uint16_t i = 0 ; i < 2048 ; i ++)
		{
			aTxBuffer[i]= *OSRegister[i].addr;
			aTempBuffer[i]= *OSRegister[i].addr;
		}


		QSPI_Buf.QSPI_addr = 4096 * bkflag;
		QSPI_Buf.size = 4096;
		QSPI_Buf.Qspi_Command = qspi_write;
		HAL_TIM_Base_Start_IT(&htim3);
	}
}


void CAL_Write(void)
{
	if(QSPI_Buf.Qspi_Command == qspi_idle)
	{

		aTxBuffer[OS_INIT_TEMP] = INIT_TEMP;
		aTxBuffer[OS_EOCR_Version] = *OSRegister[OS_EOCR_Version].addr;

		for(uint8_t i = 0 ; i < 38 ; i ++)
		{
			aTxBuffer[OS_DEF_R_Gain + i] = *OSRegister[OS_DEF_R_Gain + i].addr;
		}
		for(uint8_t i = 0 ; i < 6 ; i ++)
		{
			aTxBuffer[OS_SERIALNUM0 + i] = *OSRegister[OS_SERIALNUM0 + i].addr;
			aTxBuffer[OS_Modbus_MAC1 + i] = *OSRegister[OS_Modbus_MAC1 + i].addr;
		}

		QSPI_Buf.QSPI_addr = 4096;
		QSPI_Buf.size = 4096;
		QSPI_Buf.Qspi_Command = qspi_write;
		HAL_TIM_Base_Start_IT(&htim3);
	}
}
void DISP_Modbus()
{
	if(wt[MODBUS_TCPRTU].setValue == 0)
	{
		ELE_LWIP_ReInit();
		modbuTcpOn();
	}
	else if(wt[MODBUS_TCPRTU].setValue == 1)
	{
		modbusRTUOn();
	}
}

void DISP_MTR_Reset()
{
	*OSRegister[OS_MTR_LIFE_Min].addr = 0;
	*OSRegister[OS_MTR_LIFE_Hrs].addr = 0;
	*OSRegister[OS_MTR_LIFE_Days].addr = 0;
	*OSRegister[OS_MTR_CNT_Starts].addr = 0;

	Register_Write();
}

void DISP_Factory_Reset()
{

//	ELE_QSPI_Read(4096 * CAL_ADDR, (uint8_t*)aRxBuffer, 4096);
//	for(uint8_t i = 0 ; i < 6 ; i ++)
//	{
//		*OSRegister[OS_SERIALNUM0 + i].addr = aRxBuffer[OS_SERIALNUM0 + i];
//		*OSRegister[OS_Modbus_MAC1 + i].addr = aRxBuffer[OS_Modbus_MAC1 + i];
//	}

	for(uint16_t i = 0 ; i < 2048 ; i ++)
	{
		if(( OS_DEF_R_Gain > i ||  i > OS_DEF_DL31_intercepte)
				&& (i < OS_Modbus_MAC1 || i > OS_Modbus_MAC6)
				&& (i != OS_EOCR_Version)
				&& (i < OS_SERIALNUM0 || i > OS_SERIALNUM5))
		{

			*OSRegister[i].addr = 0;
		}
	}



	for(uint8_t i = 0 ; i < 203 ; i ++)
	{
		wt[i].setValue = wt[i].defaultValue;
	}

	for(uint8_t i = 0 ; i < 38 ; i ++)
	{
		*OSRegister[OS_R_Gain + i].addr = *OSRegister[OS_DEF_R_Gain + i].addr;
	}
	Psum =  0;
	Rpsum = 0;
	*OSRegister[OS_Remap_13].addr = 0;
	*OSRegister[OS_Remap_12].addr = 0;
	*OSRegister[OS_Active_KWH].addr = 0;
	*OSRegister[OS_Reactive_KWH].addr = 0;

	wt[P_Hours].setValue = 0;
	*OSRegister[OS_Verification].addr = INIT_TEMP;
	*OSRegister[OS_Watchdog].addr = 0;

	*OSRegister[OS_CTRatio_Value].addr = 20;
	Network_SAVE();
	DISP_MTR_Reset();
	DISP_CTChange();
	DISP_CT_Update();
	PT100_INIT();
}

void DISP_TimeSync()
{
//	if(wt[TIME_OnOff].setValue == wt[TIME_OnOff].min)
//	{
//		ELE_SNTP_INIT();
//		sntp_stop();
//	}
//	else
	{
		ELE_SNTP_INIT();
	}
}
void DISP_RTU_BaudRate()
{
	if(wt[RTU_Speed].setValue == 1)
	{
		HAL_UART_DeInit(&huart2);
		HAL_UART_MspDeInit(&huart2);
		ModbusRTUSpeed = 115200;
		MX_USART2_UART_Init();
	}
	else
	{
		HAL_UART_DeInit(&huart2);
		HAL_UART_MspDeInit(&huart2);
		ModbusRTUSpeed= 19200;
		MX_USART2_UART_Init();
	}
	modbusRTUOn();
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
	if(BootLoader == 1)
	{
		SCB->VTOR = 0x08020000;
	}
	else if(BootLoader == 2)
	{
		SCB->VTOR = 0x08010000;
	}
// SCB->VTOR = 0x08010000;
//  SCB_EnableICache();
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_DAC_Init();
  MX_I2C1_Init();
  MX_QUADSPI_Init();
  MX_SPI2_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  MX_TIM8_Init();
  MX_UART8_Init();
 // MX_USART2_UART_Init();
 // MX_LWIP_Init();
  MX_TIM2_Init();
  MX_ADC1_Init();
  MX_TIM7_Init();
  MX_RTC_Init();
  MX_ADC2_Init();
  MX_TIM10_Init();
  MX_TIM3_Init();
  MX_TIM6_Init();
  MX_IWDG_Init();
  /* USER CODE BEGIN 2 */

  ELE_Init();
 // ethernetif_set_link(&gnetif);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */


	if(wt[MODBUS_TCPRTU].setValue == 0)
	{
		ethernetif_set_link(&gnetif);
		if(LwipReinitFlag == 0 && acceptFlag == 0 && ethlinkFlag == 1 && modbusDataFlag == 0)
		{
		  MX_LWIP_Process();
		  eMBPoll();
		}
	}
	else
	{
	  // [수정] 리부트 없는 강력한 통신 복구: USART2 하드웨어 모듈 강제 리셋
	  static uint32_t de_high_start_tick = 0;
	  uint8_t hardware_error = 0;

	  // 1. 하드웨어 고착 및 에러 감시
	  // A. DE 핀 고착 (0.5초 이상 점유)
	  if (HAL_GPIO_ReadPin(DE_485_GPIO_Port, DE_485_Pin) == GPIO_PIN_SET)
	  {
		  if (de_high_start_tick == 0) de_high_start_tick = HAL_GetTick();
		  if (HAL_GetTick() - de_high_start_tick > 500) hardware_error = 1;
	  }
	  else de_high_start_tick = 0;

	  // B. UART 에러 플래그 감시
	  if (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_ORE) || __HAL_UART_GET_FLAG(&huart2, UART_FLAG_NE) || 
          __HAL_UART_GET_FLAG(&huart2, UART_FLAG_FE) || __HAL_UART_GET_FLAG(&huart2, UART_FLAG_PE))
	  {
		  hardware_error = 1;
	  }

	  // 2. 에러 발생 시 '하드웨어 강제 리셋' 실행 (리부트 없음)
	  if (hardware_error)
	  {
		  de_high_start_tick = 0;
		  HAL_GPIO_WritePin(DE_485_GPIO_Port, DE_485_Pin, GPIO_PIN_RESET); // 즉시 버스 점유 해제
		  
		  eMBDisable(); // Modbus 중지
		  
		  // [수정] RCC FORCE_RESET 제거: HAL_Delay(10) 중 TIM8 ISR이 실행되어
		  // SPI DMA 버스에 간섭 → ADC 0 현상 유발 가능. 에러 플래그 클리어만 수행.
		  (void)huart2.Instance->RDR;  // ORE 플래그 클리어 (DR 읽기)
		  __HAL_UART_CLEAR_IT(&huart2, UART_CLEAR_OREF | UART_CLEAR_NEF | UART_CLEAR_FEF | UART_CLEAR_PEF);
		  HAL_UART_DeInit(&huart2);
		  MX_USART2_UART_Init();
		  __HAL_UART_ENABLE_IT(&huart2, UART_IT_RXNE);
		  
		  eMBEnable(); // Modbus 재시작
	  }
	  
	  // 3. 논리적 고착 감시 (10초간 무응답 시 가벼운 초기화)
	  static uint32_t last_mb_ok_tick = 0;
	  uint32_t now = HAL_GetTick();
	  
	  if (modbusDataFlag != 0) {
		  last_mb_ok_tick = now;
	  }
	  if (last_mb_ok_tick == 0) last_mb_ok_tick = now;

	  if (now > 30000 && (now - last_mb_ok_tick > 10000))
	  {
		  HAL_GPIO_WritePin(DE_485_GPIO_Port, DE_485_Pin, GPIO_PIN_RESET);
		  eMBDisable();
		  HAL_UART_DeInit(&huart2);
		  MX_USART2_UART_Init();
		  __HAL_UART_ENABLE_IT(&huart2, UART_IT_RXNE);
		  eMBEnable();
		  last_mb_ok_tick = now;
	  }

	  // 4. Modbus RTU Poll 처리
	  static uint32_t last_rtu_poll = 0;
	  if(now - last_rtu_poll >= 2 && modbusDataFlag == 0)
	  {
		  eMBPoll();
		  last_rtu_poll = now;
	  }
	}
	lwipWatchDog = 0;
	IWDG->KR = 0xAAAA;
	//HAL_Delay(1);
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();
  __HAL_RCC_LSEDRIVE_CONFIG(RCC_LSEDRIVE_LOW);
  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
  /** Initializes the CPU, AHB and APB busses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE|RCC_OSCILLATORTYPE_LSE|RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.LSEState = RCC_LSE_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 200;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB busses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_6) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_RTC|RCC_PERIPHCLK_USART2
                              |RCC_PERIPHCLK_UART8|RCC_PERIPHCLK_I2C1;
  PeriphClkInitStruct.RTCClockSelection = RCC_RTCCLKSOURCE_LSE;
  PeriphClkInitStruct.Usart2ClockSelection = RCC_USART2CLKSOURCE_PCLK1;
  PeriphClkInitStruct.Uart8ClockSelection = RCC_UART8CLKSOURCE_PCLK1;
  PeriphClkInitStruct.I2c1ClockSelection = RCC_I2C1CLKSOURCE_PCLK1;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_MultiModeTypeDef multimode = {0};
  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */
  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.ScanConvMode = ADC_SCAN_ENABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
  hadc1.Init.ExternalTrigConv = ADC_EXTERNALTRIGCONV_T2_TRGO;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion = 3;
  hadc1.Init.DMAContinuousRequests = ENABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SEQ_CONV;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure the ADC multi-mode
  */
  multimode.Mode = ADC_DUALMODE_REGSIMULT;
  multimode.DMAAccessMode = ADC_DMAACCESSMODE_2;
  multimode.TwoSamplingDelay = ADC_TWOSAMPLINGDELAY_10CYCLES;
  if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_VREFINT;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Rank = ADC_REGULAR_RANK_2;
  sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Rank = ADC_REGULAR_RANK_3;
  sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief ADC2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC2_Init(void)
{

  /* USER CODE BEGIN ADC2_Init 0 */

  /* USER CODE END ADC2_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC2_Init 1 */

  /* USER CODE END ADC2_Init 1 */
  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc2.Instance = ADC2;
  hadc2.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  hadc2.Init.Resolution = ADC_RESOLUTION_12B;
  hadc2.Init.ScanConvMode = ADC_SCAN_ENABLE;
  hadc2.Init.ContinuousConvMode = DISABLE;
  hadc2.Init.DiscontinuousConvMode = DISABLE;
  hadc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc2.Init.NbrOfConversion = 3;
  hadc2.Init.DMAContinuousRequests = ENABLE;
  hadc2.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc2) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_3;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_56CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_4;
  sConfig.Rank = ADC_REGULAR_RANK_2;
  sConfig.SamplingTime = ADC_SAMPLETIME_56CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_6;
  sConfig.Rank = ADC_REGULAR_RANK_3;
  sConfig.SamplingTime = ADC_SAMPLETIME_56CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC2_Init 2 */

  /* USER CODE END ADC2_Init 2 */

}

/**
  * @brief DAC Initialization Function
  * @param None
  * @retval None
  */
static void MX_DAC_Init(void)
{

  /* USER CODE BEGIN DAC_Init 0 */

  /* USER CODE END DAC_Init 0 */

  DAC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN DAC_Init 1 */

  /* USER CODE END DAC_Init 1 */
  /** DAC Initialization
  */
  hdac.Instance = DAC;
  if (HAL_DAC_Init(&hdac) != HAL_OK)
  {
    Error_Handler();
  }
  /** DAC channel OUT2 config
  */
  sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  if (HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DAC_Init 2 */

  /* USER CODE END DAC_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x00C0EAFF;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }
  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief QUADSPI Initialization Function
  * @param None
  * @retval None
  */
static void MX_QUADSPI_Init(void)
{

  /* USER CODE BEGIN QUADSPI_Init 0 */

  /* USER CODE END QUADSPI_Init 0 */

  /* USER CODE BEGIN QUADSPI_Init 1 */

  /* USER CODE END QUADSPI_Init 1 */
  /* QUADSPI parameter configuration*/
  hqspi.Instance = QUADSPI;
  hqspi.Init.ClockPrescaler = 2-1;
  hqspi.Init.FifoThreshold = 4;
  hqspi.Init.SampleShifting = QSPI_SAMPLE_SHIFTING_NONE;
  hqspi.Init.FlashSize = 20-1;
  hqspi.Init.ChipSelectHighTime = QSPI_CS_HIGH_TIME_2_CYCLE;
  hqspi.Init.ClockMode = QSPI_CLOCK_MODE_0;
  hqspi.Init.FlashID = QSPI_FLASH_ID_2;
  hqspi.Init.DualFlash = QSPI_DUALFLASH_DISABLE;
  if (HAL_QSPI_Init(&hqspi) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN QUADSPI_Init 2 */

  /* USER CODE END QUADSPI_Init 2 */

}

/**
  * @brief RTC Initialization Function
  * @param None
  * @retval None
  */
static void MX_RTC_Init(void)
{

  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef sDate = {0};

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */
  /** Initialize RTC Only
  */
  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN Check_RTC_BKUP */
  if(HAL_RTCEx_BKUPRead(&hrtc, RTC_BKP_DR1) != 0xF022)
  {
  /* USER CODE END Check_RTC_BKUP */

  /** Initialize RTC and set the Time and Date
  */
  sTime.Hours = 0x0;
  sTime.Minutes = 0x0;
  sTime.Seconds = 0x0;
  sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  sTime.StoreOperation = RTC_STOREOPERATION_RESET;
  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BCD) != HAL_OK)
  {
    Error_Handler();
  }
  sDate.WeekDay = RTC_WEEKDAY_MONDAY;
  sDate.Month = RTC_MONTH_JANUARY;
  sDate.Date = 0x1;
  sDate.Year = 0x20;

  if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BCD) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */

  	  HAL_RTCEx_BKUPWrite(&hrtc, RTC_BKP_DR1, 0xF022);
  }

  /* USER CODE END RTC_Init 2 */

}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi2.Init.NSS = SPI_NSS_HARD_OUTPUT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_4;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 7;
  hspi2.Init.CRCLength = SPI_CRC_LENGTH_DATASIZE;
  hspi2.Init.NSSPMode = SPI_NSS_PULSE_DISABLE;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 20000-1;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 100-1;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 20000-1;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 50-1;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_Encoder_InitTypeDef sConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 0;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 54000-1;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  sConfig.EncoderMode = TIM_ENCODERMODE_TI12;
  sConfig.IC1Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC1Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC1Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC1Filter = 0;
  sConfig.IC2Polarity = TIM_ICPOLARITY_RISING;
  sConfig.IC2Selection = TIM_ICSELECTION_DIRECTTI;
  sConfig.IC2Prescaler = TIM_ICPSC_DIV1;
  sConfig.IC2Filter = 0;
  if (HAL_TIM_Encoder_Init(&htim4, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */

}

/**
  * @brief TIM5 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM5_Init(void)
{

  /* USER CODE BEGIN TIM5_Init 0 */

  /* USER CODE END TIM5_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM5_Init 1 */

  /* USER CODE END TIM5_Init 1 */
  htim5.Instance = TIM5;
  htim5.Init.Prescaler = 0;
  htim5.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim5.Init.Period = 4-1;
  htim5.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim5.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_PWM_Init(&htim5) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim5, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 3-1;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim5, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM5_Init 2 */

  /* USER CODE END TIM5_Init 2 */
  HAL_TIM_MspPostInit(&htim5);

}

/**
  * @brief TIM6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM6_Init(void)
{

  /* USER CODE BEGIN TIM6_Init 0 */

  /* USER CODE END TIM6_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  htim6.Instance = TIM6;
  htim6.Init.Prescaler = 20000-1;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = 500-1;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM6_Init 2 */

  /* USER CODE END TIM6_Init 2 */

}

/**
  * @brief IWDG Initialization Function
  * @param None
  * @retval None
  */
static void MX_IWDG_Init(void)
{

  /* USER CODE BEGIN IWDG_Init 0 */

  /* USER CODE END IWDG_Init 0 */

  /* USER CODE BEGIN IWDG_Init 1 */

  /* USER CODE END IWDG_Init 1 */
  IWDG->KR = 0x5555;   // Enable access to PR and RLR registers
  IWDG->PR = 0x06;     // Prescaler: 256 (32kHz / 256 = 125Hz)
  IWDG->RLR = 625;     // Reload: 625 (625 / 125Hz = 5 seconds)
  IWDG->KR = 0xAAAA;   // Refresh
  IWDG->KR = 0xCCCC;   // Start IWDG
  /* USER CODE BEGIN IWDG_Init 2 */

  /* USER CODE END IWDG_Init 2 */

}

/**
  * @brief TIM7 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM7_Init(void)
{

  /* USER CODE BEGIN TIM7_Init 0 */

  /* USER CODE END TIM7_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM7_Init 1 */

  /* USER CODE END TIM7_Init 1 */
  htim7.Instance = TIM7;
  htim7.Init.Prescaler = 20000-1;
  htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim7.Init.Period = 50-1;
  htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim7) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim7, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM7_Init 2 */

  /* USER CODE END TIM7_Init 2 */

}

/**
  * @brief TIM8 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM8_Init(void)
{

  /* USER CODE BEGIN TIM8_Init 0 */

  /* USER CODE END TIM8_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM8_Init 1 */

  /* USER CODE END TIM8_Init 1 */
  htim8.Instance = TIM8;
  htim8.Init.Prescaler = 0;
  htim8.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim8.Init.Period = 51-1;
  htim8.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim8.Init.RepetitionCounter = 512-1;
  htim8.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim8) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim8, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim8) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim8, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 26-1;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim8, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.BreakFilter = 0;
  sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
  sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
  sBreakDeadTimeConfig.Break2Filter = 0;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim8, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM8_Init 2 */

  /* USER CODE END TIM8_Init 2 */
  HAL_TIM_MspPostInit(&htim8);

}

/**
  * @brief TIM10 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM10_Init(void)
{

  /* USER CODE BEGIN TIM10_Init 0 */

  /* USER CODE END TIM10_Init 0 */

  /* USER CODE BEGIN TIM10_Init 1 */

  /* USER CODE END TIM10_Init 1 */
  htim10.Instance = TIM10;
  htim10.Init.Prescaler = 0;
  htim10.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim10.Init.Period = 0;
  htim10.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim10.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim10) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM10_Init 2 */

  /* USER CODE END TIM10_Init 2 */

}

/**
  * @brief UART8 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UART8_Init(void)
{

  /* USER CODE BEGIN UART8_Init 0 */

  /* USER CODE END UART8_Init 0 */

  /* USER CODE BEGIN UART8_Init 1 */

  /* USER CODE END UART8_Init 1 */
  huart8.Instance = UART8;
  huart8.Init.BaudRate = 115200;
  huart8.Init.WordLength = UART_WORDLENGTH_8B;
  huart8.Init.StopBits = UART_STOPBITS_1;
  huart8.Init.Parity = UART_PARITY_NONE;
  huart8.Init.Mode = UART_MODE_TX_RX;
  huart8.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart8.Init.OverSampling = UART_OVERSAMPLING_16;
  huart8.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart8.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart8) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART8_Init 2 */

  /* USER CODE END UART8_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  if(wt[RTU_Speed].setValue == 1)
  {
	  ModbusRTUSpeed = 115200;
  }
  else
  {
	  ModbusRTUSpeed= 19200;
  }
	huart2.Init.BaudRate = ModbusRTUSpeed;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_RXOVERRUNDISABLE_INIT|UART_ADVFEATURE_DMADISABLEONERROR_INIT;
  huart2.AdvancedInit.OverrunDisable = UART_ADVFEATURE_OVERRUN_DISABLE;
  huart2.AdvancedInit.DMADisableonRxError = UART_ADVFEATURE_DMA_DISABLEONRXERROR;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA2_CLK_ENABLE();
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Stream3_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream3_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream3_IRQn);
  /* DMA1_Stream4_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream4_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream4_IRQn);
  /* DMA2_Stream0_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA2_Stream0_IRQn, 8, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream0_IRQn);
  /* DMA2_Stream2_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, 8, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOE_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, LED_R_Pin|LED_G_Pin|LED_O_Pin|ETH_NRST_Pin
                          |RLY1C_0_Pin|RLY1C_1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, OLED_D7_Pin|OLED_D6_Pin|ADS_NRST_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, OLED_D5_Pin|OLED_D4_Pin|OLED_EN_Pin|OLED_NRW_Pin
                          |OLED_NDC_Pin|OLED_NRES_Pin|OLED_REGVDD_Pin|OLED_SHLC_Pin
                          |OLED_SHLS_Pin|OLED_BS0_Pin|DE_485_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, OLED_NCS_Pin|OLED_BS2_Pin|OLED_BS1_Pin|RLY1A_0_Pin
                          |RLY1A_1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(RLY2C_GPIO_Port, RLY2C_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : ENC_BTN_Pin */
  GPIO_InitStruct.Pin = ENC_BTN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(ENC_BTN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_R_Pin LED_G_Pin LED_O_Pin ETH_NRST_Pin */
  GPIO_InitStruct.Pin = LED_R_Pin|LED_G_Pin|LED_O_Pin|ETH_NRST_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : RLY1C_0_Pin RLY1C_1_Pin */
  GPIO_InitStruct.Pin = RLY1C_0_Pin|RLY1C_1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : I0_Pin I1_Pin */
  GPIO_InitStruct.Pin = I0_Pin|I1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);

  /*Configure GPIO pins : OLED_D7_Pin OLED_D6_Pin ADS_NRST_Pin */
  GPIO_InitStruct.Pin = OLED_D7_Pin|OLED_D6_Pin|ADS_NRST_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : OLED_D5_Pin OLED_D4_Pin DE_485_Pin */
  GPIO_InitStruct.Pin = OLED_D5_Pin|OLED_D4_Pin|DE_485_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : OLED_EN_Pin OLED_NRW_Pin OLED_NDC_Pin OLED_REGVDD_Pin */
  GPIO_InitStruct.Pin = OLED_EN_Pin|OLED_NRW_Pin|OLED_NDC_Pin|OLED_REGVDD_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : OLED_NRES_Pin OLED_SHLC_Pin OLED_SHLS_Pin OLED_BS0_Pin */
  GPIO_InitStruct.Pin = OLED_NRES_Pin|OLED_SHLC_Pin|OLED_SHLS_Pin|OLED_BS0_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /*Configure GPIO pins : OLED_NCS_Pin OLED_BS1_Pin RLY1A_0_Pin RLY1A_1_Pin */
  GPIO_InitStruct.Pin = OLED_NCS_Pin|OLED_BS1_Pin|RLY1A_0_Pin|RLY1A_1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : OLED_BS2_Pin */
  GPIO_InitStruct.Pin = OLED_BS2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(OLED_BS2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : PA10 */
  GPIO_InitStruct.Pin = GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF10_OTG_FS;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : RLY2C_Pin */
  GPIO_InitStruct.Pin = RLY2C_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(RLY2C_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : ADS_NDR_Pin */
  GPIO_InitStruct.Pin = ADS_NDR_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(ADS_NDR_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI2_IRQn, 8, 0);
  HAL_NVIC_EnableIRQ(EXTI2_IRQn);

}

/* USER CODE BEGIN 4 */
void Serial_MAC_Check(void)
{

	for(uint8_t i = 0 ; i < 6 ; i ++)
	{
		rt[SERIAL_NUMBER].text[4 + (i * 2)] = (uint8_t)(*OSRegister[OS_SERIALNUM0 + (i)].addr >> 8);
		rt[SERIAL_NUMBER].text[5 + (i * 2)] = (uint8_t)(*OSRegister[OS_SERIALNUM0 + (i)].addr & 0b0000000001111111);
	}
	sprintf(&rt[MAC_ADDR].text[10], "%X", (uint8_t)(*OSRegister[OS_Modbus_MAC4].addr & 0b0000000000001111));
	rt[MAC_ADDR].text[11] = 0x3A;
	sprintf(&rt[MAC_ADDR].text[12], "%X", (uint8_t)(*OSRegister[OS_Modbus_MAC5].addr >>4 ));
	sprintf(&rt[MAC_ADDR].text[13], "%X", (uint8_t)(*OSRegister[OS_Modbus_MAC5].addr & 0b0000000000001111));
	sprintf(&rt[MAC_ADDR].text[14], "%X", (uint8_t)(*OSRegister[OS_Modbus_MAC6].addr >> 4));
	sprintf(&rt[MAC_ADDR].text[15], "%X", (uint8_t)(*OSRegister[OS_Modbus_MAC6].addr & 0b0000000000001111));

	*OSRegister[OS_EOCR_Version].addr = ELE_VERSION;
}
void RMII_CLK_Init(void)
{
	HAL_GPIO_WritePin(GPIOE,ETH_NRST_Pin,GPIO_PIN_SET);
//	HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_1);
//	HAL_TIM_Base_Start(&htim5);
}

void DISPLAY_Init(void){
	HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
	cLCD_Init();
	DISP_Init();
}
void LED_Operator(void)
{

	switch(OSRegister[OS_MOTOR_STATUS].value)
	{
	case Stopped:
		HAL_GPIO_WritePin(GPIOE, LED_R_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOE, LED_G_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, LED_O_Pin, GPIO_PIN_RESET);
		break;
	case Starting:
		HAL_GPIO_WritePin(GPIOE, LED_R_Pin,GPIO_PIN_RESET);
		HAL_GPIO_TogglePin(GPIOE, LED_G_Pin);
		HAL_GPIO_WritePin(GPIOE, LED_O_Pin, GPIO_PIN_RESET);
		break;
	case Running:
		HAL_GPIO_WritePin(GPIOE, LED_R_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, LED_G_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOE, LED_O_Pin, GPIO_PIN_RESET);
		break;
	case Overloading:
		HAL_GPIO_WritePin(GPIOE, LED_R_Pin,GPIO_PIN_RESET);
		HAL_GPIO_TogglePin(GPIOE, LED_O_Pin);
		HAL_GPIO_WritePin(GPIOE, LED_G_Pin, GPIO_PIN_RESET);
		break;
	}

	if(OSRegister[OS_Relay_Status].value == Relay_Tripped)
	{
		HAL_GPIO_WritePin(GPIOE, LED_O_Pin, GPIO_PIN_SET);
	}
//	HAL_GPIO_TogglePin(GPIOE, LED_O_Pin|LED_R_Pin|LED_G_Pin);
}
void ELE_SNTP_INIT(void)
{
	ip_addr_t ELE_sntp;
	char temp[16];


	if(*OSRegister[OS_SNTP_IP1].addr == 0 || *OSRegister[OS_SNTP_IP2].addr == 0)
	{
		sprintf(temp,"%03d.%03d.%03d.%03d",203,248,240,103);
	}
	else
	{
		sprintf(temp,"%03d.%03d.%03d.%03d",*OSRegister[OS_SNTP_IP1].addr,*OSRegister[OS_SNTP_IP2].addr,*OSRegister[OS_SNTP_IP3].addr,*OSRegister[OS_SNTP_IP4].addr);
	}
	ELE_sntp.addr = inet_addr(temp);
	sntp_setserver(0, &ELE_sntp);
}

void ELE_Init(void)
{

	ELE_QSPI_Init(hqspi);  //QSPI INIT

	HAL_Delay(100);

	Data_init();  		  //Data INIT




	Network_SAVE();		 //IP BACKUP SAVE

	MX_USART2_UART_Init();
	//OSRegister[OS_Level].value = 5;

	ANA_INIT();			//ADC Init

	HAL_Delay(100);

	RMII_CLK_Init();	//Ethernet Init


	DISPLAY_Init();		//Display Init

	HAL_Delay(100);

	PT100_INIT();
	MX_LWIP_Init();		//LWIP Init

	ModbusInit();		//Modbus Init


//	sntp_init();  //SNTP Init
//	ELE_SNTP_INIT();    //ELE SNTP Init


	DISP_FailSafe();

	TRIP_CHECK_INIT();


	HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
	HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
	wt[TIME_HH].setValue =(int16_t)(sTime.Hours);
	wt[TIME_MM].setValue = (int16_t)(sTime.Minutes);
	wt[TIME_SS].setValue = (int16_t)(sTime.Seconds);

	wt[DATE_DD].setValue = (int16_t)(sDate.Date);
	wt[DATE_MM].setValue = (int16_t)(sDate.Month);
	wt[DATE_YYYY].setValue = (int16_t)(sDate.Year);



	DISP_VALUE_INIT();

	HAL_TIM_Base_Start_IT(&htim7);	//timer 10ms
	HAL_TIM_Base_Start_IT(&htim6);	//timer 100ms

}
void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{

//	if (flagADSDMA == 1)
//	{
		ANA_ADS_Update();
//		flagADSDMA = 0;
//	}


}
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{

	if(GPIO_Pin == ENC_BTN_Pin)
	{
		isPressed = HAL_GPIO_ReadPin(ENC_BTN_GPIO_Port, ENC_BTN_Pin) ^ 0x01;
	}

}
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
	if(hadc->Instance == ADC1)
	{
		ANA_ADC_Update();
		//LED_Operator();
	}

}

void HAL_ADC_ErrorCallback(ADC_HandleTypeDef* hadc)
{
	if(hadc->Instance == ADC1 || hadc->Instance == ADC2)
	{
		HAL_ADC_Stop_DMA(hadc);
	}
}

void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
	if(hspi->Instance == SPI2)
	{
		HAL_SPI_DMAStop(hspi);

		// [수정 2] 에러 발생 시 보호 로직 변수 강제 초기화 (LED 고착 방지)
		extern uint8_t invFlag;
		invFlag = 0;
		for(int i=0; i<30; i++) {
			extern protect_buffer protectBuf[];
			protectBuf[i].Duration = 0;
		}

		hspi->State = HAL_SPI_STATE_READY;
		hspi->ErrorCode = HAL_SPI_ERROR_NONE;
		__HAL_SPI_CLEAR_OVRFLAG(hspi);
	}
}

void ELE_RUN_Check(void)
{
	static uint16_t ELEcnt = 0;

	if(ELEcnt >= 3599)
	{
		if(*OSRegister[OS_EOCR_RUN_Hour].addr > 24)
		{
			*OSRegister[OS_EOCR_RUN_Hour].addr = 0;
			*OSRegister[OS_EOCR_RUN_day].addr = *OSRegister[OS_EOCR_RUN_day].addr + 1;
		}
		else
		{
			*OSRegister[OS_EOCR_RUN_Hour].addr = *OSRegister[OS_EOCR_RUN_Hour].addr + 1;
		}
		ELEcnt = 0;
		Register_Write();
	}
	else
	{
		ELEcnt++;
	}
}
uint8_t B2D(uint8_t byte)
{
  uint8_t low, high;
  low = byte & 0x0F;
  high = ((byte >> 4) & 0x0F) * 10;
  return high + low;
}

uint8_t D2B(uint8_t byte)
{
    return ((byte/10)<<4) + (byte%10);
}

void HAL_QSPI_CmdCpltCallback(QSPI_HandleTypeDef *hqspi)
{
  CmdCplt++;
}

void HAL_QSPI_RxCpltCallback(QSPI_HandleTypeDef *hqspi)
{
  RxCplt++;
}

void HAL_QSPI_TxCpltCallback(QSPI_HandleTypeDef *hqspi)
{
  TxCplt++;
}

void HAL_QSPI_StatusMatchCallback(QSPI_HandleTypeDef *hqspi)
{
  StatusMatch++;
}


void Relay_Operation(void)
{
	static uint8_t ARMcnt = 0;

	if(testFlag == 0)
	{
		if(OSRegister[OS_RLY_PRTOECT].value >= ERR)
		{
			HAL_GPIO_WritePin(RLY2C_GPIO_Port, RLY2C_Pin, GPIO_PIN_SET);
		}
		else
		{
			HAL_GPIO_WritePin(RLY2C_GPIO_Port, RLY2C_Pin, GPIO_PIN_RESET);
		}

		if(*OSRegister[OS_ALR_STATUS].addr > 0)
		{
			if(OSRegister[OS_RLY_ARM].value >= ERR)
			{
				if(*OSRegister[OS_ALR_MODE].addr == 0)
				{
					HAL_GPIO_WritePin(GPIOC,RLY1A_0_Pin , GPIO_PIN_SET);
				}
				else if(*OSRegister[OS_ALR_MODE].addr == 1)
				{
					HAL_GPIO_WritePin(GPIOC,RLY1A_0_Pin , GPIO_PIN_RESET);
				}
				else
				{
					if(ARMcnt >200)
					{
						HAL_GPIO_TogglePin(GPIOC, RLY1A_0_Pin);
						ARMcnt = 0;
					}
					else
					{
						ARMcnt ++;
					}
				}
			}
			else
			{
				if(*OSRegister[OS_ALR_MODE].addr == 1)
				{
					HAL_GPIO_WritePin(GPIOC,RLY1A_0_Pin , GPIO_PIN_SET);
				}
				else
				{
					HAL_GPIO_WritePin(GPIOC,RLY1A_0_Pin , GPIO_PIN_RESET);
				}
			}
		}
		else
		{
			HAL_GPIO_WritePin(GPIOC,RLY1A_0_Pin , GPIO_PIN_RESET);
		}

		if(OSRegister[OS_RLY_Z].value >= ERR)
		{
			HAL_GPIO_WritePin(GPIOC,RLY1A_1_Pin, GPIO_PIN_SET);
		}
		else HAL_GPIO_WritePin(GPIOC,RLY1A_1_Pin, GPIO_PIN_RESET);



		if(OSRegister[OS_RLY_LOGIC0].value >= ERR)
		{
			HAL_GPIO_WritePin(GPIOE,RLY1C_0_Pin, GPIO_PIN_SET);
		}
		else HAL_GPIO_WritePin(GPIOE,RLY1C_0_Pin, GPIO_PIN_RESET);

		if(OSRegister[OS_RLY_LOGIC1].value >= ERR)
		{
			HAL_GPIO_WritePin(GPIOE,RLY1C_1_Pin, GPIO_PIN_SET);
		}
		else HAL_GPIO_WritePin(GPIOE,RLY1C_1_Pin, GPIO_PIN_RESET);
	}

}


void Data_Copy(void)
{
	for(uint16_t i = 0 ; i < 2048 ; i ++)
	{
		if(( OS_DEF_R_Gain > i ||  i > OS_DEF_DL31_intercepte)
				&& (i < OS_Modbus_MAC1 || i > OS_Modbus_MAC6)
				&& (i != OS_EOCR_Version)
				&& (i < OS_SERIALNUM0 || i > OS_SERIALNUM5))
		{

			*OSRegister[i].addr = aRxBuffer[i];
		}
	}


	for(uint16_t i = 0 ; i < 2048 ; i ++)
	{
		if(notflashBuf[i] < 0) break;
		else *OSRegister[notflashBuf[i]].addr = 0;

	}
	uint16_t Ktemp[8] = {0};
	uint16_t qspi_start_step = 0;
	uint16_t qspi_cnt_step = 0;
	uint16_t qspi_end_step = 0;

	for(uint16_t i = 0; i < POWER_NBR; i ++)
	{
		ELE_QSPI_Read((4096 * (qspi_KWH_ADDR + i)), (uint8_t*)Ktemp, 16);
		if(Ktemp[0] != 0xFFFF)
		{
			qspi_start_step = i;
			qspi_cnt_step++;
			break;
		}
	}

	for(uint16_t i = qspi_start_step ; i < (POWER_NBR); i ++)
	{
		ELE_QSPI_Read((4096 * (qspi_KWH_ADDR + i)), (uint8_t*)Ktemp, 16);
		if(Ktemp[0] == 0xFFFF)
		{
			qspi_end_step = i;
			break;
		}
	}



	if(qspi_cnt_step == 0)
	{
		Psum = 0;
		Rpsum = 0;
		cur_kwh_addr = 0;
		*OSRegister[OS_Active_KWH].addr = 0;
		*OSRegister[OS_Reactive_KWH].addr = 0;

		*OSRegister[OS_Remap_12].addr = 0;
		*OSRegister[OS_Remap_13].addr = 0;

	}
	else
	{

		if(qspi_end_step == 0)
		{
			ELE_QSPI_Read((4096 * (qspi_KWH_ADDR + (POWER_NBR))), (uint8_t*)Ktemp, 16);
		}
		else
		{
			ELE_QSPI_Read((4096 * (qspi_KWH_ADDR + (qspi_end_step - 1))), (uint8_t*)Ktemp, 16);
		}

		cur_kwh_addr = Ktemp[0];
		Psum = Ktemp[1];
		Rpsum = Ktemp[2];
		*OSRegister[OS_Active_KWH].addr = Ktemp[1];
		*OSRegister[OS_Reactive_KWH].addr = Ktemp[2];
		*OSRegister[OS_Remap_12].addr = Ktemp[3];
		*OSRegister[OS_Remap_13].addr = Ktemp[4];

		if(cur_kwh_addr > 500 ||  Ktemp[5] > 0 ||  Ktemp[6] > 0 ||  Ktemp[7] > 0)
		{
			for(uint8_t i = 0 ; i < 10 ; i ++)
			{
				ELE_QSPI_Read((4096 * (qspi_KWH_ADDR + (qspi_end_step - i))), (uint8_t*)Ktemp, 16);
				if(cur_kwh_addr < 500 ||  Ktemp[5] == 0 ||  Ktemp[6] == 0 ||  Ktemp[7] == 0)
				{
					cur_kwh_addr = Ktemp[0];
					Psum = Ktemp[1];
					Rpsum = Ktemp[2];
					*OSRegister[OS_Active_KWH].addr = Ktemp[1];
					*OSRegister[OS_Reactive_KWH].addr = Ktemp[2];
					*OSRegister[OS_Remap_12].addr = Ktemp[3];
					*OSRegister[OS_Remap_13].addr = Ktemp[4];
					break;
				}
			}
		}
	}

	if(cur_kwh_addr > 500 ||  Ktemp[5] > 0 ||  Ktemp[6] > 0 ||  Ktemp[7] > 0)
	{
		Psum = 0;
		Rpsum = 0;
		cur_kwh_addr = 0;
		*OSRegister[OS_Active_KWH].addr = 0;
		*OSRegister[OS_Reactive_KWH].addr = 0;

		*OSRegister[OS_Remap_12].addr = 0;
		*OSRegister[OS_Remap_13].addr = 0;
	}

}

void Data_init(void)
{
	  ELE_QSPI_Read(4096 * CAL_ADDR, (uint8_t*)aRxBuffer, 4096);
	  Authority_Init();
	  if(aRxBuffer[OS_INIT_TEMP] == INIT_TEMP)
	  {
		*OSRegister[OS_EOCR_Version].addr = aRxBuffer[OS_EOCR_Version];
		for(uint8_t i = 0 ; i < 38 ; i ++)
		{
			*OSRegister[OS_DEF_R_Gain + i].addr = aRxBuffer[OS_DEF_R_Gain + i];
		}
		for(uint8_t i = 0 ; i < 6 ; i ++)
		{
			*OSRegister[OS_SERIALNUM0 + i].addr = aRxBuffer[OS_SERIALNUM0 + i];
			*OSRegister[OS_Modbus_MAC1 + i].addr = aRxBuffer[OS_Modbus_MAC1 + i];
		}


		ELE_QSPI_Read(0, (uint8_t*)aRxBuffer, 4096);

		if(aRxBuffer[OS_Verification] != INIT_TEMP)
		{
			ELE_QSPI_Read(4096 * BACKUP_ADDR, (uint8_t*)aRxBuffer, 4096);
			if(aRxBuffer[OS_Verification] != INIT_TEMP)
			{
				DISP_Factory_Reset();
			}
			else
			{
				Data_Copy();
			}
		}
		else
		{
			Data_Copy();
		}

	  }
	  else
	  {
		ELE_QSPI_Read(4096 * BACKUP_ADDR, (uint8_t*)aRxBuffer, 4096);
		if(aRxBuffer[OS_INIT_TEMP] == INIT_TEMP)
		{
			*OSRegister[OS_EOCR_Version].addr = aRxBuffer[OS_EOCR_Version];
			for(uint8_t i = 0 ; i < 38 ; i ++)
			{
				*OSRegister[OS_DEF_R_Gain + i].addr = aRxBuffer[OS_DEF_R_Gain + i];
			}
			for(uint8_t i = 0 ; i < 6 ; i ++)
			{
				*OSRegister[OS_SERIALNUM0 + i].addr = aRxBuffer[OS_SERIALNUM0 + i];
				*OSRegister[OS_Modbus_MAC1 + i].addr = aRxBuffer[OS_Modbus_MAC1 + i];
			}


			ELE_QSPI_Read(0, (uint8_t*)aRxBuffer, 4096);

			if(aRxBuffer[OS_Verification] != INIT_TEMP)
			{
				ELE_QSPI_Read(4096 * BACKUP_ADDR, (uint8_t*)aRxBuffer, 4096);
				if(aRxBuffer[OS_Verification] != INIT_TEMP)
				{
					DISP_Factory_Reset();
				}
				else
				{
					Data_Copy();
				}
			}
			else
			{
				Data_Copy();
			}
		}
		else
		{
		 CAL_Write();

		 while(QSPI_Buf.Qspi_Command != qspi_idle);

		 DISP_Factory_Reset();
		}

	  }

	  Serial_MAC_Check();

}
void History_Event(uint8_t num)
{
	int16_t intValue , Fraction = 0;
	switch(num)
	{
	case PTT_OC:
		if(wt[DEF_Threshold].ctrlReg & UI_X100_MSK)
		{
			intValue = *OSRegister[OS_Current_MAX].addr;
			Fraction = 0;
		}
		else
		{
			intValue = *OSRegister[OS_Current_MAX].addr / 100;
			Fraction = *OSRegister[OS_Current_MAX].addr % 100;
		}
		break;
	case PTT_UC:
		if(wt[DEF_Threshold].ctrlReg & UI_X100_MSK)
		{
			intValue = *OSRegister[OS_Current_MIN].addr;
			Fraction = 0;
		}
		else
		{
			intValue = *OSRegister[OS_Current_MIN].addr / 100;
			Fraction = *OSRegister[OS_Current_MIN].addr % 100;
		}
		break;
	case PTT_SC:
		if(wt[DEF_Threshold].ctrlReg & UI_X100_MSK)
		{
			intValue = *OSRegister[OS_Current_MAX].addr;
			Fraction = 0;
		}
		else
		{
			intValue = *OSRegister[OS_Current_MAX].addr / 100;
			Fraction = *OSRegister[OS_Current_MAX].addr % 100;
		}
		break;
	case PTT_I_PL:
//		switch(*OSRegister[OS_STATUS_PLI].addr)
//		{
		intValue = *OSRegister[OS_STATUS_PLI].addr;
		break;
	case PTT_I_UB:
		intValue = *OSRegister[OS_CurrentUB].addr /100;
		Fraction = *OSRegister[OS_CurrentUB].addr % 100;
		break;
	case PTT_STALL:
		if(wt[DEF_Threshold].ctrlReg & UI_X100_MSK)
		{
			intValue = *OSRegister[OS_Current_MAX].addr;
			Fraction = 0;
		}
		else
		{
			intValue = *OSRegister[OS_Current_MAX].addr / 100;
			Fraction = *OSRegister[OS_Current_MAX].addr % 100;
		}
		break;
	case PTT_JAM:
		if(wt[DEF_Threshold].ctrlReg & UI_X100_MSK)
		{
			intValue = *OSRegister[OS_Current_MAX].addr;
			Fraction = 0;
		}
		else
		{
			intValue = *OSRegister[OS_Current_MAX].addr / 100;
			Fraction = *OSRegister[OS_Current_MAX].addr % 100;
		}
		break;
	case PTT_EF:
		intValue = *OSRegister[OS_Current_exZI].addr;
		break;
	case PTT_OV:
		intValue = *OSRegister[OS_Voltage_MAX].addr;
		break;
	case PTT_UV:
		intValue = *OSRegister[OS_Voltage_MIN].addr;
		break;
	case PTT_V_PL:
		intValue = *OSRegister[OS_STATUS_PLV].addr;
		break;
	case PTT_V_UB:
		intValue = *OSRegister[OS_Voltage_UB].addr /100;
		Fraction = *OSRegister[OS_Voltage_UB].addr % 100;
		break;
	case PTT_OVF:
		intValue = *OSRegister[OS_Freq].addr;
		break;
	case PTT_OP:
		intValue = *OSRegister[OS_POWER_ACT].addr / 100;
		Fraction = *OSRegister[OS_POWER_ACT].addr % 100;
		break;
	case PTT_UP:
		intValue = *OSRegister[OS_POWER_ACT].addr / 100;
		Fraction = *OSRegister[OS_POWER_ACT].addr % 100;
		break;
	case PTT_OPF:

		intValue = *OSRegister[OS_POWER_F].addr / 100;
		Fraction = *OSRegister[OS_POWER_F].addr % 100;
		break;
	case PTT_UPF:
		intValue = *OSRegister[OS_POWER_F].addr / 100;
		Fraction = *OSRegister[OS_POWER_F].addr % 100;
		break;
	case PTT_RevI:
		intValue = 0;
		Fraction = 0;
		break;
	case PTT_RevV:
		intValue = 0;
		Fraction = 0;
		break;
	}
	wt[EVT3_TYPE].setValue = wt[EVT2_TYPE].setValue;
	wt[EVT3_INT].setValue = wt[EVT2_INT].setValue;
	wt[EVT3_FRACTION].setValue = wt[EVT2_FRACTION].setValue;
	wt[EVT3_HH].setValue = wt[EVT2_HH].setValue;
	wt[EVT3_MM].setValue = wt[EVT2_MM].setValue;
	wt[EVT3_SS].setValue = wt[EVT2_SS].setValue;
	wt[EVT3_YYYY].setValue = wt[EVT2_YYYY].setValue;
	wt[EVT3_MN].setValue = wt[EVT2_MN].setValue;
	wt[EVT3_DD].setValue = wt[EVT2_DD].setValue;
	*OSRegister[OS_EVT3_R].addr = *OSRegister[OS_EVT2_R].addr ;
	*OSRegister[OS_EVT3_S].addr = *OSRegister[OS_EVT2_S].addr ;
	*OSRegister[OS_EVT3_T].addr = *OSRegister[OS_EVT2_T].addr ;
	*OSRegister[OS_EVT3_AP].addr = *OSRegister[OS_EVT2_AP].addr ;
	*OSRegister[OS_EVT3_RP].addr = *OSRegister[OS_EVT2_RP].addr ;
	*OSRegister[OS_EVT3_PF].addr = *OSRegister[OS_EVT2_PF].addr ;
	*OSRegister[OS_EVT3_IL1].addr = *OSRegister[OS_EVT2_IL1].addr ;
	*OSRegister[OS_EVT3_IL2].addr = *OSRegister[OS_EVT2_IL2].addr ;
	*OSRegister[OS_EVT3_IL3].addr = *OSRegister[OS_EVT2_IL3].addr ;
	*OSRegister[OS_EVT3_GND].addr = *OSRegister[OS_EVT2_GND].addr ;





	wt[EVT2_TYPE].setValue = wt[EVT1_TYPE].setValue;
	wt[EVT2_INT].setValue = wt[EVT1_INT].setValue;
	wt[EVT2_FRACTION].setValue = wt[EVT1_FRACTION].setValue;
	wt[EVT2_HH].setValue = wt[EVT1_HH].setValue;
	wt[EVT2_MM].setValue = wt[EVT1_MM].setValue;
	wt[EVT2_SS].setValue = wt[EVT1_SS].setValue;
	wt[EVT2_YYYY].setValue = wt[EVT1_YYYY].setValue;
	wt[EVT2_MN].setValue = wt[EVT1_MN].setValue;
	wt[EVT2_DD].setValue = wt[EVT1_DD].setValue;
	*OSRegister[OS_EVT2_R].addr = *OSRegister[OS_EVT1_R].addr ;
	*OSRegister[OS_EVT2_S].addr = *OSRegister[OS_EVT1_S].addr ;
	*OSRegister[OS_EVT2_T].addr = *OSRegister[OS_EVT1_T].addr ;
	*OSRegister[OS_EVT2_AP].addr = *OSRegister[OS_EVT1_AP].addr ;
	*OSRegister[OS_EVT2_RP].addr = *OSRegister[OS_EVT1_RP].addr ;
	*OSRegister[OS_EVT2_PF].addr = *OSRegister[OS_EVT1_PF].addr ;
	*OSRegister[OS_EVT2_IL1].addr = *OSRegister[OS_EVT1_IL1].addr ;
	*OSRegister[OS_EVT2_IL2].addr = *OSRegister[OS_EVT1_IL2].addr ;
	*OSRegister[OS_EVT2_IL3].addr = *OSRegister[OS_EVT1_IL3].addr ;
	*OSRegister[OS_EVT2_GND].addr = *OSRegister[OS_EVT1_GND].addr ;



	wt[EVT1_TYPE].setValue = num;
	wt[EVT1_INT].setValue = intValue;
	wt[EVT1_FRACTION].setValue = Fraction;


	HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
	HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);

	wt[EVT1_HH].setValue = (int16_t)(sTime.Hours);
	wt[EVT1_MM].setValue = (int16_t)(sTime.Minutes);
	wt[EVT1_SS].setValue = (int16_t)(sTime.Seconds);
	wt[EVT1_YYYY].setValue = 2000 + (int16_t)(sDate.Year);
	wt[EVT1_MN].setValue = (int16_t)(sDate.Month);
	wt[EVT1_DD].setValue = (int16_t)(sDate.Date);
	*OSRegister[OS_EVT1_R].addr = *OSRegister[OS_Voltage_R].addr ;
	*OSRegister[OS_EVT1_S].addr = *OSRegister[OS_Voltage_S].addr ;
	*OSRegister[OS_EVT1_T].addr = *OSRegister[OS_Voltage_T].addr ;
	*OSRegister[OS_EVT1_AP].addr = *OSRegister[OS_POWER_ACT].addr ;
	*OSRegister[OS_EVT1_RP].addr = *OSRegister[OS_POWER_APP].addr ;
	*OSRegister[OS_EVT1_PF].addr = *OSRegister[OS_POWER_F].addr ;
	*OSRegister[OS_EVT1_IL1].addr = *OSRegister[OS_IL1].addr ;
	*OSRegister[OS_EVT1_IL2].addr = *OSRegister[OS_IL2].addr ;
	*OSRegister[OS_EVT1_IL3].addr = *OSRegister[OS_IL3].addr ;
	*OSRegister[OS_EVT1_GND].addr = *OSRegister[OS_Current_exZI].addr ;

	Register_Write();
	DISP_Trip();


}

void LogicFunc(void)
{

	wt[LOGIC_IN1].setValue = *OSRegister[OS_Channel0].addr;
	wt[LOGIC_IN2].setValue = *OSRegister[OS_Channel1].addr;
	wt[LOGIC_OUT1].setValue = OSRegister[OS_RLY_LOGIC0].value;
	wt[LOGIC_OUT2].setValue = OSRegister[OS_RLY_LOGIC1].value;
	*OSRegister[OS_LOGIC_IN1].addr = *OSRegister[OS_Channel0].addr;
	*OSRegister[OS_LOGIC_IN2].addr = *OSRegister[OS_Channel1].addr;
	for(uint8_t i = 0 ; i < 16 ; i ++)
	{
		if(OSRegister[OS_LOGIC0_CMD + (4 * i)].value > LOGIC_END) // Exception
		{
			if(((OSRegister[OS_LOGIC0_CMD + (4 * i)+ 3].value >= 1110 && OSRegister[OS_LOGIC0_CMD + (4 * i)+ 3].value <= 1127)
					  || OSRegister[OS_LOGIC0_CMD + (4 * i)+ 3].value >= 775 || OSRegister[OS_LOGIC0_CMD + (4 * i)+ 3].value <= 776)
					&& (((OSRegister[OS_LOGIC0_CMD + (4 * i)+ 2].value >= 1107 && OSRegister[OS_LOGIC0_CMD + (4 * i)+ 2].value <= 1127)
					  || (OSRegister[OS_LOGIC0_CMD + (4 * i)+ 2].value >= 777 && OSRegister[OS_LOGIC0_CMD + (4 * i)+ 2].value <= 797)))
					&& (((OSRegister[OS_LOGIC0_CMD + (4 * i)+ 1].value >= 1107 && OSRegister[OS_LOGIC0_CMD + (4 * i)+ 1].value <= 1127)
					  || (OSRegister[OS_LOGIC0_CMD + (4 * i)+ 1].value >= 777 && OSRegister[OS_LOGIC0_CMD + (4 * i)+ 1].value <= 797)))

			)
			{
				Logic_Check(OSRegister[OS_LOGIC0_CMD + (4 * i)].value, OSRegister[OS_LOGIC0_CMD + (4 * i)+ 1].value  , OSRegister[OS_LOGIC0_CMD + (4 * i)+ 2].value, OSRegister[OS_LOGIC0_CMD + (4 * i) + 3].value , i);
			}
		}
		else break;
	}

}

void Logic_Check(uint8_t cmd, uint16_t IO0, uint16_t IO1, int16_t result , uint8_t num)
{
	static uint16_t timerBuf[18] = {0};
	//static uint8_t timerFlag[18] = {0};
	uint8_t LogicA, LogicB;

	LogicA = *OSRegister[IO0 - 1].addr;
	LogicB = *OSRegister[IO1 - 1].addr;

	if(LogicA >= 1) LogicA = 1;
	if(LogicB >= 1 && cmd != LOGIC_Timer ) LogicB = 1;
	switch(cmd) //logic
	{
	case LOGIC_AND:
		OSRegister[result - 1].value = LogicA & LogicB;
		break;
	case LOGIC_OR:
		OSRegister[result - 1].value = LogicA | LogicB;
		break;
	case LOGIC_NAND:
		OSRegister[result - 1].value = !(LogicA & LogicB);
		break;
	case LOGIC_NOR:

		OSRegister[result - 1].value = !(LogicA | LogicB);
		break;
	case LOGIC_Timer:
		if(OSRegister[IO1 - 1].value == 0)
		{
			timerBuf[num] = 0;
		}
		if(*OSRegister[IO0 - 1].addr >= 1)
		{
			if(timerBuf[num] <= OSRegister[IO1 - 1].value - 1)
			{
				timerBuf[num]++;
				OSRegister[result - 1].value = LogicA & 0;
			}
			else
			{
				OSRegister[result - 1].value = LogicA & 1;
			}
		}
		else
		{
			timerBuf[num] = 0;
			OSRegister[result - 1].value = LogicA & 0;
		}
		break;
	}

}
void current420(void)
{
	uint32_t cur420out;
	switch(*OSRegister[OS_EOCR_Curloop].addr)
	{
	case 1:
		cur420out = *OSRegister[OS_LOAD_I].addr;
		break;
	case 2:
		cur420out = *OSRegister[OS_LOAD_V].addr;
		break;
	case 3:
		cur420out = *OSRegister[OS_LOAD_ZI].addr;
		break;
	default:
		cur420out = 0;
		break;
	}

	if(*OSRegister[OS_CurrentLoop_Rage].addr == 0) // Max currunt Check
	{
		*OSRegister[OS_Cloop_OUT].addr = 400 + ((float)cur420out/100 * 16);
		*OSRegister[OS_AO1].addr = *OSRegister[OS_Cloop_OUT].addr;
	}
	else
	{
		*OSRegister[OS_Cloop_OUT].addr =  (cur420out * 20);
	}
}

uint8_t AthorityCheck(void)
{
	uint8_t LevelStatus = 0;
	if(*OSRegister[OS_Super].addr == 7805)
	{
		OSRegister[OS_Level].value = 4;
		LevelStatus = Local;
	}
	else if(*OSRegister[OS_Engineer].addr == 5214)
	{
		OSRegister[OS_Level].value = 3;
		LevelStatus = Remote;
	}
	else if(*OSRegister[OS_Admin].addr == 6625)
	{
		OSRegister[OS_Level].value = 2;
		LevelStatus = Remote;
	}
	else
	{
		OSRegister[OS_Level].value = 1;
		LevelStatus = Local;
	}

	return LevelStatus;
}
/* USER CODE END 4 */

 /**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM14 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */
  static uint8_t cnt50ms = 0 , modbusCtn = 0;
  static uint16_t cnt100ms = 0;
  if (htim->Instance ==TIM8)
  {
	  static uint32_t last_spi_update = 0;
	  static uint8_t spi_timeout_count = 0;
	  
	  HAL_StatusTypeDef status = ANA_ADS_SPI_DMA_Start();
	  
	  if (status == HAL_OK)
	  {
		  spi_timeout_count = 0;
		  last_spi_update = HAL_GetTick();
	  }
	  else if (status == HAL_BUSY)
	  {
		  spi_timeout_count++;
		  
		  // SPI가 50ms 이상 BUSY 상태면 강제 리셋 (5회 * 10ms)
		  if (spi_timeout_count >= 5)
		  {
			  // 강력한 하드웨어 리셋
			  HAL_SPI_DMAStop(&hspi2);
			  HAL_DMA_Abort(hspi2.hdmarx);
			  HAL_DMA_Abort(hspi2.hdmatx);
			  
			  CLEAR_BIT(hspi2.Instance->CR1, SPI_CR1_SPE);
			  __HAL_SPI_DISABLE_IT(&hspi2, SPI_IT_TXE | SPI_IT_RXNE | SPI_IT_ERR);
			  CLEAR_BIT(hspi2.Instance->CR2, SPI_CR2_RXDMAEN | SPI_CR2_TXDMAEN);
			  
			  hspi2.State = HAL_SPI_STATE_READY;
			  hspi2.ErrorCode = HAL_SPI_ERROR_NONE;
			  hspi2.RxXferCount = 0;
			  hspi2.TxXferCount = 0;
			  
			  hspi2.hdmarx->State = HAL_DMA_STATE_READY;
			  hspi2.hdmatx->State = HAL_DMA_STATE_READY;
			  
			  SET_BIT(hspi2.Instance->CR1, SPI_CR1_SPE);
			  __HAL_SPI_CLEAR_OVRFLAG(&hspi2);
			  
			  spi_timeout_count = 0;
			  last_spi_update = HAL_GetTick();
			  ANA_ADS_SPI_DMA_Start();
		  }
	  }
	  else
	  {
		  // HAL_ERROR 등 다른 에러
		  HAL_SPI_DMAStop(&hspi2);
		  CLEAR_BIT(hspi2.Instance->CR1, SPI_CR1_SPE);
		  SET_BIT(hspi2.Instance->CR1, SPI_CR1_SPE);
		  __HAL_SPI_CLEAR_OVRFLAG(&hspi2);
		  hspi2.State = HAL_SPI_STATE_READY;
		  hspi2.ErrorCode = HAL_SPI_ERROR_NONE;
		  last_spi_update = HAL_GetTick();
		  ANA_ADS_SPI_DMA_Start();
	  }
	  
	  // [수정] 강제 콜백 호출 제거: D-Cache 미갱신 상태에서 spiRxBuffer를 읽으면
	  // adsCh[].Raw = 0 이 발생함 (RTU + 모터기동 시 UART ISR 폭주로 DMA 완료 콜백 지연 → 오판정).
	  // 20ms 이상 진짜 고착 시에는 콜백 없이 SPI만 리셋 → 다음 TIM8 사이클에서 정상 DMA 처리.
	  uint32_t now = HAL_GetTick();
	  if (hspi2.State == HAL_SPI_STATE_BUSY_TX_RX && last_spi_update > 0)
	  {
		  if (now - last_spi_update > 20)
		  {
			  HAL_SPI_DMAStop(&hspi2);
			  __HAL_SPI_CLEAR_OVRFLAG(&hspi2);
			  hspi2.State         = HAL_SPI_STATE_READY;
			  hspi2.ErrorCode     = HAL_SPI_ERROR_NONE;
			  hspi2.hdmarx->State = HAL_DMA_STATE_READY;
			  hspi2.hdmatx->State = HAL_DMA_STATE_READY;
			  last_spi_update     = 0;
			  // ANA_ADS_Update() 호출 없음: 다음 정상 DMA 사이클에서 처리
		  }
	  }
  }
  else if(htim->Instance ==TIM7) // 10ms TASK
  {
	{
		EFCheck();
		if(cnt50ms >= 4) // Basic EOCR Function
		{
			CurrentCheck();
			VoltageCheck();
			powerCheck();
			AlertCheck();
			cnt50ms = 0;
		}
		else
		{
			cnt50ms ++;
		}

		if(OSRegister[OS_Relay_Status].value != Relay_Tripped) 				// Trip Check
		{
			for(uint8_t i = 0 ; i < 19 ; i ++)
			{
				if(protectBuf[i].Duration > 0 || invFlag > 0) 				// InvFlag = Cold or Thermal , Trip count check
				{
					OSRegister[OS_MOTOR_STATUS].value = Overloading;
				}
				if(*OSRegister[OS_OC_FAULT + i].addr == ERR) 				// Fault check
				{
					OSRegister[OS_Relay_Status].value = Relay_Tripped;
					History_Event(i+1);        								//History update
					if(OSRegister[OS_EF_FAULT].value == ERR)
					{
						//OSRegister[OS_RLY_Z].value = ERR;
						if(*OSRegister[OS_FAIL_SAFE].addr == 1)
						{
							OSRegister[OS_RLY_Z].value = noERR;
						}
						else
						{
							OSRegister[OS_RLY_Z].value = ERR;
						}
					}
					else
					{
						if(*OSRegister[OS_FAIL_SAFE].addr == 1)
						{
							OSRegister[OS_RLY_PRTOECT].value = noERR;
						}
						else
						{
							OSRegister[OS_RLY_PRTOECT].value = ERR;
						}
					}
					//ANA_ADS_INIT();
					//ANA_ADS_Restart();
					break;
				}

			}
		}
		Relay_Operation();  // Relay Update

		if(cnt100ms % 10 == 0 ) //100ms Task for Logic and 420
		{
			LogicFunc();
			if(*OSRegister[OS_EOCR_Curloop].addr > 0)
			{
				current420();
			}
		}
		if(modbusFlag == 1) // Modbus Flag init
		{
			if(modbusCtn >= 49)
			{
				modbusFlag = 0;
				modbusCtn = 0;
			}
			else
			{
				modbusCtn++;
			}
		}
	}

  }
  else if(htim->Instance ==TIM6) // 100ms TASK
  {
	  static uint8_t cnt1s = 0;
	  static eocrStatus preMotorStatus = Stopped;
//	  static uint8_t cnt1m = 0;
//
//	if(cnt1m > 59)
//	{
//		cnt1m = 0;
//		//ANA_ADS_INIT();
//	}
//	else
//	{
//		cnt1m++;;
//	}


	if(AthorityCheck() == Remote) 						// Athority Check
	{
		uint8_t charBuf_T[17] = "RemoteControlled";		// Remote Mode Display Update
		uint8_t charBuf_B[17] = "RemoteControlled";
		cLCD_Print_nth_line((char*)charBuf_T,1);
		cLCD_Print_nth_line((char*)charBuf_B,2);
	}
	else												// Data and UI Update
	{
		*OSRegister[OS_PT_TEMP].addr = *OSRegister[OS_PT100].addr;
		*OSRegister[OS_ADC_TEMP].addr = *OSRegister[OS_HDC_TEMP].addr ;
		*OSRegister[OS_ADC_HUMI].addr =*OSRegister[OS_HDC_Humidity].addr;


		*OSRegister[OS_AI0].addr = *OSRegister[OS_Cloop_IN0].addr;
		*OSRegister[OS_AI1].addr = *OSRegister[OS_Cloop_IN1].addr;

		*OSRegister[OS_LOGIC_OUT1].addr =*OSRegister[OS_RLY_LOGIC0].addr;
		*OSRegister[OS_LOGIC_OUT2].addr =*OSRegister[OS_RLY_LOGIC1].addr;

		for(uint8_t i = 0; i <25 ; i ++)
		{
			switch(*OSRegister[OS_SHOW_H].addr)
			{
			case 1:
				*OSRegister[OS_F1 + i].addr = *OSRegister[OS_Harmonic_I1 + (i*2)].addr;
				break;
			case 2:
				*OSRegister[OS_F1 + i].addr = *OSRegister[OS_Harmonic_V1 + (i*2)].addr;
				break;
			case 3:
				*OSRegister[OS_F1 + i].addr = *OSRegister[OS_Harmonic_Z1 + (i*2)].addr;
				break;
			}
		}
		DISP_Update();
	}

	if(preMotorStatus == Stopped && OSRegister[OS_MOTOR_STATUS].value != Stopped)
	{
		DISP_Write_Protect(); 	//Data Update Look
	}

	preMotorStatus  = OSRegister[OS_MOTOR_STATUS].value;


	if(cnt1s == 3 && QSPI_Buf.Qspi_Command == qspi_idle )
	{
		ADS_HA_Update();
	}
	else if(cnt1s == 7 && QSPI_Buf.Qspi_Command == qspi_idle)
	{
		ADS_FF_Update();
	}
	else if(cnt1s == 9)
	{



		if(tediting == 0 && dediting == 0) //RTC Update
		{

			HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
			HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
			wt[TIME_HH].setValue =(int16_t)(sTime.Hours);
			wt[TIME_MM].setValue = (int16_t)(sTime.Minutes);
			wt[TIME_SS].setValue = (int16_t)(sTime.Seconds);

			wt[DATE_DD].setValue = (int16_t)(sDate.Date);
			wt[DATE_MM].setValue = (int16_t)(sDate.Month);
			wt[DATE_YYYY].setValue = (int16_t)(sDate.Year);
		}

		MotorCheck();  // Motor life Check

		ELE_RUN_Check(); // Motor Run dat Check
		HDC_UpdateEvery1s(); //HDC Update

		wt[PF_KWh].setValue = wt[PF].setValue;
		if(OSRegister[OS_Kwh_Update].value > 0)
		{
			Psum = OSRegister[OS_Kwh_Update].value;
			OSRegister[OS_Kwh_Update].value = 0;
			*OSRegister[OS_Active_KWH].addr = Psum;
			KWH_Write();
		}
		if(OSRegister[OS_rKwh_Update].value > 0)
		{
			Rpsum = OSRegister[OS_rKwh_Update].value;
			OSRegister[OS_rKwh_Update].value = 0;
			*OSRegister[OS_Reactive_KWH].addr = Rpsum;
			KWH_Write();
		}

		if(OSRegister[OS_MOTOR_STATUS].value != Stopped)  // Accumulated Power Check
		{
			float reactBuf = 0;

			if(wt[P_Appearance].setValue > wt[P_Active].setValue)
			{
				reactBuf = (float)sqrt(((double)wt[P_Appearance].setValue  * wt[P_Appearance].setValue) - ((double)wt[P_Active].setValue * wt[P_Active].setValue));
				*OSRegister[OS_Remap_11].addr = (int16_t)reactBuf;
			}

			if(*OSRegister[OS_CT_Denom].addr >= *OSRegister[OS_CTRatio_Value].addr)
			{
				Psum +=  (float)wt[P_Active].setValue / 3600; //KWH
				Rpsum += (float)reactBuf / 3600;
			}
			else
			{
				Psum +=  (float)wt[P_Active].setValue / 360000; //KWH
				Rpsum += (float)reactBuf / 360000;
			}

			//if(*OSRegister[OS_Active_KWH].addr >= 1000)
			if(Psum >= 1000)
			{
				//wt[P_Hours].setValue ++;
				*OSRegister[OS_Remap_12].addr += 1;
				Psum -= 1000;
				Register_Write();
			}
			//if(*OSRegister[OS_Reactive_KWH].addr >= 1000)
			if(Rpsum >= 1000)
			{
				*OSRegister[OS_Remap_13].addr += 1;
				Rpsum -= 1000;
				Register_Write();
			}

			*OSRegister[OS_Active_KWH].addr = Psum;
			*OSRegister[OS_Reactive_KWH].addr = Rpsum;

//			HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[reactPowerMWH], *OSRegister[OS_Remap_13].addr);
//			HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[actPowerMWH], *OSRegister[OS_Remap_12].addr);
//			HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[reactPowerKWH], (float)Rpsum);
//			HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[actPowerKWH], (float)Psum);
		}
		if(OSRegister[OS_MOTOR_STATUS].value == Stopped)
		{
			*OSRegister[OS_Remap_11].addr = 0;
		}



		if(*OSRegister[OS_Remap_12].addr >= 300)
		{
			wt[P_Hours].ctrlReg = wt[P_Hours].ctrlReg | UI_X100_MSK;
			wt[P_Hours].setValue = (*OSRegister[OS_Remap_12].addr);
		}
		else
		{

			wt[P_Hours].ctrlReg = wt[P_Hours].ctrlReg & ~UI_X100_MSK;
			wt[P_Hours].setValue = (*OSRegister[OS_Remap_12].addr * 100) + (*OSRegister[OS_Active_KWH].addr /10);
		}
	}

	if(cnt1s %5 == 4)
	{
		LED_Operator(); // LED operation
	}

	if(cnt1s >= 9)
	{
		cnt1s = 0;
	}
	else
	{
		cnt1s++;
	}

  }
  else if(htim->Instance ==TIM3) 				 // QSPI TASK
  {
	  static uint8_t QSPIerrFlag = 0;

	  if(QSPI_Buf.Qspi_Command == qspi_write || QSPI_Buf.Qspi_Command == qspi_KWH)	// Struct Check
	  {
		  switch(write_step)
		  {
		  case 0:								// QSPI Erase
			  if(QSPI_Buf.Qspi_Command == qspi_write)
			  {
				  ELE_QSPI_Erase(QSPI_Buf.QSPI_addr);
				  write_step = 1;
			  }
			  else
			  {
				  if(cur_kwh_addr >= 100)
				  {
					  ELE_QSPI_Erase(4096*(qspi_KWH_ADDR + cur_kwh_addr - 100));
				  }
				  else
				  {
					  ELE_QSPI_Erase(4096*(qspi_KWH_ADDR + (POWER_NBR-100) + cur_kwh_addr));
				  }
//				  else
//				  {
//					  StatusMatch ++;
//				  }
				  write_step = 1;
			  }
			  break;
		  case 1:								// QSPI INIT + QSPI Write
			  if(StatusMatch != 0)
			  {
				  current_size = PAGE_SIZE - (QSPI_Buf.QSPI_addr % PAGE_SIZE);
				  if (current_size > QSPI_Buf.size)
				  {
				    current_size = QSPI_Buf.size;
				  }
				  current_addr = QSPI_Buf.QSPI_addr;
				  end_addr = QSPI_Buf.QSPI_addr + QSPI_Buf.size;
				  StatusMatch = 0;
				  TxCplt = 0;
				  ELE_QSPI_Write(current_addr, (uint8_t*)aTxAddr, current_size);
				  write_step = 2;

			  }
		  case 2:								//Next QSPI Write
			  if(StatusMatch != 0 && TxCplt != 0)
			  {
				    current_addr += current_size;
				    aTxAddr += current_size;
				    current_size = ((current_addr + PAGE_SIZE) > end_addr) ? (end_addr - current_addr) : PAGE_SIZE;
				  if(current_addr < end_addr)
				  {
					StatusMatch = 0;
					TxCplt = 0;
				    ELE_QSPI_Write(current_addr, (uint8_t*)aTxAddr, current_size);
				  }
				  else
				  {
					  write_step = 3;
				  }
			  }
			  break;
		  case 3:								//ENd QSPI + BACKUP QSPI Write
			  if(StatusMatch != 0 && TxCplt != 0)
			  {
				  aTxAddr = (uint8_t*)aTxBuffer;
				  StatusMatch = 0;
				  TxCplt = 0;
				  write_step = 0;

				  if(QSPI_Buf.Qspi_Command == qspi_write)
				  {
					  QSPI_Buf.Qspi_Command = qspi_idle;
					  ELE_QSPI_Read(4096 * bkflag, (uint8_t*)aRxBuffer, 4096);

					  for(uint16_t i = 0 ; i < 2048 ; i ++)
					  {
						  if(aTempBuffer[i] != aRxBuffer[i])
						  {
							  Register_Write();
							  QSPIerrFlag = 1;
							  break;
						  }
						  else
						  {
							  QSPIerrFlag = 0;
						  }
					  }
					  if(QSPIerrFlag == 0)
					  {

						  HAL_TIM_Base_Stop_IT(&htim3);
						  if(resetFlag == 1)
						  {
							  SoftReset();
						  }
						  if(bkflag == 0)
						  {
							  bkflag = BACKUP_ADDR;
							  Register_Write();
						  }
						  else
						  {
							  bkflag = 0;
						  }
					  }
				  }
				  else
				  {
					  if(cur_kwh_addr >= POWER_NBR - 1)
					  {
						  cur_kwh_addr = 0;
					  }
					  else
					  {
						  cur_kwh_addr  ++;
					  }
					  QSPI_Buf.Qspi_Command = qspi_idle;

				  }

			  }
			  break;
		  }

	  }

	  else if(QSPI_Buf.Qspi_Command == qspi_Erase)
	  {
		  switch(write_step)
		  {
		  case 0:
			  ELE_QSPI_Erase(QSPI_Buf.QSPI_addr);
			  write_step = 1;
			  break;
		  case 1:
			  if(StatusMatch != 0)
			  {
				  QSPI_Buf.Qspi_Command = qspi_idle;
				  StatusMatch = 0;
				  write_step = 0;
			  }
			  break;
		  }
	  }

  }
  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM14) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
