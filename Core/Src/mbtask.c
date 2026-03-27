#include "stm32f7xx_hal.h"
#include <string.h>
#include "Display.h"
#include "mb.h"
#include "mbport.h"
#include "mbutils.h"
#include "ELE_QSPI.h"
#include "lwip.h"
#include "lwip/api.h"
#include "lwip/tcp.h"
#include "ELE_Analog.h"
#include "EOCR.h"
#include "main.h"
extern UART_HandleTypeDef huart2;
typedef enum Level_Enum {
	Everyone = 1,
	Admin = 2,
	Engineer = 3,
	Super = 4
} Level_Enum;

extern WC_TypeDef wt[];
#define TEST_LEVEL 0
#define REG_INPUT_START 500
#define REG_INPUT_NREGS 100
#define REG_HOLDING_START 0x01
#define REG_HOLDING_NREGS 20000
#define REG_COILS_START 0x01
#define REG_COILS_NREGS 100
eMBErrorCode eStatus;

static uint8_t usRegCoilBUf[REG_INPUT_NREGS];
static USHORT usRegInputStart = REG_INPUT_START;
static USHORT usRegInputBuf[REG_INPUT_NREGS];
static USHORT usRegHoldingStart = REG_HOLDING_START;
extern Main_Register OSRegister[REG_HOLDING_NREGS];

static UCHAR Vendor[11] = "Modbus TCP";
extern struct netif gnetif;


extern ELE_QSPI_Buffer QSPI_Buf;
extern uint16_t aTxBuffer[2048];
extern RTC_HandleTypeDef hrtc;
extern UART_HandleTypeDef huart2;
extern RTC_TimeTypeDef sTime;
extern RTC_DateTypeDef sDate;
extern uint8_t B2D(uint8_t byte);
extern uint8_t D2B(uint8_t byte);

//extern ADS_ChTypeDef adsCh[ADS_CHANNEL_COUNT];
//extern ADS_PwrTypeDef adsPwr;
//extern ADS_ProtectionTypeDef adsProtect;
//extern ADS_HarmonicTypeDef adsHm;
//
//extern ANA_AnalogTypeDef anaCondition[3];
//extern ANA_AnalogTypeDef anaCL[3];
//extern ANA_AnalogTypeDef anaLogicIn[2];
//ANA_RMS_PropertyTypeDef	anaPrty[3];
extern ADS_PowerTypeDef adsP;
//ADS_ProtectionTypeDef adsProtection;
extern ADS_HarmonicsTypeDef adsH[3];
extern ADS_FundamentalFreqTypeDef adsF;
extern int16_t phaseDir[2];
extern ANA_ADC_TypeDef adcCh[8];
extern ADS_ChTypeDef adsCh[8];
extern ADS_PowerTypeDef adsP;
extern uint8_t resetFlag;
extern uint32_t aBKPDataReg[32];
extern void CAL_Write(void);
void KWH_Write(void);
extern void Register_Write(void);
void User_notification(struct netif *netif);



uint8_t modbusDataFlag = 0;
void modbuTcpOn(void)
{
	  //eMBDisable();
	  //eMBClose();
	  User_notification(&gnetif);

	  if(eMBTCPInit(0) != MB_ENOERR)
	  {
		return;
	  }
	  if(eMBSetSlaveID( 1, TRUE, Vendor, sizeof(Vendor)) != MB_ENOERR)
	  {
		return;
	  }
	  if(eMBEnable() != MB_ENOERR)
	  {
		return;
	  }
}
void modbusRTUOn(void)
{

	  //eMBDisable();
	  eMBClose();
	  
	  // [수정 17] UART 하드웨어 완전 리셋 (고착 방지)
	  HAL_UART_DeInit(&huart2);
	  MX_USART2_UART_Init();

	  if(wt[RTU_Speed].setValue == 0)
	  {
		  eStatus = eMBInit( MB_RTU, wt[RTU_Id].setValue, 3, 19200, MB_PAR_NONE );
		  eStatus = eMBEnable();
	  }
	  else if(wt[RTU_Speed].setValue == 1)
	  {
		  eStatus = eMBInit( MB_RTU, wt[RTU_Id].setValue, 3, 115200, MB_PAR_NONE );
		  eStatus = eMBEnable();
	  }
}
void ModbusInit()
{
  //User_notification(&gnetif);

	if(*OSRegister[OS_Modbus_Select].addr == 1)
	{
		modbusRTUOn();
	}
	else
	{
		modbuTcpOn();
	}


  //modbusRTUOn()
//  while(1)
//  {
//
//    eMBPoll();
//    osDelay(1);
//    //MX_LWIP_Process();
//  }
}

void ModbusTask2()
{
  //User_notification(&gnetif);

  eMBClose();
  User_notification(&gnetif);

  if(eMBTCPInit(503) != MB_ENOERR)
  {
	return;
  }
  if(eMBSetSlaveID( 2, TRUE, Vendor, sizeof(Vendor)) != MB_ENOERR)
  {
	return;
  }
  if(eMBEnable() != MB_ENOERR)
  {
	return;
  }



  //modbusRTUOn()
  while(1)
  {
	if(*OSRegister[OS_Modbus_Select].addr != 1)
	{
		eMBPoll();
		//osDelay(20);
	}
    //MX_LWIP_Process();
  }
}

void User_notification(struct netif *netif)
{
  if (netif_is_up(netif))
  {
    /* Turn On LED 1 to indicate ETH and LwIP init success*/
 //   HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET);
  }
  else
  {
    /* Turn On LED 2 to indicate ETH and LwIP init error */
  //  HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET);
  }
}

eMBErrorCode eMBRegInputCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs )
{
  eMBErrorCode    eStatus = MB_ENOERR;
  int             iRegIndex;

  if( ( usAddress >= REG_INPUT_START ) && ( usAddress + usNRegs <= REG_INPUT_START + REG_INPUT_NREGS ) )
  {
    iRegIndex = ( int )( usAddress - usRegInputStart );
    while( usNRegs > 0 )
    {
      *pucRegBuffer++ =
        ( unsigned char )( usRegInputBuf[iRegIndex - 1] >> 8 );
      *pucRegBuffer++ =
        ( unsigned char )( usRegInputBuf[iRegIndex - 1] & 0xFF );
      iRegIndex++;
      usNRegs--;
    }
  }
  else
  {
    eStatus = MB_ENOREG;
  }

//  HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);

  return eStatus;
}

eMBErrorCode eMBRegHoldingCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs, eMBRegisterMode eMode )
{
  eMBErrorCode    eStatus = MB_ENOERR;
  uint16_t             iRegIndex;
  int16_t 		  CTDenom, CTNumer, ZCTDenom, ZCTNumer;
  if( ( usAddress >= REG_HOLDING_START ) && ( usAddress + usNRegs <= REG_HOLDING_START + REG_HOLDING_NREGS ) )
  {
	  modbusDataFlag = 1;
    iRegIndex = ( int )( usAddress - usRegHoldingStart );
    switch ( eMode )
    {
    case MB_REG_READ:

      while( usNRegs > 0 )
      {
		if(OSRegister[iRegIndex].readLv <= OSRegister[OS_Level].value)
		{
			*pucRegBuffer++ = ( unsigned char )( *OSRegister[iRegIndex].addr >> 8 );
			*pucRegBuffer++ = ( unsigned char )( *OSRegister[iRegIndex].addr & 0xFF );
			iRegIndex++;
			usNRegs--;

		}
		else
		{
			*pucRegBuffer++ = ( unsigned char )( 32768 >> 8 );
			*pucRegBuffer++ = ( unsigned char )( 32768 & 0xFF );
			iRegIndex++;
			usNRegs--;

		}

      }
      break;
    case MB_REG_WRITE:
    	CTDenom = *OSRegister[OS_CT_Denom].addr;
    	CTNumer = *OSRegister[OS_CT_Numer].addr;
    	ZCTDenom = *OSRegister[OS_EF_CT_Denom].addr;
    	ZCTNumer = *OSRegister[OS_EF_CT_Numer].addr;

		while( usNRegs > 0 )
		{
			if(OSRegister[iRegIndex].writeLv <= OSRegister[OS_Level].value && *OSRegister[OS_Remote_ONOFF].addr == 1)
			{
				*OSRegister[iRegIndex].addr = *pucRegBuffer++ << 8;
				*OSRegister[iRegIndex].addr |= *pucRegBuffer++;

				if(OSRegister[iRegIndex].addr >= &wt[IR].setValue && OSRegister[iRegIndex].addr <= &wt[PW4].setValue && (*(OSRegister[iRegIndex].addr + 1) & UI_MAX_MAK) == UI_MAX_MAK)
				{
					if(*OSRegister[iRegIndex].addr > *(OSRegister[iRegIndex].addr - 2))
					{
						*OSRegister[iRegIndex].addr = *(OSRegister[iRegIndex].addr - 2);
					}
				}
				iRegIndex++;
				usNRegs--;
			}
			else
			{
				break;
			}

		}
		if((CTDenom != *OSRegister[OS_CT_Denom].addr) | (CTNumer != *OSRegister[OS_CT_Numer].addr)
				| (ZCTDenom != *OSRegister[OS_EF_CT_Denom].addr) | (ZCTNumer != *OSRegister[OS_EF_CT_Numer].addr))
		{
			DISP_CTChange();
		}
		if(*OSRegister[OS_QSPI_Write].addr == 1)
		{
			*OSRegister[OS_QSPI_Write].addr = 0;
			Register_Write();
		}
		if(*OSRegister[OS_Command].addr > 0)
		{
			if(*OSRegister[OS_Command].addr == 1)
			{
				wt[MODBUS_TCPRTU].setValue = 0;//TCP
				DISP_Modbus();
			}
			else if(*OSRegister[OS_Command].addr == 2)
			{
				wt[MODBUS_TCPRTU].setValue = 1; //RTU
				DISP_Modbus();
			}
			else if(*OSRegister[OS_Command].addr == 3)
			{
				ANA_ADS_Stop();
				ANA_ADS_INIT();
			}
			else if(*OSRegister[OS_Command].addr == 4)
			{
				ANA_ADS_Restart();
			}
			else if(*OSRegister[OS_Command].addr == 5)
			{
				ANA_ADS_Restart2();
			}
			else if(*OSRegister[OS_Command].addr == 6)
			{
				HAL_GPIO_WritePin(ADS_NRST_GPIO_Port, ADS_NRST_Pin, GPIO_PIN_RESET);
			}
			else if(*OSRegister[OS_Command].addr == 7)
			{
				HAL_GPIO_WritePin(ADS_NRST_GPIO_Port, ADS_NRST_Pin, GPIO_PIN_SET);
			}
			*OSRegister[OS_Command].addr = 0;
		}
		if(*OSRegister[OS_Remote_FRESET].addr == 1)
		{
			*OSRegister[OS_Remote_FRESET].addr = 0;
			DISP_Factory_Reset();
		}
		if(*OSRegister[OS_Remote_Restore].addr == 1)
		{
			*OSRegister[OS_Remote_Restore].addr = 0;
			DISP_Restore();
		}
		if(*OSRegister[OS_Remote_Restart].addr == 1)
		{
			*OSRegister[OS_Remote_Restart].addr = 0;
			resetFlag = 1;
			Register_Write();
		}

		if(*OSRegister[OS_SET_RTC].addr == 1)
		{
			sDate.Year = D2B(*OSRegister[OS_SETRTC_YY].addr);
			sDate.Month = D2B(*OSRegister[OS_SETRTC_MM].addr);
			sDate.Date = D2B(*OSRegister[OS_SETRTC_DD].addr);
			sTime.Hours = D2B(*OSRegister[OS_SETRTC_HH].addr);
			sTime.Minutes = D2B(*OSRegister[OS_SETRTC_M].addr);
			sTime.Seconds = D2B(*OSRegister[OS_SETRTC_SS].addr);

			HAL_RTC_SetTime(&hrtc, &sTime, FORMAT_BCD);
			HAL_RTC_SetDate(&hrtc, &sDate, FORMAT_BCD);
			HAL_RTCEx_BKUPWrite(&hrtc, RTC_BKP_DR1, 0xF022);

			*OSRegister[OS_SET_RTC].addr = 0;
		}
		if(*OSRegister[OS_Defult_Save].addr == 1)
		{
			*OSRegister[OS_Defult_Save].addr = 0;

			CAL_Write();
		}
		if(*OSRegister[OS_IAP_Reset].addr == 1)
		{
			*OSRegister[OS_IAP_Reset].addr = 0 ;
			HAL_RTCEx_BKUPWrite(&hrtc, aBKPDataReg[IAP_RESTART], 1);
			resetFlag = 1;
			Register_Write();
		}

		break;

    }
  }
  else
  {
    eStatus = MB_ENOREG;
  }

//  HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);

  modbusDataFlag = 0;
  return eStatus;
}


eMBErrorCode eMBRegCoilsCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNCoils, eMBRegisterMode eMode )
{
 //   return MB_ENOREG;

    eMBErrorCode    eStatus = MB_ENOERR;
    short           iNCoils = ( short )usNCoils;
    unsigned short  usBitOffset;

    /* Check if we have registers mapped at this block. */
    if( ( usAddress >= REG_COILS_START ) &&
        ( usAddress + usNCoils <= REG_COILS_START + REG_COILS_NREGS ) )
    {
        usBitOffset = ( unsigned short )( usAddress - REG_COILS_START );
        switch ( eMode )
        {
                /* Read current values and pass to protocol stack. */
            case MB_REG_READ:
                while( iNCoils > 0 )
                {
                    *pucRegBuffer++ =
                        xMBUtilGetBits( usRegCoilBUf, usBitOffset,
                                        ( unsigned char )( iNCoils >
                                                           8 ? 8 :
                                                           iNCoils ) );
                    iNCoils -= 8;
                    usBitOffset += 8;
                }
                break;

                /* Update current register values. */
            case MB_REG_WRITE:
                while( iNCoils > 0 )
                {
                    xMBUtilSetBits( usRegCoilBUf, usBitOffset,
                                    ( unsigned char )( iNCoils > 8 ? 8 : iNCoils ),
                                    *pucRegBuffer++ );
                    iNCoils -= 8;
                }
                break;
        }

    }
    else
    {
        eStatus = MB_ENOREG;
    }
    return eStatus;
}

eMBErrorCode eMBRegDiscreteCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNDiscrete )
{
  return MB_ENOREG;
}

void Authority_Init(void)
{
	OSRegister[OS_R_Gain].writeLv = Engineer;
	OSRegister[OS_R_Offset].writeLv = Engineer;
	OSRegister[OS_R_Phase].writeLv = Engineer;
	OSRegister[OS_S_Gain].writeLv = Engineer;
	OSRegister[OS_S_Offset].writeLv = Engineer;
	OSRegister[OS_S_Phase].writeLv = Engineer;
	OSRegister[OS_T_Gain].writeLv = Engineer;
	OSRegister[OS_T_Offset].writeLv = Engineer;
	OSRegister[OS_T_Phase].writeLv = Engineer;
	OSRegister[OS_L12_Gain].writeLv = Engineer;
	OSRegister[OS_L12_Offset].writeLv = Engineer;
	OSRegister[OS_L12_Phase].writeLv = Engineer;
	OSRegister[OS_L23_Gain].writeLv = Engineer;
	OSRegister[OS_L23_Offset].writeLv = Engineer;
	OSRegister[OS_L23_Phase].writeLv = Engineer;
	OSRegister[OS_L31_Gain].writeLv = Engineer;
	OSRegister[OS_L31_Offset].writeLv = Engineer;
	OSRegister[OS_L31_Phase].writeLv = Engineer;
	OSRegister[OS_inZ_Gain].writeLv = Engineer;
	OSRegister[OS_inZ_Offset].writeLv = Engineer;
	OSRegister[OS_inZ_Phase].writeLv = Engineer;
	OSRegister[OS_exZ_Gain].writeLv = Engineer;
	OSRegister[OS_exZ_Offset].writeLv = Engineer;
	OSRegister[OS_exZ_Phase].writeLv = Engineer;
	OSRegister[OS_LoopIN_Slope0].writeLv = Engineer;
	OSRegister[OS_LoopIN_Intercept0].writeLv = Engineer;
	OSRegister[OS_LoopIN_Slope1].writeLv = Engineer;
	OSRegister[OS_LoopIN_Intercept1].writeLv = Engineer;
	OSRegister[OS_LoopOUT_Slope0].writeLv = Engineer;
	OSRegister[OS_LoopOUT_Intercept0].writeLv = Engineer;
	OSRegister[OS_PT100_Slope].writeLv = Engineer;
	OSRegister[OS_PT100_Intercepte].writeLv = Engineer;
	OSRegister[OS_DL12_Slope].writeLv = Engineer;
	OSRegister[OS_DL12_intercepte].writeLv = Engineer;
	OSRegister[OS_DL23_Slope].writeLv = Engineer;
	OSRegister[OS_DL23_intercepte].writeLv = Engineer;
	OSRegister[OS_DL31_Slope].writeLv = Engineer;
	OSRegister[OS_DL31_intercepte].writeLv = Engineer;
	OSRegister[OS_DEF_R_Gain].writeLv = Engineer;
	OSRegister[OS_DEF_R_Offset].writeLv = Engineer;
	OSRegister[OS_DEF_R_Phase].writeLv = Engineer;
	OSRegister[OS_DEF_S_Gain].writeLv = Engineer;
	OSRegister[OS_DEF_S_Offset].writeLv = Engineer;
	OSRegister[OS_DEF_S_Phase].writeLv = Engineer;
	OSRegister[OS_DEF_T_Gain].writeLv = Engineer;
	OSRegister[OS_DEF_T_Offset].writeLv = Engineer;
	OSRegister[OS_DEF_T_Phase].writeLv = Engineer;
	OSRegister[OS_DEF_L12_Gain].writeLv = Engineer;
	OSRegister[OS_DEF_L12_Offset].writeLv = Engineer;
	OSRegister[OS_DEF_L12_Phase].writeLv = Engineer;
	OSRegister[OS_DEF_L23_Gain].writeLv = Engineer;
	OSRegister[OS_DEF_L23_Offset].writeLv = Engineer;
	OSRegister[OS_DEF_L23_Phase].writeLv = Engineer;
	OSRegister[OS_DEF_L31_Gain].writeLv = Engineer;
	OSRegister[OS_DEF_L31_Offset].writeLv = Engineer;
	OSRegister[OS_DEF_L31_Phase].writeLv = Engineer;
	OSRegister[OS_DEF_inZ_Gain].writeLv = Engineer;
	OSRegister[OS_DEF_inZ_Offset].writeLv = Engineer;
	OSRegister[OS_DEF_inZ_Phase].writeLv = Engineer;
	OSRegister[OS_DEF_exZ_Gain].writeLv = Engineer;
	OSRegister[OS_DEF_exZ_Offset].writeLv = Engineer;
	OSRegister[OS_DEF_exZ_Phase].writeLv = Engineer;
	OSRegister[OS_DEF_LoopIN_Slope0].writeLv = Engineer;
	OSRegister[OS_DEF_LoopIN_Intercept0].writeLv = Engineer;
	OSRegister[OS_DEF_LoopIN_Slope1].writeLv = Engineer;
	OSRegister[OS_DEF_LoopIN_Intercept1].writeLv = Engineer;
	OSRegister[OS_DEF_LoopOUT_Slope0].writeLv = Engineer;
	OSRegister[OS_DEF_LoopOUT_Intercept0].writeLv = Engineer;
	OSRegister[OS_DEF_PT100_Slope].writeLv = Engineer;
	OSRegister[OS_DEF_PT100_Intercepte].writeLv = Engineer;
	OSRegister[OS_DEF_DL12_Slope].writeLv = Engineer;
	OSRegister[OS_DEF_DL12_intercepte].writeLv = Engineer;
	OSRegister[OS_DEF_DL23_Slope].writeLv = Engineer;
	OSRegister[OS_DEF_DL23_intercepte].writeLv = Engineer;
	OSRegister[OS_DEF_DL31_Slope].writeLv = Engineer;
	OSRegister[OS_DEF_DL31_intercepte].writeLv = Engineer;
	OSRegister[OS_I1_NUM0].writeLv = Super;
	OSRegister[OS_I1_NUM1].writeLv = Super;
	OSRegister[OS_I1_NUM2].writeLv = Super;
	OSRegister[OS_I1_NUM3].writeLv = Super;
	OSRegister[OS_I1_NUM4].writeLv = Super;
	OSRegister[OS_I1_NUM5].writeLv = Super;
	OSRegister[OS_I2_NUM0].writeLv = Super;
	OSRegister[OS_I2_NUM1].writeLv = Super;
	OSRegister[OS_I2_NUM2].writeLv = Super;
	OSRegister[OS_I2_NUM3].writeLv = Super;
	OSRegister[OS_I2_NUM4].writeLv = Super;
	OSRegister[OS_I2_NUM5].writeLv = Super;
	OSRegister[OS_I3_NUM0].writeLv = Super;
	OSRegister[OS_I3_NUM1].writeLv = Super;
	OSRegister[OS_I3_NUM2].writeLv = Super;
	OSRegister[OS_I3_NUM3].writeLv = Super;
	OSRegister[OS_I3_NUM4].writeLv = Super;
	OSRegister[OS_I3_NUM5].writeLv = Super;
	OSRegister[OS_L12_NUM0].writeLv = Super;
	OSRegister[OS_L12_NUM1].writeLv = Super;
	OSRegister[OS_L12_NUM2].writeLv = Super;
	OSRegister[OS_L12_NUM3].writeLv = Super;
	OSRegister[OS_L12_NUM4].writeLv = Super;
	OSRegister[OS_L12_NUM5].writeLv = Super;
	OSRegister[OS_L23_NUM0].writeLv = Super;
	OSRegister[OS_L23_NUM1].writeLv = Super;
	OSRegister[OS_L23_NUM2].writeLv = Super;
	OSRegister[OS_L23_NUM3].writeLv = Super;
	OSRegister[OS_L23_NUM4].writeLv = Super;
	OSRegister[OS_L23_NUM5].writeLv = Super;
	OSRegister[OS_L31_NUM0].writeLv = Super;
	OSRegister[OS_L31_NUM1].writeLv = Super;
	OSRegister[OS_L31_NUM2].writeLv = Super;
	OSRegister[OS_L31_NUM3].writeLv = Super;
	OSRegister[OS_L31_NUM4].writeLv = Super;
	OSRegister[OS_L31_NUM5].writeLv = Super;
	OSRegister[OS_exZ_NUM0].writeLv = Super;
	OSRegister[OS_exZ_NUM1].writeLv = Super;
	OSRegister[OS_exZ_NUM2].writeLv = Super;
	OSRegister[OS_exZ_NUM3].writeLv = Super;
	OSRegister[OS_exZ_NUM4].writeLv = Super;
	OSRegister[OS_exZ_NUM5].writeLv = Super;
	OSRegister[OS_inZ_NUM0].writeLv = Super;
	OSRegister[OS_inZ_NUM1].writeLv = Super;
	OSRegister[OS_inZ_NUM2].writeLv = Super;
	OSRegister[OS_inZ_NUM3].writeLv = Super;
	OSRegister[OS_inZ_NUM4].writeLv = Super;
	OSRegister[OS_inZ_NUM5].writeLv = Super;
	OSRegister[OS_Reverse_I].writeLv = Super;
	OSRegister[OS_Reverse_V].writeLv = Super;
	OSRegister[OS_R_HS0].writeLv = Super;
	OSRegister[OS_R_HS1].writeLv = Super;
	OSRegister[OS_S_HS0].writeLv = Super;
	OSRegister[OS_S_HS1].writeLv = Super;
	OSRegister[OS_T_HS0].writeLv = Super;
	OSRegister[OS_T_HS1].writeLv = Super;
	OSRegister[OS_L12_HS0].writeLv = Super;
	OSRegister[OS_L12_HS1].writeLv = Super;
	OSRegister[OS_L23_HS0].writeLv = Super;
	OSRegister[OS_L23_HS1].writeLv = Super;
	OSRegister[OS_L31_HS0].writeLv = Super;
	OSRegister[OS_L31_HS1].writeLv = Super;
	OSRegister[OS_inZ_HS0].writeLv = Super;
	OSRegister[OS_inZ_HS1].writeLv = Super;
	OSRegister[OS_exZ_HS0].writeLv = Super;
	OSRegister[OS_exZ_HS1].writeLv = Super;
	OSRegister[OS_R_HS_PTP0].writeLv = Super;
	OSRegister[OS_R_HS_PTP1].writeLv = Super;
	OSRegister[OS_S_HS_PTP0].writeLv = Super;
	OSRegister[OS_S_HS_PTP1].writeLv = Super;
	OSRegister[OS_T_HS_PTP0].writeLv = Super;
	OSRegister[OS_T_HS_PTP1].writeLv = Super;
	OSRegister[OS_L12_HS_PTP0].writeLv = Super;
	OSRegister[OS_L12_HS_PTP1].writeLv = Super;
	OSRegister[OS_L23_HS_PTP0].writeLv = Super;
	OSRegister[OS_L23_HS_PTP1].writeLv = Super;
	OSRegister[OS_L31_HS_PTP0].writeLv = Super;
	OSRegister[OS_L31_HS_PTP1].writeLv = Super;
	OSRegister[OS_inZ_HS_PTP0].writeLv = Super;
	OSRegister[OS_inZ_HS_PTP1].writeLv = Super;
	OSRegister[OS_exZ_HS_PTP0].writeLv = Super;
	OSRegister[OS_exZ_HS_PTP1].writeLv = Super;
	OSRegister[OS_DRMS0].writeLv = Super;
	OSRegister[OS_DRMS1].writeLv = Super;
	OSRegister[OS_DRMS2].writeLv = Super;
	OSRegister[OS_APP_NUM0].writeLv = Super;
	OSRegister[OS_APP_NUM1].writeLv = Super;
	OSRegister[OS_APP_NUM2].writeLv = Super;
	OSRegister[OS_APP_NUM3].writeLv = Super;
	OSRegister[OS_APP_NUM4].writeLv = Super;
	OSRegister[OS_APP_NUM5].writeLv = Super;
	OSRegister[OS_Active_NUM0].writeLv = Super;
	OSRegister[OS_Active_NUM1].writeLv = Super;
	OSRegister[OS_Active_NUM2].writeLv = Super;
	OSRegister[OS_Active_NUM3].writeLv = Super;
	OSRegister[OS_Active_NUM4].writeLv = Super;
	OSRegister[OS_Active_NUM5].writeLv = Super;
	OSRegister[OS_PF0_NUM0].writeLv = Super;
	OSRegister[OS_PF0_NUM1].writeLv = Super;
	OSRegister[OS_PF0_NUM2].writeLv = Super;
	OSRegister[OS_PF0_NUM3].writeLv = Super;
	OSRegister[OS_PF0_NUM4].writeLv = Super;
	OSRegister[OS_PF0_NUM5].writeLv = Super;
	OSRegister[OS_Hour_Appearance].writeLv = Super;
	OSRegister[OS_Hour_Active].writeLv = Super;
	OSRegister[OS_Harmonic_I0].writeLv = Super;
	OSRegister[OS_Harmonic_I1].writeLv = Super;
	OSRegister[OS_Harmonic_I2].writeLv = Super;
	OSRegister[OS_Harmonic_I3].writeLv = Super;
	OSRegister[OS_Harmonic_I4].writeLv = Super;
	OSRegister[OS_Harmonic_I5].writeLv = Super;
	OSRegister[OS_Harmonic_I6].writeLv = Super;
	OSRegister[OS_Harmonic_I7].writeLv = Super;
	OSRegister[OS_Harmonic_I8].writeLv = Super;
	OSRegister[OS_Harmonic_I9].writeLv = Super;
	OSRegister[OS_Harmonic_I10].writeLv = Super;
	OSRegister[OS_Harmonic_I11].writeLv = Super;
	OSRegister[OS_Harmonic_I12].writeLv = Super;
	OSRegister[OS_Harmonic_I13].writeLv = Super;
	OSRegister[OS_Harmonic_I14].writeLv = Super;
	OSRegister[OS_Harmonic_I15].writeLv = Super;
	OSRegister[OS_Harmonic_I16].writeLv = Super;
	OSRegister[OS_Harmonic_I17].writeLv = Super;
	OSRegister[OS_Harmonic_I18].writeLv = Super;
	OSRegister[OS_Harmonic_I19].writeLv = Super;
	OSRegister[OS_Harmonic_I20].writeLv = Super;
	OSRegister[OS_Harmonic_I21].writeLv = Super;
	OSRegister[OS_Harmonic_I22].writeLv = Super;
	OSRegister[OS_Harmonic_I23].writeLv = Super;
	OSRegister[OS_Harmonic_I24].writeLv = Super;
	OSRegister[OS_Harmonic_I25].writeLv = Super;
	OSRegister[OS_Harmonic_I26].writeLv = Super;
	OSRegister[OS_Harmonic_I27].writeLv = Super;
	OSRegister[OS_Harmonic_I28].writeLv = Super;
	OSRegister[OS_Harmonic_I29].writeLv = Super;
	OSRegister[OS_Harmonic_I30].writeLv = Super;
	OSRegister[OS_Harmonic_I31].writeLv = Super;
	OSRegister[OS_Harmonic_I32].writeLv = Super;
	OSRegister[OS_Harmonic_I33].writeLv = Super;
	OSRegister[OS_Harmonic_I34].writeLv = Super;
	OSRegister[OS_Harmonic_I35].writeLv = Super;
	OSRegister[OS_Harmonic_I36].writeLv = Super;
	OSRegister[OS_Harmonic_I37].writeLv = Super;
	OSRegister[OS_Harmonic_I38].writeLv = Super;
	OSRegister[OS_Harmonic_I39].writeLv = Super;
	OSRegister[OS_Harmonic_I40].writeLv = Super;
	OSRegister[OS_Harmonic_I41].writeLv = Super;
	OSRegister[OS_Harmonic_I42].writeLv = Super;
	OSRegister[OS_Harmonic_I43].writeLv = Super;
	OSRegister[OS_Harmonic_I44].writeLv = Super;
	OSRegister[OS_Harmonic_I45].writeLv = Super;
	OSRegister[OS_Harmonic_I46].writeLv = Super;
	OSRegister[OS_Harmonic_I47].writeLv = Super;
	OSRegister[OS_Harmonic_I48].writeLv = Super;
	OSRegister[OS_Harmonic_I49].writeLv = Super;
	OSRegister[OS_Harmonic_I50].writeLv = Super;
	OSRegister[OS_Harmonic_I51].writeLv = Super;
	OSRegister[OS_Harmonic_I52].writeLv = Super;
	OSRegister[OS_Harmonic_I53].writeLv = Super;
	OSRegister[OS_Harmonic_I54].writeLv = Super;
	OSRegister[OS_Harmonic_I55].writeLv = Super;
	OSRegister[OS_Harmonic_I56].writeLv = Super;
	OSRegister[OS_Harmonic_I57].writeLv = Super;
	OSRegister[OS_Harmonic_I58].writeLv = Super;
	OSRegister[OS_Harmonic_I59].writeLv = Super;
	OSRegister[OS_Harmonic_I60].writeLv = Super;
	OSRegister[OS_Harmonic_I61].writeLv = Super;
	OSRegister[OS_Harmonic_I62].writeLv = Super;
	OSRegister[OS_Harmonic_I63].writeLv = Super;
	OSRegister[OS_Harmonic_V0].writeLv = Super;
	OSRegister[OS_Harmonic_V1].writeLv = Super;
	OSRegister[OS_Harmonic_V2].writeLv = Super;
	OSRegister[OS_Harmonic_V3].writeLv = Super;
	OSRegister[OS_Harmonic_V4].writeLv = Super;
	OSRegister[OS_Harmonic_V5].writeLv = Super;
	OSRegister[OS_Harmonic_V6].writeLv = Super;
	OSRegister[OS_Harmonic_V7].writeLv = Super;
	OSRegister[OS_Harmonic_V8].writeLv = Super;
	OSRegister[OS_Harmonic_V9].writeLv = Super;
	OSRegister[OS_Harmonic_V10].writeLv = Super;
	OSRegister[OS_Harmonic_V11].writeLv = Super;
	OSRegister[OS_Harmonic_V12].writeLv = Super;
	OSRegister[OS_Harmonic_V13].writeLv = Super;
	OSRegister[OS_Harmonic_V14].writeLv = Super;
	OSRegister[OS_Harmonic_V15].writeLv = Super;
	OSRegister[OS_Harmonic_V16].writeLv = Super;
	OSRegister[OS_Harmonic_V17].writeLv = Super;
	OSRegister[OS_Harmonic_V18].writeLv = Super;
	OSRegister[OS_Harmonic_V19].writeLv = Super;
	OSRegister[OS_Harmonic_V20].writeLv = Super;
	OSRegister[OS_Harmonic_V21].writeLv = Super;
	OSRegister[OS_Harmonic_V22].writeLv = Super;
	OSRegister[OS_Harmonic_V23].writeLv = Super;
	OSRegister[OS_Harmonic_V24].writeLv = Super;
	OSRegister[OS_Harmonic_V25].writeLv = Super;
	OSRegister[OS_Harmonic_V26].writeLv = Super;
	OSRegister[OS_Harmonic_V27].writeLv = Super;
	OSRegister[OS_Harmonic_V28].writeLv = Super;
	OSRegister[OS_Harmonic_V29].writeLv = Super;
	OSRegister[OS_Harmonic_V30].writeLv = Super;
	OSRegister[OS_Harmonic_V31].writeLv = Super;
	OSRegister[OS_Harmonic_V32].writeLv = Super;
	OSRegister[OS_Harmonic_V33].writeLv = Super;
	OSRegister[OS_Harmonic_V34].writeLv = Super;
	OSRegister[OS_Harmonic_V35].writeLv = Super;
	OSRegister[OS_Harmonic_V36].writeLv = Super;
	OSRegister[OS_Harmonic_V37].writeLv = Super;
	OSRegister[OS_Harmonic_V38].writeLv = Super;
	OSRegister[OS_Harmonic_V39].writeLv = Super;
	OSRegister[OS_Harmonic_V40].writeLv = Super;
	OSRegister[OS_Harmonic_V41].writeLv = Super;
	OSRegister[OS_Harmonic_V42].writeLv = Super;
	OSRegister[OS_Harmonic_V43].writeLv = Super;
	OSRegister[OS_Harmonic_V44].writeLv = Super;
	OSRegister[OS_Harmonic_V45].writeLv = Super;
	OSRegister[OS_Harmonic_V46].writeLv = Super;
	OSRegister[OS_Harmonic_V47].writeLv = Super;
	OSRegister[OS_Harmonic_V48].writeLv = Super;
	OSRegister[OS_Harmonic_V49].writeLv = Super;
	OSRegister[OS_Harmonic_V50].writeLv = Super;
	OSRegister[OS_Harmonic_V51].writeLv = Super;
	OSRegister[OS_Harmonic_V52].writeLv = Super;
	OSRegister[OS_Harmonic_V53].writeLv = Super;
	OSRegister[OS_Harmonic_V54].writeLv = Super;
	OSRegister[OS_Harmonic_V55].writeLv = Super;
	OSRegister[OS_Harmonic_V56].writeLv = Super;
	OSRegister[OS_Harmonic_V57].writeLv = Super;
	OSRegister[OS_Harmonic_V58].writeLv = Super;
	OSRegister[OS_Harmonic_V59].writeLv = Super;
	OSRegister[OS_Harmonic_V60].writeLv = Super;
	OSRegister[OS_Harmonic_V61].writeLv = Super;
	OSRegister[OS_Harmonic_V62].writeLv = Super;
	OSRegister[OS_Harmonic_V63].writeLv = Super;
	OSRegister[OS_Harmonic_Z0].writeLv = Super;
	OSRegister[OS_Harmonic_Z1].writeLv = Super;
	OSRegister[OS_Harmonic_Z2].writeLv = Super;
	OSRegister[OS_Harmonic_Z3].writeLv = Super;
	OSRegister[OS_Harmonic_Z4].writeLv = Super;
	OSRegister[OS_Harmonic_Z5].writeLv = Super;
	OSRegister[OS_Harmonic_Z6].writeLv = Super;
	OSRegister[OS_Harmonic_Z7].writeLv = Super;
	OSRegister[OS_Harmonic_Z8].writeLv = Super;
	OSRegister[OS_Harmonic_Z9].writeLv = Super;
	OSRegister[OS_Harmonic_Z10].writeLv = Super;
	OSRegister[OS_Harmonic_Z11].writeLv = Super;
	OSRegister[OS_Harmonic_Z12].writeLv = Super;
	OSRegister[OS_Harmonic_Z13].writeLv = Super;
	OSRegister[OS_Harmonic_Z14].writeLv = Super;
	OSRegister[OS_Harmonic_Z15].writeLv = Super;
	OSRegister[OS_Harmonic_Z16].writeLv = Super;
	OSRegister[OS_Harmonic_Z17].writeLv = Super;
	OSRegister[OS_Harmonic_Z18].writeLv = Super;
	OSRegister[OS_Harmonic_Z19].writeLv = Super;
	OSRegister[OS_Harmonic_Z20].writeLv = Super;
	OSRegister[OS_Harmonic_Z21].writeLv = Super;
	OSRegister[OS_Harmonic_Z22].writeLv = Super;
	OSRegister[OS_Harmonic_Z23].writeLv = Super;
	OSRegister[OS_Harmonic_Z24].writeLv = Super;
	OSRegister[OS_Harmonic_Z25].writeLv = Super;
	OSRegister[OS_Harmonic_Z26].writeLv = Super;
	OSRegister[OS_Harmonic_Z27].writeLv = Super;
	OSRegister[OS_Harmonic_Z28].writeLv = Super;
	OSRegister[OS_Harmonic_Z29].writeLv = Super;
	OSRegister[OS_Harmonic_Z30].writeLv = Super;
	OSRegister[OS_Harmonic_Z31].writeLv = Super;
	OSRegister[OS_Harmonic_Z32].writeLv = Super;
	OSRegister[OS_Harmonic_Z33].writeLv = Super;
	OSRegister[OS_Harmonic_Z34].writeLv = Super;
	OSRegister[OS_Harmonic_Z35].writeLv = Super;
	OSRegister[OS_Harmonic_Z36].writeLv = Super;
	OSRegister[OS_Harmonic_Z37].writeLv = Super;
	OSRegister[OS_Harmonic_Z38].writeLv = Super;
	OSRegister[OS_Harmonic_Z39].writeLv = Super;
	OSRegister[OS_Harmonic_Z40].writeLv = Super;
	OSRegister[OS_Harmonic_Z41].writeLv = Super;
	OSRegister[OS_Harmonic_Z42].writeLv = Super;
	OSRegister[OS_Harmonic_Z43].writeLv = Super;
	OSRegister[OS_Harmonic_Z44].writeLv = Super;
	OSRegister[OS_Harmonic_Z45].writeLv = Super;
	OSRegister[OS_Harmonic_Z46].writeLv = Super;
	OSRegister[OS_Harmonic_Z47].writeLv = Super;
	OSRegister[OS_Harmonic_Z48].writeLv = Super;
	OSRegister[OS_Harmonic_Z49].writeLv = Super;
	OSRegister[OS_Harmonic_Z50].writeLv = Super;
	OSRegister[OS_Harmonic_Z51].writeLv = Super;
	OSRegister[OS_Harmonic_Z52].writeLv = Super;
	OSRegister[OS_Harmonic_Z53].writeLv = Super;
	OSRegister[OS_Harmonic_Z54].writeLv = Super;
	OSRegister[OS_Harmonic_Z55].writeLv = Super;
	OSRegister[OS_Harmonic_Z56].writeLv = Super;
	OSRegister[OS_Harmonic_Z57].writeLv = Super;
	OSRegister[OS_Harmonic_Z58].writeLv = Super;
	OSRegister[OS_Harmonic_Z59].writeLv = Super;
	OSRegister[OS_Harmonic_Z60].writeLv = Super;
	OSRegister[OS_Harmonic_Z61].writeLv = Super;
	OSRegister[OS_Harmonic_Z62].writeLv = Super;
	OSRegister[OS_Harmonic_Z63].writeLv = Super;
	OSRegister[OS_Freq].writeLv = Super;
	OSRegister[OS_Cloop_IN0].writeLv = Super;
	OSRegister[OS_Cloop_IN1].writeLv = Super;
	OSRegister[OS_Cloop_OUT].writeLv = Super;
	OSRegister[OS_Channel0].writeLv = Super;
	OSRegister[OS_Channel1].writeLv = Super;
	OSRegister[OS_HDC_TEMP].writeLv = Super;
	OSRegister[OS_HDC_Humidity].writeLv = Super;
	OSRegister[OS_PT100].writeLv = Super;
	OSRegister[OS_Voltage_R].writeLv = Super;
	OSRegister[OS_Voltage_S].writeLv = Super;
	OSRegister[OS_Voltage_T].writeLv = Super;
	OSRegister[OS_Voltage_UB].writeLv = Super;
	OSRegister[OS_IL1].writeLv = Super;
	OSRegister[OS_IL2].writeLv = Super;
	OSRegister[OS_IL3].writeLv = Super;
	OSRegister[OS_Current_exZI].writeLv = Super;
	OSRegister[OS_POWER_ACT].writeLv = Super;
	OSRegister[OS_POWER_APP].writeLv = Super;
	OSRegister[OS_POWER_F].writeLv = Super;
	OSRegister[OS_POWER_H].writeLv = Super;
	OSRegister[OS_Current_AVG].writeLv = Super;
	OSRegister[OS_Current_MAX].writeLv = Super;
	OSRegister[OS_Current_MIN].writeLv = Super;
	OSRegister[OS_CurrentUB].writeLv = Super;
	OSRegister[OS_Voltage_AVG].writeLv = Super;
	OSRegister[OS_Voltage_MAX].writeLv = Super;
	OSRegister[OS_Voltage_MIN].writeLv = Super;
	OSRegister[OS_F1].writeLv = Super;
	OSRegister[OS_F3].writeLv = Super;
	OSRegister[OS_F5].writeLv = Super;
	OSRegister[OS_F7].writeLv = Super;
	OSRegister[OS_F9].writeLv = Super;
	OSRegister[OS_F11].writeLv = Super;
	OSRegister[OS_F13].writeLv = Super;
	OSRegister[OS_F15].writeLv = Super;
	OSRegister[OS_F17].writeLv = Super;
	OSRegister[OS_F19].writeLv = Super;
	OSRegister[OS_F21].writeLv = Super;
	OSRegister[OS_F23].writeLv = Super;
	OSRegister[OS_F25].writeLv = Super;
	OSRegister[OS_F27].writeLv = Super;
	OSRegister[OS_F29].writeLv = Super;
	OSRegister[OS_F31].writeLv = Super;
	OSRegister[OS_F33].writeLv = Super;
	OSRegister[OS_F35].writeLv = Super;
	OSRegister[OS_F37].writeLv = Super;
	OSRegister[OS_F39].writeLv = Super;
	OSRegister[OS_F41].writeLv = Super;
	OSRegister[OS_F43].writeLv = Super;
	OSRegister[OS_F45].writeLv = Super;
	OSRegister[OS_F47].writeLv = Super;
	OSRegister[OS_F49].writeLv = Super;
	OSRegister[OS_F51].writeLv = Super;
	OSRegister[OS_PT_TEMP].writeLv = Super;
	OSRegister[OS_ADC_TEMP].writeLv = Super;
	OSRegister[OS_ADC_HUMI].writeLv = Super;
	OSRegister[OS_AI0].writeLv = Super;
	OSRegister[OS_AI1].writeLv = Super;
	OSRegister[OS_AO1].writeLv = Super;
	OSRegister[OS_LOAD_I].writeLv = Super;
	OSRegister[OS_LOAD_V].writeLv = Super;
	OSRegister[OS_LOAD_P].writeLv = Super;
	OSRegister[OS_LOAD_ZI].writeLv = Super;
	OSRegister[OS_Relay_Status].writeLv = Super;
	OSRegister[OS_MTR_LIFE_Days].writeLv = Super;
	OSRegister[OS_MTR_LIFE_Hrs].writeLv = Super;
	OSRegister[OS_MTR_CNT_Starts].writeLv = Super;
	OSRegister[OS_MTR_LIFE_Min].writeLv = Super;
	OSRegister[OS_STATUS_PLI].writeLv = Super;
	OSRegister[OS_STATUS_PLV].writeLv = Super;
	OSRegister[OS_REV_ONOFF].writeLv = Admin;
	OSRegister[OS_REV_Threshold].writeLv = Admin;
	OSRegister[OS_REV_Duration].writeLv = Admin;
	OSRegister[OS_OC_STATUS].writeLv = Admin;
	OSRegister[OS_OC_Threshold].writeLv = Admin;
	OSRegister[OS_OC_Duration].writeLv = Admin;
	OSRegister[OS_INV_Threshold].writeLv = Admin;
	OSRegister[OS_INV_CLASS].writeLv = Admin;
	OSRegister[OS_UC_Threshold].writeLv = Admin;
	OSRegister[OS_UC_Duration].writeLv = Admin;
	OSRegister[OS_SC_Threshold].writeLv = Admin;
	OSRegister[OS_SC_Duration].writeLv = Admin;
	OSRegister[OS_I_PL_ONOFF].writeLv = Admin;
	OSRegister[OS_I_PL_Duration].writeLv = Admin;
	OSRegister[OS_I_UB_Threshold].writeLv = Admin;
	OSRegister[OS_I_UB_Duration].writeLv = Admin;
	OSRegister[OS_STALL_Threshold].writeLv = Admin;
	OSRegister[OS_STALL_Duration].writeLv = Admin;
	OSRegister[OS_JAM_Threshold].writeLv = Admin;
	OSRegister[OS_JAM_Duration].writeLv = Admin;
	OSRegister[OS_EF_Threshold].writeLv = Admin;
	OSRegister[OS_EF_Duration].writeLv = Admin;
	OSRegister[OS_EF_InEX].writeLv = Admin;
	OSRegister[OS_EF_CT_Numer].writeLv = Admin;
	OSRegister[OS_EF_CT_Denom].writeLv = Admin;
	OSRegister[OS_CT_Numer].writeLv = Admin;
	OSRegister[OS_CT_Denom].writeLv = Admin;
	OSRegister[OS_V_REV_Rate].writeLv = Admin;
	OSRegister[OS_V_REV_STATUS].writeLv = Admin;
	OSRegister[OS_OV_Threshold].writeLv = Admin;
	OSRegister[OS_OV_Duration].writeLv = Admin;
	OSRegister[OS_UV_Threshold].writeLv = Admin;
	OSRegister[OS_UV_Duration].writeLv = Admin;
	OSRegister[OS_V_PL_Threshold].writeLv = Admin;
	OSRegister[OS_V_PL_Duration].writeLv = Admin;
	OSRegister[OS_V_UB_Threshold].writeLv = Admin;
	OSRegister[OS_V_UB_Duration].writeLv = Admin;
	OSRegister[OS_OF_FREQ].writeLv = Admin;
	OSRegister[OS_POWER_RATE].writeLv = Admin;
	OSRegister[OS_OP_Threshold].writeLv = Admin;
	OSRegister[OS_OP_Duration].writeLv = Admin;
	OSRegister[OS_UP_Threshold].writeLv = Admin;
	OSRegister[OS_UP_Duration].writeLv = Admin;
	OSRegister[OS_OPF_Threshold].writeLv = Admin;
	OSRegister[OS_OPF_Duration].writeLv = Admin;
	OSRegister[OS_UPF_Threshold].writeLv = Admin;
	OSRegister[OS_UPF_Duration].writeLv = Admin;
	OSRegister[OS_F_Rated].writeLv = Admin;
	OSRegister[OS_SHOW_HDISPLAY].writeLv = Admin;
	OSRegister[OS_SHOW_HDISPLAY_V].writeLv = Admin;
	OSRegister[OS_SHOW_I].writeLv = Admin;
	OSRegister[OS_SHOW_V].writeLv = Admin;
	OSRegister[OS_SHOW_P].writeLv = Admin;
	OSRegister[OS_SHOW_H].writeLv = Admin;
	OSRegister[OS_SHOW_T].writeLv = Admin;
	OSRegister[OS_SHOW_420].writeLv = Admin;
	OSRegister[OS_SHOW_LOAD].writeLv = Admin;
	OSRegister[OS_SHOW_Motor].writeLv = Admin;
	OSRegister[OS_SHOW_LOGIC].writeLv = Admin;
	OSRegister[OS_SHOW_Speed].writeLv = Admin;
	OSRegister[OS_SHOW_EnergySave].writeLv = Admin;
	OSRegister[OS_Brightness].writeLv = Admin;
	OSRegister[OS_EVT1_TYPE].writeLv = Super;
	OSRegister[OS_EVT1_INT].writeLv = Super;
	OSRegister[OS_EVT1_FRACTION].writeLv = Super;
	OSRegister[OS_EVT1_HH].writeLv = Super;
	OSRegister[OS_EVT1_MM].writeLv = Super;
	OSRegister[OS_EVT1_SS].writeLv = Super;
	OSRegister[OS_EVT1_YYYY].writeLv = Super;
	OSRegister[OS_EVT1_MN].writeLv = Super;
	OSRegister[OS_EVT1_DD].writeLv = Super;
	OSRegister[OS_EVT1_R].writeLv = Super;
	OSRegister[OS_EVT1_S].writeLv = Super;
	OSRegister[OS_EVT1_T].writeLv = Super;
	OSRegister[OS_EVT1_AP].writeLv = Super;
	OSRegister[OS_EVT1_RP].writeLv = Super;
	OSRegister[OS_EVT1_PF].writeLv = Super;
	OSRegister[OS_EVT1_IL1].writeLv = Super;
	OSRegister[OS_EVT1_IL2].writeLv = Super;
	OSRegister[OS_EVT1_IL3].writeLv = Super;
	OSRegister[OS_EVT1_GND].writeLv = Super;
	OSRegister[OS_EVT2_TYPE].writeLv = Super;
	OSRegister[OS_EVT2_INT].writeLv = Super;
	OSRegister[OS_EVT2_FRACTION].writeLv = Super;
	OSRegister[OS_EVT2_HH].writeLv = Super;
	OSRegister[OS_EVT2_MM].writeLv = Super;
	OSRegister[OS_EVT2_SS].writeLv = Super;
	OSRegister[OS_EVT2_YYYY].writeLv = Super;
	OSRegister[OS_EVT2_MN].writeLv = Super;
	OSRegister[OS_EVT2_DD].writeLv = Super;
	OSRegister[OS_EVT2_R].writeLv = Super;
	OSRegister[OS_EVT2_S].writeLv = Super;
	OSRegister[OS_EVT2_T].writeLv = Super;
	OSRegister[OS_EVT2_AP].writeLv = Super;
	OSRegister[OS_EVT2_RP].writeLv = Super;
	OSRegister[OS_EVT2_PF].writeLv = Super;
	OSRegister[OS_EVT2_IL1].writeLv = Super;
	OSRegister[OS_EVT2_IL2].writeLv = Super;
	OSRegister[OS_EVT2_IL3].writeLv = Super;
	OSRegister[OS_EVT2_GND].writeLv = Super;
	OSRegister[OS_EVT3_TYPE].writeLv = Super;
	OSRegister[OS_EVT3_INT].writeLv = Super;
	OSRegister[OS_EVT3_FRACTION].writeLv = Super;
	OSRegister[OS_EVT3_HH].writeLv = Super;
	OSRegister[OS_EVT3_MM].writeLv = Super;
	OSRegister[OS_EVT3_SS].writeLv = Super;
	OSRegister[OS_EVT3_YYYY].writeLv = Super;
	OSRegister[OS_EVT3_MN].writeLv = Super;
	OSRegister[OS_EVT3_DD].writeLv = Super;
	OSRegister[OS_EVT3_R].writeLv = Super;
	OSRegister[OS_EVT3_S].writeLv = Super;
	OSRegister[OS_EVT3_T].writeLv = Super;
	OSRegister[OS_EVT3_AP].writeLv = Super;
	OSRegister[OS_EVT3_RP].writeLv = Super;
	OSRegister[OS_EVT3_PF].writeLv = Super;
	OSRegister[OS_EVT3_IL1].writeLv = Super;
	OSRegister[OS_EVT3_IL2].writeLv = Super;
	OSRegister[OS_EVT3_IL3].writeLv = Super;
	OSRegister[OS_EVT3_GND].writeLv = Admin;
	OSRegister[OS_PHASES_Nbr].writeLv = Admin;
	OSRegister[OS_ALR_STATUS].writeLv = Admin;
	OSRegister[OS_ALR_OC].writeLv = Admin;
	OSRegister[OS_ALR_TempOver].writeLv = Admin;
	OSRegister[OS_ALR_TempUnder].writeLv = Admin;
	OSRegister[OS_ALR_HumOver].writeLv = Admin;
	OSRegister[OS_ALR_HumUnder].writeLv = Admin;
	OSRegister[OS_ALR_PT100Over].writeLv = Admin;
	OSRegister[OS_ALR_PT100Under].writeLv = Admin;
	OSRegister[OS_ALR_420AOver].writeLv = Admin;
	OSRegister[OS_Reseved0].writeLv = Admin;
	OSRegister[OS_ALR_420BOver].writeLv = Admin;
	OSRegister[OS_Reseved1].writeLv = Admin;
	OSRegister[OS_ALR_HarmonicTarget].writeLv = Admin;
	OSRegister[OS_ALR_HarmonicOder].writeLv = Admin;
	OSRegister[OS_ALR_HarmonicPercent].writeLv = Admin;
	OSRegister[OS_ALR_MotorDay].writeLv = Admin;
	OSRegister[OS_ALR_MotorCount].writeLv = Admin;
	OSRegister[OS_ALR_MODE].writeLv = Admin;
	OSRegister[OS_EOCR_Year].writeLv = Admin;
	OSRegister[OS_EOCR_Month].writeLv = Admin;
	OSRegister[OS_EOCR_Day].writeLv = Admin;
	OSRegister[OS_EOCR_Hour].writeLv = Admin;
	OSRegister[OS_EOCR_Min].writeLv = Admin;
	OSRegister[OS_EOCR_SEC].writeLv = Admin;
	OSRegister[OS_EOCR_TimeSync].writeLv = Admin;
	OSRegister[OS_EOCR_Curloop].writeLv = Admin;
	OSRegister[OS_Modbus_Select].writeLv = Admin;
	OSRegister[OS_Modbus_IP1].writeLv = Admin;
	OSRegister[OS_Modbus_IP2].writeLv = Admin;
	OSRegister[OS_Modbus_IP3].writeLv = Admin;
	OSRegister[OS_Modbus_IP4].writeLv = Admin;
	OSRegister[OS_Modbus_Sub1].writeLv = Admin;
	OSRegister[OS_Modbus_Sub2].writeLv = Admin;
	OSRegister[OS_Modbus_Sub3].writeLv = Admin;
	OSRegister[OS_Modbus_Sub4].writeLv = Admin;
	OSRegister[OS_Modbus_Gate1].writeLv = Admin;
	OSRegister[OS_Modbus_Gate2].writeLv = Admin;
	OSRegister[OS_Modbus_Gate3].writeLv = Admin;
	OSRegister[OS_Modbus_Gate4].writeLv = Admin;
	OSRegister[OS_Modbus_MAC1].writeLv = Admin;
	OSRegister[OS_Modbus_MAC2].writeLv = Admin;
	OSRegister[OS_Modbus_MAC3].writeLv = Admin;
	OSRegister[OS_Modbus_MAC4].writeLv = Admin;
	OSRegister[OS_Modbus_MAC5].writeLv = Admin;
	OSRegister[OS_Modbus_MAC6].writeLv = Admin;
	OSRegister[OS_SNTP_IP1].writeLv = Admin;
	OSRegister[OS_SNTP_IP2].writeLv = Admin;
	OSRegister[OS_SNTP_IP3].writeLv = Admin;
	OSRegister[OS_SNTP_IP4].writeLv = Admin;
	OSRegister[OS_Modbus_ID].writeLv = Admin;
	OSRegister[OS_Modbus_Boardrate].writeLv = Admin;
	OSRegister[OS_RST_Mode].writeLv = Admin;
	OSRegister[OS_RST_Duration].writeLv = Admin;
	OSRegister[OS_YD_OnOff].writeLv = Admin;
	OSRegister[OS_FAIL_SAFE].writeLv = Admin;
	OSRegister[OS_CurrentLoop_Rage].writeLv = Admin;
	OSRegister[OS_Remote_ONOFF].writeLv = Admin;
	OSRegister[OS_PW_STATUS].writeLv = Admin;
	OSRegister[OS_PW_VALUE1].writeLv = Admin;
	OSRegister[OS_PW_VALUE2].writeLv = Admin;
	OSRegister[OS_PW_VALUE3].writeLv = Admin;
	OSRegister[OS_PW_VALUE4].writeLv = Admin;
	OSRegister[OS_FRESET].writeLv = Admin;
//	OSRegister[OS_Motor_Day].writeLv = Super;
//	OSRegister[OS_Motor_Hour].writeLv = Super;
//	OSRegister[OS_Motor_CountOfStart].writeLv = Super;
	OSRegister[OS_Motor_Reset_Confirm].writeLv = Admin;
	OSRegister[OS_EOCR_RUN_day].writeLv = Super;
	OSRegister[OS_EOCR_RUN_Hour].writeLv = Super;
	OSRegister[OS_EOCR_Version].writeLv = Admin;
	OSRegister[OS_PW1].writeLv = Everyone;
	OSRegister[OS_PW2].writeLv = Everyone;
	OSRegister[OS_PW3].writeLv = Everyone;
	OSRegister[OS_PW4].writeLv = Everyone;
	OSRegister[OS_RESTART].writeLv = Super;
	OSRegister[OS_Level].writeLv = Super;
	OSRegister[OS_Admin].writeLv = Everyone;
	OSRegister[OS_Engineer].writeLv = Everyone;
	OSRegister[OS_Super].writeLv = Everyone;
	OSRegister[OS_RLY_PRTOECT].writeLv = Super;
	OSRegister[OS_RLY_ARM].writeLv = Super;
	OSRegister[OS_RLY_Z].writeLv = Super;
	OSRegister[OS_RLY_LOGIC0].writeLv = Super;
	OSRegister[OS_RLY_LOGIC1].writeLv = Super;
	OSRegister[OS_OC_FAULT].writeLv = Super;
	OSRegister[OS_UC_FAULT].writeLv = Super;
	OSRegister[OS_SC_FAULT].writeLv = Super;
	OSRegister[OS_IPL_FAULT].writeLv = Super;
	OSRegister[OS_IUB_FAULT].writeLv = Super;
	OSRegister[OS_STALL_FAULT].writeLv = Super;
	OSRegister[OS_JAM_FAULT].writeLv = Super;
	OSRegister[OS_EF_FAULT].writeLv = Super;
	OSRegister[OS_OV_FAULT].writeLv = Super;
	OSRegister[OS_UV_FAULT].writeLv = Super;
	OSRegister[OS_VPL_FAULT].writeLv = Super;
	OSRegister[OS_VUB_FAULT].writeLv = Super;
	OSRegister[OS_OVF_FAULT].writeLv = Super;
	OSRegister[OS_OP_FAULT].writeLv = Super;
	OSRegister[OS_UP_FAULT].writeLv = Super;
	OSRegister[OS_OPF_FAULT].writeLv = Super;
	OSRegister[OS_UPF_FAULT].writeLv = Super;
	OSRegister[OS_Rev_I_FAULT].writeLv = Super;
	OSRegister[OS_Rev_V_FAULT].writeLv = Super;
	OSRegister[OS_MOTOR_STATUS].writeLv = Super;
	OSRegister[OS_Alert_FAULT].writeLv = Super;
	OSRegister[OS_LOGIC0_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC0_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC0_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC0_Result].writeLv = Admin;
	OSRegister[OS_LOGIC1_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC1_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC1_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC1_Result].writeLv = Admin;
	OSRegister[OS_LOGIC2_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC2_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC2_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC2_Result].writeLv = Admin;
	OSRegister[OS_LOGIC3_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC3_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC3_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC3_Result].writeLv = Admin;
	OSRegister[OS_LOGIC4_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC4_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC4_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC4_Result].writeLv = Admin;
	OSRegister[OS_LOGIC5_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC5_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC5_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC5_Result].writeLv = Admin;
	OSRegister[OS_LOGIC6_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC6_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC6_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC6_Result].writeLv = Admin;
	OSRegister[OS_LOGIC7_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC7_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC7_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC7_Result].writeLv = Admin;
	OSRegister[OS_LOGIC8_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC8_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC8_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC8_Result].writeLv = Admin;
	OSRegister[OS_LOGIC9_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC9_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC9_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC9_Result].writeLv = Admin;
	OSRegister[OS_LOGIC10_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC10_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC10_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC10_Result].writeLv = Admin;
	OSRegister[OS_LOGIC11_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC11_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC11_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC11_Result].writeLv = Admin;
	OSRegister[OS_LOGIC12_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC12_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC12_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC12_Result].writeLv = Admin;
	OSRegister[OS_LOGIC13_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC13_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC13_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC13_Result].writeLv = Admin;
	OSRegister[OS_LOGIC14_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC14_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC14_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC14_Result].writeLv = Admin;
	OSRegister[OS_LOGIC15_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC15_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC15_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC15_Result].writeLv = Admin;
	OSRegister[OS_LOGIC16_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC16_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC16_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC16_Result].writeLv = Admin;
	OSRegister[OS_LOGIC17_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC17_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC17_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC17_Result].writeLv = Admin;
	OSRegister[OS_LOGIC18_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC18_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC18_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC18_Result].writeLv = Admin;
	OSRegister[OS_LOGIC19_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC19_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC19_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC19_Result].writeLv = Admin;
	OSRegister[OS_LOGIC20_CMD].writeLv = Admin;
	OSRegister[OS_LOGIC20_OBJ0].writeLv = Admin;
	OSRegister[OS_LOGIC20_OBJ1].writeLv = Admin;
	OSRegister[OS_LOGIC20_Result].writeLv = Admin;
	OSRegister[OS_LOGIC_IN1].writeLv = Admin;
	OSRegister[OS_LOGIC_IN2].writeLv = Admin;
	OSRegister[OS_LOGIC_OUT1].writeLv = Admin;
	OSRegister[OS_LOGIC_OUT2].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer0].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer1].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer2].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer3].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer4].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer5].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer6].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer7].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer8].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer9].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer10].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer11].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer12].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer13].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer14].writeLv = Admin;
	OSRegister[OS_LOGIC_Buffer15].writeLv = Admin;
	OSRegister[OS_Remap_0].writeLv = Super;
	OSRegister[OS_Remap_1].writeLv = Super;
	OSRegister[OS_Remap_2].writeLv = Super;
	OSRegister[OS_Remap_3].writeLv = Super;
	OSRegister[OS_Remap_4].writeLv = Super;
	OSRegister[OS_Remap_5].writeLv = Super;
	OSRegister[OS_Remap_6].writeLv = Super;
	OSRegister[OS_Remap_7].writeLv = Super;
	OSRegister[OS_Remap_8].writeLv = Super;
	OSRegister[OS_Remap_9].writeLv = Super;
	OSRegister[OS_Remap_10].writeLv = Super;
	OSRegister[OS_Remap_11].writeLv = Super;
	OSRegister[OS_Remap_12].writeLv = Super;
	OSRegister[OS_Remap_13].writeLv = Super;
	OSRegister[OS_Remap_14].writeLv = Super;
	OSRegister[OS_Remap_15].writeLv = Super;
	OSRegister[OS_Remap_16].writeLv = Super;
	OSRegister[OS_Remap_17].writeLv = Super;
	OSRegister[OS_Remap_18].writeLv = Super;
	OSRegister[OS_Remap_19].writeLv = Super;
	OSRegister[OS_Remap_20].writeLv = Super;
	OSRegister[OS_Remap_21].writeLv = Super;
	OSRegister[OS_Remap_22].writeLv = Super;
	OSRegister[OS_Remap_23].writeLv = Super;
	OSRegister[OS_Remap_24].writeLv = Super;
	OSRegister[OS_Remap_25].writeLv = Super;
	OSRegister[OS_Remap_26].writeLv = Super;
	OSRegister[OS_Remap_27].writeLv = Super;
	OSRegister[OS_Remap_28].writeLv = Super;
	OSRegister[OS_Remap_29].writeLv = Super;
	OSRegister[OS_Remap_30].writeLv = Super;
	OSRegister[OS_Remap_31].writeLv = Super;
	OSRegister[OS_Remap_32].writeLv = Super;
	OSRegister[OS_Remap_33].writeLv = Super;
	OSRegister[OS_Remap_34].writeLv = Super;
	OSRegister[OS_Remap_35].writeLv = Super;
	OSRegister[OS_Remap_36].writeLv = Super;
	OSRegister[OS_Remap_37].writeLv = Super;
	OSRegister[OS_Remap_38].writeLv = Super;
	OSRegister[OS_Remap_61].writeLv = Super;
	OSRegister[OS_Remap_62].writeLv = Super;
	OSRegister[OS_Remap_63].writeLv = Super;
	OSRegister[OS_Remap_64].writeLv = Super;
	OSRegister[OS_Remap_65].writeLv = Super;
	OSRegister[OS_Remap_66].writeLv = Super;
	OSRegister[OS_Remap_67].writeLv = Super;
	OSRegister[OS_Remap_68].writeLv = Super;
	OSRegister[OS_Remap_69].writeLv = Super;
	OSRegister[OS_Remap_70].writeLv = Super;
	OSRegister[OS_Remap_71].writeLv = Super;
	OSRegister[OS_Remap_72].writeLv = Super;
	OSRegister[OS_Remap_73].writeLv = Super;
	OSRegister[OS_Remap_74].writeLv = Super;
	OSRegister[OS_Remap_75].writeLv = Super;
	OSRegister[OS_Remap_76].writeLv = Super;
	OSRegister[OS_Remap_77].writeLv = Super;
	OSRegister[OS_Remap_78].writeLv = Super;
	OSRegister[OS_Remap_79].writeLv = Super;
	OSRegister[OS_Remap_80].writeLv = Super;
	OSRegister[OS_Remap_81].writeLv = Super;
	OSRegister[OS_Remap_82].writeLv = Super;
	OSRegister[OS_Remap_83].writeLv = Super;
	OSRegister[OS_Remap_84].writeLv = Super;
	OSRegister[OS_Remap_85].writeLv = Super;
	OSRegister[OS_Remap_86].writeLv = Super;
	OSRegister[OS_Remap_87].writeLv = Super;
	OSRegister[OS_Remap_88].writeLv = Super;
	OSRegister[OS_Remap_89].writeLv = Super;
	OSRegister[OS_Remap_90].writeLv = Super;
	OSRegister[OS_Remap_91].writeLv = Super;
	OSRegister[OS_Remap_92].writeLv = Super;
	OSRegister[OS_Remap_93].writeLv = Super;
	OSRegister[OS_Remap_94].writeLv = Super;
	OSRegister[OS_Remap_95].writeLv = Super;
	OSRegister[OS_Remap_96].writeLv = Super;
	OSRegister[OS_Remap_97].writeLv = Super;
	OSRegister[OS_Remap_98].writeLv = Super;
	OSRegister[OS_Remap_99].writeLv = Super;
	OSRegister[OS_Remap_100].writeLv = Super;
	OSRegister[OS_Remap_101].writeLv = Super;
	OSRegister[OS_Remap_102].writeLv = Super;
	OSRegister[OS_Remap_103].writeLv = Super;
	OSRegister[OS_Remap_104].writeLv = Super;
	OSRegister[OS_Remap_105].writeLv = Super;
	OSRegister[OS_Remap_106].writeLv = Super;
	OSRegister[OS_Remap_107].writeLv = Super;
	OSRegister[OS_Remap_108].writeLv = Super;
	OSRegister[OS_Remap_109].writeLv = Super;
	OSRegister[OS_Remap_110].writeLv = Super;
	OSRegister[OS_Remap_111].writeLv = Super;
	OSRegister[OS_Remap_112].writeLv = Super;
	OSRegister[OS_Remap_113].writeLv = Super;
	OSRegister[OS_Remap_114].writeLv = Super;
	OSRegister[OS_Remap_115].writeLv = Super;
	OSRegister[OS_Remap_116].writeLv = Super;
	OSRegister[OS_Remap_117].writeLv = Super;
	OSRegister[OS_Remap_118].writeLv = Super;
	OSRegister[OS_Remap_119].writeLv = Super;
	OSRegister[OS_Remap_120].writeLv = Super;



	OSRegister[OS_CTRatio_Value].writeLv = Admin;
	OSRegister[OS_SETRTC_YY].writeLv = Admin;
	OSRegister[OS_SETRTC_MM].writeLv = Admin;
	OSRegister[OS_SETRTC_DD].writeLv = Admin;
	OSRegister[OS_SETRTC_HH].writeLv = Admin;
	OSRegister[OS_SETRTC_M].writeLv = Admin;
	OSRegister[OS_SETRTC_SS].writeLv = Admin;
	OSRegister[OS_SET_RTC].writeLv = Admin;
	OSRegister[OS_SERIALNUM0].writeLv = Super;
	OSRegister[OS_SERIALNUM1].writeLv = Super;
	OSRegister[OS_SERIALNUM2].writeLv = Super;
	OSRegister[OS_SERIALNUM3].writeLv = Super;
	OSRegister[OS_SERIALNUM4].writeLv = Super;
	OSRegister[OS_SERIALNUM5].writeLv = Super;
	OSRegister[OS_Watchdog].writeLv = Super;
	OSRegister[OS_QSPI_Write].writeLv = Engineer;
	OSRegister[OS_Remote_FRESET].writeLv = Engineer;
	OSRegister[OS_Remote_Restart].writeLv = Engineer;
	OSRegister[OS_Remote_Restore].writeLv = Engineer;
	OSRegister[OS_Command].writeLv = Super;
	OSRegister[OS_Defult_Save].writeLv = Super;
	OSRegister[OS_Kwh_Update].writeLv = Super;
	OSRegister[OS_rKwh_Update].writeLv = Super;

	OSRegister[OS_LowData_READ].writeLv = Admin;
	OSRegister[OS_LowData_SELECT].writeLv = Admin;



	OSRegister[OS_R_Gain].readLv = Engineer;
	OSRegister[OS_R_Offset].readLv = Engineer;
	OSRegister[OS_R_Phase].readLv = Engineer;
	OSRegister[OS_S_Gain].readLv = Engineer;
	OSRegister[OS_S_Offset].readLv = Engineer;
	OSRegister[OS_S_Phase].readLv = Engineer;
	OSRegister[OS_T_Gain].readLv = Engineer;
	OSRegister[OS_T_Offset].readLv = Engineer;
	OSRegister[OS_T_Phase].readLv = Engineer;
	OSRegister[OS_L12_Gain].readLv = Engineer;
	OSRegister[OS_L12_Offset].readLv = Engineer;
	OSRegister[OS_L12_Phase].readLv = Engineer;
	OSRegister[OS_L23_Gain].readLv = Engineer;
	OSRegister[OS_L23_Offset].readLv = Engineer;
	OSRegister[OS_L23_Phase].readLv = Engineer;
	OSRegister[OS_L31_Gain].readLv = Engineer;
	OSRegister[OS_L31_Offset].readLv = Engineer;
	OSRegister[OS_L31_Phase].readLv = Engineer;
	OSRegister[OS_inZ_Gain].readLv = Engineer;
	OSRegister[OS_inZ_Offset].readLv = Engineer;
	OSRegister[OS_inZ_Phase].readLv = Engineer;
	OSRegister[OS_exZ_Gain].readLv = Engineer;
	OSRegister[OS_exZ_Offset].readLv = Engineer;
	OSRegister[OS_exZ_Phase].readLv = Engineer;
	OSRegister[OS_LoopIN_Slope0].readLv = Engineer;
	OSRegister[OS_LoopIN_Intercept0].readLv = Engineer;
	OSRegister[OS_LoopIN_Slope1].readLv = Engineer;
	OSRegister[OS_LoopIN_Intercept1].readLv = Engineer;
	OSRegister[OS_LoopOUT_Slope0].readLv = Engineer;
	OSRegister[OS_LoopOUT_Intercept0].readLv = Engineer;
	OSRegister[OS_PT100_Slope].readLv = Engineer;
	OSRegister[OS_PT100_Intercepte].readLv = Engineer;
	OSRegister[OS_DL12_Slope].readLv = Engineer;
	OSRegister[OS_DL12_intercepte].readLv = Engineer;
	OSRegister[OS_DL23_Slope].readLv = Engineer;
	OSRegister[OS_DL23_intercepte].readLv = Engineer;
	OSRegister[OS_DL31_Slope].readLv = Engineer;
	OSRegister[OS_DL31_intercepte].readLv = Engineer;
	OSRegister[OS_DEF_R_Gain].readLv = Engineer;
	OSRegister[OS_DEF_R_Offset].readLv = Engineer;
	OSRegister[OS_DEF_R_Phase].readLv = Engineer;
	OSRegister[OS_DEF_S_Gain].readLv = Engineer;
	OSRegister[OS_DEF_S_Offset].readLv = Engineer;
	OSRegister[OS_DEF_S_Phase].readLv = Engineer;
	OSRegister[OS_DEF_T_Gain].readLv = Engineer;
	OSRegister[OS_DEF_T_Offset].readLv = Engineer;
	OSRegister[OS_DEF_T_Phase].readLv = Engineer;
	OSRegister[OS_DEF_L12_Gain].readLv = Engineer;
	OSRegister[OS_DEF_L12_Offset].readLv = Engineer;
	OSRegister[OS_DEF_L12_Phase].readLv = Engineer;
	OSRegister[OS_DEF_L23_Gain].readLv = Engineer;
	OSRegister[OS_DEF_L23_Offset].readLv = Engineer;
	OSRegister[OS_DEF_L23_Phase].readLv = Engineer;
	OSRegister[OS_DEF_L31_Gain].readLv = Engineer;
	OSRegister[OS_DEF_L31_Offset].readLv = Engineer;
	OSRegister[OS_DEF_L31_Phase].readLv = Engineer;
	OSRegister[OS_DEF_inZ_Gain].readLv = Engineer;
	OSRegister[OS_DEF_inZ_Offset].readLv = Engineer;
	OSRegister[OS_DEF_inZ_Phase].readLv = Engineer;
	OSRegister[OS_DEF_exZ_Gain].readLv = Engineer;
	OSRegister[OS_DEF_exZ_Offset].readLv = Engineer;
	OSRegister[OS_DEF_exZ_Phase].readLv = Engineer;
	OSRegister[OS_DEF_LoopIN_Slope0].readLv = Engineer;
	OSRegister[OS_DEF_LoopIN_Intercept0].readLv = Engineer;
	OSRegister[OS_DEF_LoopIN_Slope1].readLv = Engineer;
	OSRegister[OS_DEF_LoopIN_Intercept1].readLv = Engineer;
	OSRegister[OS_DEF_LoopOUT_Slope0].readLv = Engineer;
	OSRegister[OS_DEF_LoopOUT_Intercept0].readLv = Engineer;
	OSRegister[OS_DEF_PT100_Slope].readLv = Engineer;
	OSRegister[OS_DEF_PT100_Intercepte].readLv = Engineer;
	OSRegister[OS_DEF_DL12_Slope].readLv = Engineer;
	OSRegister[OS_DEF_DL12_intercepte].readLv = Engineer;
	OSRegister[OS_DEF_DL23_Slope].readLv = Engineer;
	OSRegister[OS_DEF_DL23_intercepte].readLv = Engineer;
	OSRegister[OS_DEF_DL31_Slope].readLv = Engineer;
	OSRegister[OS_DEF_DL31_intercepte].readLv = Engineer;
	OSRegister[OS_I1_NUM0].readLv = Engineer;
	OSRegister[OS_I1_NUM1].readLv = Engineer;
	OSRegister[OS_I1_NUM2].readLv = Engineer;
	OSRegister[OS_I1_NUM3].readLv = Engineer;
	OSRegister[OS_I1_NUM4].readLv = Engineer;
	OSRegister[OS_I1_NUM5].readLv = Engineer;
	OSRegister[OS_I2_NUM0].readLv = Engineer;
	OSRegister[OS_I2_NUM1].readLv = Engineer;
	OSRegister[OS_I2_NUM2].readLv = Engineer;
	OSRegister[OS_I2_NUM3].readLv = Engineer;
	OSRegister[OS_I2_NUM4].readLv = Engineer;
	OSRegister[OS_I2_NUM5].readLv = Engineer;
	OSRegister[OS_I3_NUM0].readLv = Engineer;
	OSRegister[OS_I3_NUM1].readLv = Engineer;
	OSRegister[OS_I3_NUM2].readLv = Engineer;
	OSRegister[OS_I3_NUM3].readLv = Engineer;
	OSRegister[OS_I3_NUM4].readLv = Engineer;
	OSRegister[OS_I3_NUM5].readLv = Engineer;
	OSRegister[OS_L12_NUM0].readLv = Engineer;
	OSRegister[OS_L12_NUM1].readLv = Engineer;
	OSRegister[OS_L12_NUM2].readLv = Engineer;
	OSRegister[OS_L12_NUM3].readLv = Engineer;
	OSRegister[OS_L12_NUM4].readLv = Engineer;
	OSRegister[OS_L12_NUM5].readLv = Engineer;
	OSRegister[OS_L23_NUM0].readLv = Engineer;
	OSRegister[OS_L23_NUM1].readLv = Engineer;
	OSRegister[OS_L23_NUM2].readLv = Engineer;
	OSRegister[OS_L23_NUM3].readLv = Engineer;
	OSRegister[OS_L23_NUM4].readLv = Engineer;
	OSRegister[OS_L23_NUM5].readLv = Engineer;
	OSRegister[OS_L31_NUM0].readLv = Engineer;
	OSRegister[OS_L31_NUM1].readLv = Engineer;
	OSRegister[OS_L31_NUM2].readLv = Engineer;
	OSRegister[OS_L31_NUM3].readLv = Engineer;
	OSRegister[OS_L31_NUM4].readLv = Engineer;
	OSRegister[OS_L31_NUM5].readLv = Engineer;
	OSRegister[OS_exZ_NUM0].readLv = Engineer;
	OSRegister[OS_exZ_NUM1].readLv = Engineer;
	OSRegister[OS_exZ_NUM2].readLv = Engineer;
	OSRegister[OS_exZ_NUM3].readLv = Engineer;
	OSRegister[OS_exZ_NUM4].readLv = Engineer;
	OSRegister[OS_exZ_NUM5].readLv = Engineer;
	OSRegister[OS_inZ_NUM0].readLv = Engineer;
	OSRegister[OS_inZ_NUM1].readLv = Engineer;
	OSRegister[OS_inZ_NUM2].readLv = Engineer;
	OSRegister[OS_inZ_NUM3].readLv = Engineer;
	OSRegister[OS_inZ_NUM4].readLv = Engineer;
	OSRegister[OS_inZ_NUM5].readLv = Engineer;
	OSRegister[OS_Reverse_I].readLv = Admin;
	OSRegister[OS_Reverse_V].readLv = Admin;
	OSRegister[OS_R_HS0].readLv = Admin;
	OSRegister[OS_R_HS1].readLv = Admin;
	OSRegister[OS_S_HS0].readLv = Admin;
	OSRegister[OS_S_HS1].readLv = Admin;
	OSRegister[OS_T_HS0].readLv = Admin;
	OSRegister[OS_T_HS1].readLv = Admin;
	OSRegister[OS_L12_HS0].readLv = Admin;
	OSRegister[OS_L12_HS1].readLv = Admin;
	OSRegister[OS_L23_HS0].readLv = Admin;
	OSRegister[OS_L23_HS1].readLv = Admin;
	OSRegister[OS_L31_HS0].readLv = Admin;
	OSRegister[OS_L31_HS1].readLv = Admin;
	OSRegister[OS_inZ_HS0].readLv = Admin;
	OSRegister[OS_inZ_HS1].readLv = Admin;
	OSRegister[OS_exZ_HS0].readLv = Admin;
	OSRegister[OS_exZ_HS1].readLv = Admin;
	OSRegister[OS_R_HS_PTP0].readLv = Admin;
	OSRegister[OS_R_HS_PTP1].readLv = Admin;
	OSRegister[OS_S_HS_PTP0].readLv = Admin;
	OSRegister[OS_S_HS_PTP1].readLv = Admin;
	OSRegister[OS_T_HS_PTP0].readLv = Admin;
	OSRegister[OS_T_HS_PTP1].readLv = Admin;
	OSRegister[OS_L12_HS_PTP0].readLv = Admin;
	OSRegister[OS_L12_HS_PTP1].readLv = Admin;
	OSRegister[OS_L23_HS_PTP0].readLv = Admin;
	OSRegister[OS_L23_HS_PTP1].readLv = Admin;
	OSRegister[OS_L31_HS_PTP0].readLv = Admin;
	OSRegister[OS_L31_HS_PTP1].readLv = Admin;
	OSRegister[OS_inZ_HS_PTP0].readLv = Admin;
	OSRegister[OS_inZ_HS_PTP1].readLv = Admin;
	OSRegister[OS_exZ_HS_PTP0].readLv = Admin;
	OSRegister[OS_exZ_HS_PTP1].readLv = Admin;
	OSRegister[OS_DRMS0].readLv = Admin;
	OSRegister[OS_DRMS1].readLv = Admin;
	OSRegister[OS_DRMS2].readLv = Admin;
	OSRegister[OS_APP_NUM0].readLv = Admin;
	OSRegister[OS_APP_NUM1].readLv = Admin;
	OSRegister[OS_APP_NUM2].readLv = Admin;
	OSRegister[OS_APP_NUM3].readLv = Admin;
	OSRegister[OS_APP_NUM4].readLv = Admin;
	OSRegister[OS_APP_NUM5].readLv = Admin;
	OSRegister[OS_Active_NUM0].readLv = Admin;
	OSRegister[OS_Active_NUM1].readLv = Admin;
	OSRegister[OS_Active_NUM2].readLv = Admin;
	OSRegister[OS_Active_NUM3].readLv = Admin;
	OSRegister[OS_Active_NUM4].readLv = Admin;
	OSRegister[OS_Active_NUM5].readLv = Admin;
	OSRegister[OS_PF0_NUM0].readLv = Admin;
	OSRegister[OS_PF0_NUM1].readLv = Admin;
	OSRegister[OS_PF0_NUM2].readLv = Admin;
	OSRegister[OS_PF0_NUM3].readLv = Admin;
	OSRegister[OS_PF0_NUM4].readLv = Admin;
	OSRegister[OS_PF0_NUM5].readLv = Admin;
	OSRegister[OS_Hour_Appearance].readLv = Admin;
	OSRegister[OS_Hour_Active].readLv = Admin;
	OSRegister[OS_Harmonic_I0].readLv = Admin;
	OSRegister[OS_Harmonic_I1].readLv = Admin;
	OSRegister[OS_Harmonic_I2].readLv = Admin;
	OSRegister[OS_Harmonic_I3].readLv = Admin;
	OSRegister[OS_Harmonic_I4].readLv = Admin;
	OSRegister[OS_Harmonic_I5].readLv = Admin;
	OSRegister[OS_Harmonic_I6].readLv = Admin;
	OSRegister[OS_Harmonic_I7].readLv = Admin;
	OSRegister[OS_Harmonic_I8].readLv = Admin;
	OSRegister[OS_Harmonic_I9].readLv = Admin;
	OSRegister[OS_Harmonic_I10].readLv = Admin;
	OSRegister[OS_Harmonic_I11].readLv = Admin;
	OSRegister[OS_Harmonic_I12].readLv = Admin;
	OSRegister[OS_Harmonic_I13].readLv = Admin;
	OSRegister[OS_Harmonic_I14].readLv = Admin;
	OSRegister[OS_Harmonic_I15].readLv = Admin;
	OSRegister[OS_Harmonic_I16].readLv = Admin;
	OSRegister[OS_Harmonic_I17].readLv = Admin;
	OSRegister[OS_Harmonic_I18].readLv = Admin;
	OSRegister[OS_Harmonic_I19].readLv = Admin;
	OSRegister[OS_Harmonic_I20].readLv = Admin;
	OSRegister[OS_Harmonic_I21].readLv = Admin;
	OSRegister[OS_Harmonic_I22].readLv = Admin;
	OSRegister[OS_Harmonic_I23].readLv = Admin;
	OSRegister[OS_Harmonic_I24].readLv = Admin;
	OSRegister[OS_Harmonic_I25].readLv = Admin;
	OSRegister[OS_Harmonic_I26].readLv = Admin;
	OSRegister[OS_Harmonic_I27].readLv = Admin;
	OSRegister[OS_Harmonic_I28].readLv = Admin;
	OSRegister[OS_Harmonic_I29].readLv = Admin;
	OSRegister[OS_Harmonic_I30].readLv = Admin;
	OSRegister[OS_Harmonic_I31].readLv = Admin;
	OSRegister[OS_Harmonic_I32].readLv = Admin;
	OSRegister[OS_Harmonic_I33].readLv = Admin;
	OSRegister[OS_Harmonic_I34].readLv = Admin;
	OSRegister[OS_Harmonic_I35].readLv = Admin;
	OSRegister[OS_Harmonic_I36].readLv = Admin;
	OSRegister[OS_Harmonic_I37].readLv = Admin;
	OSRegister[OS_Harmonic_I38].readLv = Admin;
	OSRegister[OS_Harmonic_I39].readLv = Admin;
	OSRegister[OS_Harmonic_I40].readLv = Admin;
	OSRegister[OS_Harmonic_I41].readLv = Admin;
	OSRegister[OS_Harmonic_I42].readLv = Admin;
	OSRegister[OS_Harmonic_I43].readLv = Admin;
	OSRegister[OS_Harmonic_I44].readLv = Admin;
	OSRegister[OS_Harmonic_I45].readLv = Admin;
	OSRegister[OS_Harmonic_I46].readLv = Admin;
	OSRegister[OS_Harmonic_I47].readLv = Admin;
	OSRegister[OS_Harmonic_I48].readLv = Admin;
	OSRegister[OS_Harmonic_I49].readLv = Admin;
	OSRegister[OS_Harmonic_I50].readLv = Admin;
	OSRegister[OS_Harmonic_I51].readLv = Admin;
	OSRegister[OS_Harmonic_I52].readLv = Admin;
	OSRegister[OS_Harmonic_I53].readLv = Admin;
	OSRegister[OS_Harmonic_I54].readLv = Admin;
	OSRegister[OS_Harmonic_I55].readLv = Admin;
	OSRegister[OS_Harmonic_I56].readLv = Admin;
	OSRegister[OS_Harmonic_I57].readLv = Admin;
	OSRegister[OS_Harmonic_I58].readLv = Admin;
	OSRegister[OS_Harmonic_I59].readLv = Admin;
	OSRegister[OS_Harmonic_I60].readLv = Admin;
	OSRegister[OS_Harmonic_I61].readLv = Admin;
	OSRegister[OS_Harmonic_I62].readLv = Admin;
	OSRegister[OS_Harmonic_I63].readLv = Admin;
	OSRegister[OS_Harmonic_V0].readLv = Admin;
	OSRegister[OS_Harmonic_V1].readLv = Admin;
	OSRegister[OS_Harmonic_V2].readLv = Admin;
	OSRegister[OS_Harmonic_V3].readLv = Admin;
	OSRegister[OS_Harmonic_V4].readLv = Admin;
	OSRegister[OS_Harmonic_V5].readLv = Admin;
	OSRegister[OS_Harmonic_V6].readLv = Admin;
	OSRegister[OS_Harmonic_V7].readLv = Admin;
	OSRegister[OS_Harmonic_V8].readLv = Admin;
	OSRegister[OS_Harmonic_V9].readLv = Admin;
	OSRegister[OS_Harmonic_V10].readLv = Admin;
	OSRegister[OS_Harmonic_V11].readLv = Admin;
	OSRegister[OS_Harmonic_V12].readLv = Admin;
	OSRegister[OS_Harmonic_V13].readLv = Admin;
	OSRegister[OS_Harmonic_V14].readLv = Admin;
	OSRegister[OS_Harmonic_V15].readLv = Admin;
	OSRegister[OS_Harmonic_V16].readLv = Admin;
	OSRegister[OS_Harmonic_V17].readLv = Admin;
	OSRegister[OS_Harmonic_V18].readLv = Admin;
	OSRegister[OS_Harmonic_V19].readLv = Admin;
	OSRegister[OS_Harmonic_V20].readLv = Admin;
	OSRegister[OS_Harmonic_V21].readLv = Admin;
	OSRegister[OS_Harmonic_V22].readLv = Admin;
	OSRegister[OS_Harmonic_V23].readLv = Admin;
	OSRegister[OS_Harmonic_V24].readLv = Admin;
	OSRegister[OS_Harmonic_V25].readLv = Admin;
	OSRegister[OS_Harmonic_V26].readLv = Admin;
	OSRegister[OS_Harmonic_V27].readLv = Admin;
	OSRegister[OS_Harmonic_V28].readLv = Admin;
	OSRegister[OS_Harmonic_V29].readLv = Admin;
	OSRegister[OS_Harmonic_V30].readLv = Admin;
	OSRegister[OS_Harmonic_V31].readLv = Admin;
	OSRegister[OS_Harmonic_V32].readLv = Admin;
	OSRegister[OS_Harmonic_V33].readLv = Admin;
	OSRegister[OS_Harmonic_V34].readLv = Admin;
	OSRegister[OS_Harmonic_V35].readLv = Admin;
	OSRegister[OS_Harmonic_V36].readLv = Admin;
	OSRegister[OS_Harmonic_V37].readLv = Admin;
	OSRegister[OS_Harmonic_V38].readLv = Admin;
	OSRegister[OS_Harmonic_V39].readLv = Admin;
	OSRegister[OS_Harmonic_V40].readLv = Admin;
	OSRegister[OS_Harmonic_V41].readLv = Admin;
	OSRegister[OS_Harmonic_V42].readLv = Admin;
	OSRegister[OS_Harmonic_V43].readLv = Admin;
	OSRegister[OS_Harmonic_V44].readLv = Admin;
	OSRegister[OS_Harmonic_V45].readLv = Admin;
	OSRegister[OS_Harmonic_V46].readLv = Admin;
	OSRegister[OS_Harmonic_V47].readLv = Admin;
	OSRegister[OS_Harmonic_V48].readLv = Admin;
	OSRegister[OS_Harmonic_V49].readLv = Admin;
	OSRegister[OS_Harmonic_V50].readLv = Admin;
	OSRegister[OS_Harmonic_V51].readLv = Admin;
	OSRegister[OS_Harmonic_V52].readLv = Admin;
	OSRegister[OS_Harmonic_V53].readLv = Admin;
	OSRegister[OS_Harmonic_V54].readLv = Admin;
	OSRegister[OS_Harmonic_V55].readLv = Admin;
	OSRegister[OS_Harmonic_V56].readLv = Admin;
	OSRegister[OS_Harmonic_V57].readLv = Admin;
	OSRegister[OS_Harmonic_V58].readLv = Admin;
	OSRegister[OS_Harmonic_V59].readLv = Admin;
	OSRegister[OS_Harmonic_V60].readLv = Admin;
	OSRegister[OS_Harmonic_V61].readLv = Admin;
	OSRegister[OS_Harmonic_V62].readLv = Admin;
	OSRegister[OS_Harmonic_V63].readLv = Admin;
	OSRegister[OS_Harmonic_Z0].readLv = Admin;
	OSRegister[OS_Harmonic_Z1].readLv = Admin;
	OSRegister[OS_Harmonic_Z2].readLv = Admin;
	OSRegister[OS_Harmonic_Z3].readLv = Admin;
	OSRegister[OS_Harmonic_Z4].readLv = Admin;
	OSRegister[OS_Harmonic_Z5].readLv = Admin;
	OSRegister[OS_Harmonic_Z6].readLv = Admin;
	OSRegister[OS_Harmonic_Z7].readLv = Admin;
	OSRegister[OS_Harmonic_Z8].readLv = Admin;
	OSRegister[OS_Harmonic_Z9].readLv = Admin;
	OSRegister[OS_Harmonic_Z10].readLv = Admin;
	OSRegister[OS_Harmonic_Z11].readLv = Admin;
	OSRegister[OS_Harmonic_Z12].readLv = Admin;
	OSRegister[OS_Harmonic_Z13].readLv = Admin;
	OSRegister[OS_Harmonic_Z14].readLv = Admin;
	OSRegister[OS_Harmonic_Z15].readLv = Admin;
	OSRegister[OS_Harmonic_Z16].readLv = Admin;
	OSRegister[OS_Harmonic_Z17].readLv = Admin;
	OSRegister[OS_Harmonic_Z18].readLv = Admin;
	OSRegister[OS_Harmonic_Z19].readLv = Admin;
	OSRegister[OS_Harmonic_Z20].readLv = Admin;
	OSRegister[OS_Harmonic_Z21].readLv = Admin;
	OSRegister[OS_Harmonic_Z22].readLv = Admin;
	OSRegister[OS_Harmonic_Z23].readLv = Admin;
	OSRegister[OS_Harmonic_Z24].readLv = Admin;
	OSRegister[OS_Harmonic_Z25].readLv = Admin;
	OSRegister[OS_Harmonic_Z26].readLv = Admin;
	OSRegister[OS_Harmonic_Z27].readLv = Admin;
	OSRegister[OS_Harmonic_Z28].readLv = Admin;
	OSRegister[OS_Harmonic_Z29].readLv = Admin;
	OSRegister[OS_Harmonic_Z30].readLv = Admin;
	OSRegister[OS_Harmonic_Z31].readLv = Admin;
	OSRegister[OS_Harmonic_Z32].readLv = Admin;
	OSRegister[OS_Harmonic_Z33].readLv = Admin;
	OSRegister[OS_Harmonic_Z34].readLv = Admin;
	OSRegister[OS_Harmonic_Z35].readLv = Admin;
	OSRegister[OS_Harmonic_Z36].readLv = Admin;
	OSRegister[OS_Harmonic_Z37].readLv = Admin;
	OSRegister[OS_Harmonic_Z38].readLv = Admin;
	OSRegister[OS_Harmonic_Z39].readLv = Admin;
	OSRegister[OS_Harmonic_Z40].readLv = Admin;
	OSRegister[OS_Harmonic_Z41].readLv = Admin;
	OSRegister[OS_Harmonic_Z42].readLv = Admin;
	OSRegister[OS_Harmonic_Z43].readLv = Admin;
	OSRegister[OS_Harmonic_Z44].readLv = Admin;
	OSRegister[OS_Harmonic_Z45].readLv = Admin;
	OSRegister[OS_Harmonic_Z46].readLv = Admin;
	OSRegister[OS_Harmonic_Z47].readLv = Admin;
	OSRegister[OS_Harmonic_Z48].readLv = Admin;
	OSRegister[OS_Harmonic_Z49].readLv = Admin;
	OSRegister[OS_Harmonic_Z50].readLv = Admin;
	OSRegister[OS_Harmonic_Z51].readLv = Admin;
	OSRegister[OS_Harmonic_Z52].readLv = Admin;
	OSRegister[OS_Harmonic_Z53].readLv = Admin;
	OSRegister[OS_Harmonic_Z54].readLv = Admin;
	OSRegister[OS_Harmonic_Z55].readLv = Admin;
	OSRegister[OS_Harmonic_Z56].readLv = Admin;
	OSRegister[OS_Harmonic_Z57].readLv = Admin;
	OSRegister[OS_Harmonic_Z58].readLv = Admin;
	OSRegister[OS_Harmonic_Z59].readLv = Admin;
	OSRegister[OS_Harmonic_Z60].readLv = Admin;
	OSRegister[OS_Harmonic_Z61].readLv = Admin;
	OSRegister[OS_Harmonic_Z62].readLv = Admin;
	OSRegister[OS_Harmonic_Z63].readLv = Admin;
	OSRegister[OS_Freq].readLv = Everyone;
	OSRegister[OS_Cloop_IN0].readLv = Everyone;
	OSRegister[OS_Cloop_IN1].readLv = Everyone;
	OSRegister[OS_Cloop_OUT].readLv = Everyone;
	OSRegister[OS_Channel0].readLv = Everyone;
	OSRegister[OS_Channel1].readLv = Everyone;
	OSRegister[OS_HDC_TEMP].readLv = Everyone;
	OSRegister[OS_HDC_Humidity].readLv = Everyone;
	OSRegister[OS_PT100].readLv = Everyone;
	OSRegister[OS_Voltage_R].readLv = Everyone;
	OSRegister[OS_Voltage_S].readLv = Everyone;
	OSRegister[OS_Voltage_T].readLv = Everyone;
	OSRegister[OS_Voltage_UB].readLv = Everyone;
	OSRegister[OS_IL1].readLv = Everyone;
	OSRegister[OS_IL2].readLv = Everyone;
	OSRegister[OS_IL3].readLv = Everyone;
	OSRegister[OS_Current_exZI].readLv = Everyone;
	OSRegister[OS_POWER_ACT].readLv = Everyone;
	OSRegister[OS_POWER_APP].readLv = Everyone;
	OSRegister[OS_POWER_F].readLv = Everyone;
	OSRegister[OS_POWER_H].readLv = Everyone;
	OSRegister[OS_Current_AVG].readLv = Everyone;
	OSRegister[OS_Current_MAX].readLv = Everyone;
	OSRegister[OS_Current_MIN].readLv = Everyone;
	OSRegister[OS_CurrentUB].readLv = Everyone;
	OSRegister[OS_Voltage_AVG].readLv = Everyone;
	OSRegister[OS_Voltage_MAX].readLv = Everyone;
	OSRegister[OS_Voltage_MIN].readLv = Everyone;
	OSRegister[OS_F1].readLv = Everyone;
	OSRegister[OS_F3].readLv = Everyone;
	OSRegister[OS_F5].readLv = Everyone;
	OSRegister[OS_F7].readLv = Everyone;
	OSRegister[OS_F9].readLv = Everyone;
	OSRegister[OS_F11].readLv = Everyone;
	OSRegister[OS_F13].readLv = Everyone;
	OSRegister[OS_F15].readLv = Everyone;
	OSRegister[OS_F17].readLv = Everyone;
	OSRegister[OS_F19].readLv = Everyone;
	OSRegister[OS_F21].readLv = Everyone;
	OSRegister[OS_F23].readLv = Everyone;
	OSRegister[OS_F25].readLv = Everyone;
	OSRegister[OS_F27].readLv = Everyone;
	OSRegister[OS_F29].readLv = Everyone;
	OSRegister[OS_F31].readLv = Everyone;
	OSRegister[OS_F33].readLv = Everyone;
	OSRegister[OS_F35].readLv = Everyone;
	OSRegister[OS_F37].readLv = Everyone;
	OSRegister[OS_F39].readLv = Everyone;
	OSRegister[OS_F41].readLv = Everyone;
	OSRegister[OS_F43].readLv = Everyone;
	OSRegister[OS_F45].readLv = Everyone;
	OSRegister[OS_F47].readLv = Everyone;
	OSRegister[OS_F49].readLv = Everyone;
	OSRegister[OS_F51].readLv = Everyone;
	OSRegister[OS_PT_TEMP].readLv = Everyone;
	OSRegister[OS_ADC_TEMP].readLv = Everyone;
	OSRegister[OS_ADC_HUMI].readLv = Everyone;
	OSRegister[OS_AI0].readLv = Everyone;
	OSRegister[OS_AI1].readLv = Everyone;
	OSRegister[OS_AO1].readLv = Everyone;
	OSRegister[OS_LOAD_I].readLv = Everyone;
	OSRegister[OS_LOAD_V].readLv = Everyone;
	OSRegister[OS_LOAD_P].readLv = Everyone;
	OSRegister[OS_LOAD_ZI].readLv = Everyone;
	OSRegister[OS_Relay_Status].readLv = Everyone;
	OSRegister[OS_MTR_LIFE_Days].readLv = Everyone;
	OSRegister[OS_MTR_LIFE_Hrs].readLv = Everyone;
	OSRegister[OS_MTR_CNT_Starts].readLv = Everyone;
	OSRegister[OS_MTR_LIFE_Min].readLv = Everyone;
	OSRegister[OS_STATUS_PLI].readLv = Everyone;
	OSRegister[OS_STATUS_PLV].readLv = Everyone;
	OSRegister[OS_REV_ONOFF].readLv = Everyone;
	OSRegister[OS_REV_Threshold].readLv = Everyone;
	OSRegister[OS_REV_Duration].readLv = Everyone;
	OSRegister[OS_OC_STATUS].readLv = Everyone;
	OSRegister[OS_OC_Threshold].readLv = Everyone;
	OSRegister[OS_OC_Duration].readLv = Everyone;
	OSRegister[OS_INV_Threshold].readLv = Everyone;
	OSRegister[OS_INV_CLASS].readLv = Everyone;
	OSRegister[OS_UC_Threshold].readLv = Everyone;
	OSRegister[OS_UC_Duration].readLv = Everyone;
	OSRegister[OS_SC_Threshold].readLv = Everyone;
	OSRegister[OS_SC_Duration].readLv = Everyone;
	OSRegister[OS_I_PL_ONOFF].readLv = Everyone;
	OSRegister[OS_I_PL_Duration].readLv = Everyone;
	OSRegister[OS_I_UB_Threshold].readLv = Everyone;
	OSRegister[OS_I_UB_Duration].readLv = Everyone;
	OSRegister[OS_STALL_Threshold].readLv = Everyone;
	OSRegister[OS_STALL_Duration].readLv = Everyone;
	OSRegister[OS_JAM_Threshold].readLv = Everyone;
	OSRegister[OS_JAM_Duration].readLv = Everyone;
	OSRegister[OS_EF_Threshold].readLv = Everyone;
	OSRegister[OS_EF_Duration].readLv = Everyone;
	OSRegister[OS_EF_InEX].readLv = Everyone;
	OSRegister[OS_EF_CT_Numer].readLv = Everyone;
	OSRegister[OS_EF_CT_Denom].readLv = Everyone;
	OSRegister[OS_CT_Numer].readLv = Everyone;
	OSRegister[OS_CT_Denom].readLv = Everyone;
	OSRegister[OS_V_REV_Rate].readLv = Everyone;
	OSRegister[OS_V_REV_STATUS].readLv = Everyone;
	OSRegister[OS_OV_Threshold].readLv = Everyone;
	OSRegister[OS_OV_Duration].readLv = Everyone;
	OSRegister[OS_UV_Threshold].readLv = Everyone;
	OSRegister[OS_UV_Duration].readLv = Everyone;
	OSRegister[OS_V_PL_Threshold].readLv = Everyone;
	OSRegister[OS_V_PL_Duration].readLv = Everyone;
	OSRegister[OS_V_UB_Threshold].readLv = Everyone;
	OSRegister[OS_V_UB_Duration].readLv = Everyone;
	OSRegister[OS_OF_FREQ].readLv = Everyone;
	OSRegister[OS_POWER_RATE].readLv = Everyone;
	OSRegister[OS_OP_Threshold].readLv = Everyone;
	OSRegister[OS_OP_Duration].readLv = Everyone;
	OSRegister[OS_UP_Threshold].readLv = Everyone;
	OSRegister[OS_UP_Duration].readLv = Everyone;
	OSRegister[OS_OPF_Threshold].readLv = Everyone;
	OSRegister[OS_OPF_Duration].readLv = Everyone;
	OSRegister[OS_UPF_Threshold].readLv = Everyone;
	OSRegister[OS_UPF_Duration].readLv = Everyone;
	OSRegister[OS_F_Rated].readLv = Everyone;
	OSRegister[OS_SHOW_HDISPLAY].readLv = Everyone;
	OSRegister[OS_SHOW_HDISPLAY_V].readLv = Everyone;
	OSRegister[OS_SHOW_I].readLv = Everyone;
	OSRegister[OS_SHOW_V].readLv = Everyone;
	OSRegister[OS_SHOW_P].readLv = Everyone;
	OSRegister[OS_SHOW_H].readLv = Everyone;
	OSRegister[OS_SHOW_T].readLv = Everyone;
	OSRegister[OS_SHOW_420].readLv = Everyone;
	OSRegister[OS_SHOW_LOAD].readLv = Everyone;
	OSRegister[OS_SHOW_Motor].readLv = Everyone;
	OSRegister[OS_SHOW_LOGIC].readLv = Everyone;
	OSRegister[OS_SHOW_Speed].readLv = Everyone;
	OSRegister[OS_SHOW_EnergySave].readLv = Everyone;
	OSRegister[OS_Brightness].readLv = Everyone;
	OSRegister[OS_EVT1_TYPE].readLv = Everyone;
	OSRegister[OS_EVT1_INT].readLv = Everyone;
	OSRegister[OS_EVT1_FRACTION].readLv = Everyone;
	OSRegister[OS_EVT1_HH].readLv = Everyone;
	OSRegister[OS_EVT1_MM].readLv = Everyone;
	OSRegister[OS_EVT1_SS].readLv = Everyone;
	OSRegister[OS_EVT1_YYYY].readLv = Everyone;
	OSRegister[OS_EVT1_MN].readLv = Everyone;
	OSRegister[OS_EVT1_DD].readLv = Everyone;
	OSRegister[OS_EVT1_R].readLv = Everyone;
	OSRegister[OS_EVT1_S].readLv = Everyone;
	OSRegister[OS_EVT1_T].readLv = Everyone;
	OSRegister[OS_EVT1_AP].readLv = Everyone;
	OSRegister[OS_EVT1_RP].readLv = Everyone;
	OSRegister[OS_EVT1_PF].readLv = Everyone;
	OSRegister[OS_EVT1_IL1].readLv = Everyone;
	OSRegister[OS_EVT1_IL2].readLv = Everyone;
	OSRegister[OS_EVT1_IL3].readLv = Everyone;
	OSRegister[OS_EVT1_GND].readLv = Everyone;
	OSRegister[OS_EVT2_TYPE].readLv = Everyone;
	OSRegister[OS_EVT2_INT].readLv = Everyone;
	OSRegister[OS_EVT2_FRACTION].readLv = Everyone;
	OSRegister[OS_EVT2_HH].readLv = Everyone;
	OSRegister[OS_EVT2_MM].readLv = Everyone;
	OSRegister[OS_EVT2_SS].readLv = Everyone;
	OSRegister[OS_EVT2_YYYY].readLv = Everyone;
	OSRegister[OS_EVT2_MN].readLv = Everyone;
	OSRegister[OS_EVT2_DD].readLv = Everyone;
	OSRegister[OS_EVT2_R].readLv = Everyone;
	OSRegister[OS_EVT2_S].readLv = Everyone;
	OSRegister[OS_EVT2_T].readLv = Everyone;
	OSRegister[OS_EVT2_AP].readLv = Everyone;
	OSRegister[OS_EVT2_RP].readLv = Everyone;
	OSRegister[OS_EVT2_PF].readLv = Everyone;
	OSRegister[OS_EVT2_IL1].readLv = Everyone;
	OSRegister[OS_EVT2_IL2].readLv = Everyone;
	OSRegister[OS_EVT2_IL3].readLv = Everyone;
	OSRegister[OS_EVT2_GND].readLv = Everyone;
	OSRegister[OS_EVT3_TYPE].readLv = Everyone;
	OSRegister[OS_EVT3_INT].readLv = Everyone;
	OSRegister[OS_EVT3_FRACTION].readLv = Everyone;
	OSRegister[OS_EVT3_HH].readLv = Everyone;
	OSRegister[OS_EVT3_MM].readLv = Everyone;
	OSRegister[OS_EVT3_SS].readLv = Everyone;
	OSRegister[OS_EVT3_YYYY].readLv = Everyone;
	OSRegister[OS_EVT3_MN].readLv = Everyone;
	OSRegister[OS_EVT3_DD].readLv = Everyone;
	OSRegister[OS_EVT3_R].readLv = Everyone;
	OSRegister[OS_EVT3_S].readLv = Everyone;
	OSRegister[OS_EVT3_T].readLv = Everyone;
	OSRegister[OS_EVT3_AP].readLv = Everyone;
	OSRegister[OS_EVT3_RP].readLv = Everyone;
	OSRegister[OS_EVT3_PF].readLv = Everyone;
	OSRegister[OS_EVT3_IL1].readLv = Everyone;
	OSRegister[OS_EVT3_IL2].readLv = Everyone;
	OSRegister[OS_EVT3_IL3].readLv = Everyone;
	OSRegister[OS_EVT3_GND].readLv = Everyone;
	OSRegister[OS_PHASES_Nbr].readLv = Everyone;
	OSRegister[OS_ALR_STATUS].readLv = Everyone;
	OSRegister[OS_ALR_OC].readLv = Everyone;
	OSRegister[OS_ALR_TempOver].readLv = Everyone;
	OSRegister[OS_ALR_TempUnder].readLv = Everyone;
	OSRegister[OS_ALR_HumOver].readLv = Everyone;
	OSRegister[OS_ALR_HumUnder].readLv = Everyone;
	OSRegister[OS_ALR_PT100Over].readLv = Everyone;
	OSRegister[OS_ALR_PT100Under].readLv = Everyone;
	OSRegister[OS_ALR_420AOver].readLv = Everyone;
	OSRegister[OS_Reseved0].readLv = Everyone;
	OSRegister[OS_ALR_420BOver].readLv = Everyone;
	OSRegister[OS_Reseved1].readLv = Everyone;
	OSRegister[OS_ALR_HarmonicTarget].readLv = Everyone;
	OSRegister[OS_ALR_HarmonicOder].readLv = Everyone;
	OSRegister[OS_ALR_HarmonicPercent].readLv = Everyone;
	OSRegister[OS_ALR_MotorDay].readLv = Everyone;
	OSRegister[OS_ALR_MotorCount].readLv = Everyone;
	OSRegister[OS_ALR_MODE].readLv = Everyone;
	OSRegister[OS_EOCR_Year].readLv = Everyone;
	OSRegister[OS_EOCR_Month].readLv = Everyone;
	OSRegister[OS_EOCR_Day].readLv = Everyone;
	OSRegister[OS_EOCR_Hour].readLv = Everyone;
	OSRegister[OS_EOCR_Min].readLv = Everyone;
	OSRegister[OS_EOCR_SEC].readLv = Everyone;
	OSRegister[OS_EOCR_TimeSync].readLv = Everyone;
	OSRegister[OS_EOCR_Curloop].readLv = Everyone;
	OSRegister[OS_Modbus_Select].readLv = Everyone;
	OSRegister[OS_Modbus_IP1].readLv = Everyone;
	OSRegister[OS_Modbus_IP2].readLv = Everyone;
	OSRegister[OS_Modbus_IP3].readLv = Everyone;
	OSRegister[OS_Modbus_IP4].readLv = Everyone;
	OSRegister[OS_Modbus_Sub1].readLv = Everyone;
	OSRegister[OS_Modbus_Sub2].readLv = Everyone;
	OSRegister[OS_Modbus_Sub3].readLv = Everyone;
	OSRegister[OS_Modbus_Sub4].readLv = Everyone;
	OSRegister[OS_Modbus_Gate1].readLv = Everyone;
	OSRegister[OS_Modbus_Gate2].readLv = Everyone;
	OSRegister[OS_Modbus_Gate3].readLv = Everyone;
	OSRegister[OS_Modbus_Gate4].readLv = Everyone;
	OSRegister[OS_Modbus_MAC1].readLv = Everyone;
	OSRegister[OS_Modbus_MAC2].readLv = Everyone;
	OSRegister[OS_Modbus_MAC3].readLv = Everyone;
	OSRegister[OS_Modbus_MAC4].readLv = Everyone;
	OSRegister[OS_Modbus_MAC5].readLv = Everyone;
	OSRegister[OS_Modbus_MAC6].readLv = Everyone;
	OSRegister[OS_SNTP_IP1].readLv = Everyone;
	OSRegister[OS_SNTP_IP2].readLv = Everyone;
	OSRegister[OS_SNTP_IP3].readLv = Everyone;
	OSRegister[OS_SNTP_IP4].readLv = Everyone;
	OSRegister[OS_Modbus_ID].readLv = Everyone;
	OSRegister[OS_Modbus_Boardrate].readLv = Everyone;
	OSRegister[OS_RST_Mode].readLv = Everyone;
	OSRegister[OS_RST_Duration].readLv = Everyone;
	OSRegister[OS_YD_OnOff].readLv = Everyone;
	OSRegister[OS_FAIL_SAFE].readLv = Everyone;
	OSRegister[OS_CurrentLoop_Rage].readLv = Everyone;
	OSRegister[OS_Remote_ONOFF].readLv = Everyone;
	OSRegister[OS_PW_STATUS].readLv = Everyone;
	OSRegister[OS_PW_VALUE1].readLv = Super;
	OSRegister[OS_PW_VALUE2].readLv = Super;
	OSRegister[OS_PW_VALUE3].readLv = Super;
	OSRegister[OS_PW_VALUE4].readLv = Super;
	OSRegister[OS_FRESET].readLv = Super;
//	OSRegister[OS_Motor_Day].readLv = Everyone;
//	OSRegister[OS_Motor_Hour].readLv = Everyone;
//	OSRegister[OS_Motor_CountOfStart].readLv = Everyone;
	OSRegister[OS_Motor_Reset_Confirm].readLv = Everyone;
	OSRegister[OS_EOCR_RUN_day].readLv = Everyone;
	OSRegister[OS_EOCR_RUN_Hour].readLv = Everyone;
	OSRegister[OS_EOCR_Version].readLv = Everyone;
	OSRegister[OS_PW1].readLv = Super;
	OSRegister[OS_PW2].readLv = Super;
	OSRegister[OS_PW3].readLv = Super;
	OSRegister[OS_PW4].readLv = Super;
	OSRegister[OS_RESTART].readLv = Everyone;
	OSRegister[OS_Level].readLv = Everyone;
	OSRegister[OS_Admin].readLv = Super;
	OSRegister[OS_Engineer].readLv = Super;
	OSRegister[OS_Super].readLv = Super;
	OSRegister[OS_RLY_PRTOECT].readLv = Everyone;
	OSRegister[OS_RLY_ARM].readLv = Everyone;
	OSRegister[OS_RLY_Z].readLv = Everyone;
	OSRegister[OS_RLY_LOGIC0].readLv = Everyone;
	OSRegister[OS_RLY_LOGIC1].readLv = Everyone;
	OSRegister[OS_OC_FAULT].readLv = Everyone;
	OSRegister[OS_UC_FAULT].readLv = Everyone;
	OSRegister[OS_SC_FAULT].readLv = Everyone;
	OSRegister[OS_IPL_FAULT].readLv = Everyone;
	OSRegister[OS_IUB_FAULT].readLv = Everyone;
	OSRegister[OS_STALL_FAULT].readLv = Everyone;
	OSRegister[OS_JAM_FAULT].readLv = Everyone;
	OSRegister[OS_EF_FAULT].readLv = Everyone;
	OSRegister[OS_OV_FAULT].readLv = Everyone;
	OSRegister[OS_UV_FAULT].readLv = Everyone;
	OSRegister[OS_VPL_FAULT].readLv = Everyone;
	OSRegister[OS_VUB_FAULT].readLv = Everyone;
	OSRegister[OS_OVF_FAULT].readLv = Everyone;
	OSRegister[OS_OP_FAULT].readLv = Everyone;
	OSRegister[OS_UP_FAULT].readLv = Everyone;
	OSRegister[OS_OPF_FAULT].readLv = Everyone;
	OSRegister[OS_UPF_FAULT].readLv = Everyone;
	OSRegister[OS_Rev_I_FAULT].readLv = Everyone;
	OSRegister[OS_Rev_V_FAULT].readLv = Everyone;
	OSRegister[OS_MOTOR_STATUS].readLv = Everyone;
	OSRegister[OS_Alert_FAULT].readLv = Everyone;
	OSRegister[OS_LOGIC0_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC0_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC0_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC0_Result].readLv = Everyone;
	OSRegister[OS_LOGIC1_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC1_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC1_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC1_Result].readLv = Everyone;
	OSRegister[OS_LOGIC2_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC2_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC2_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC2_Result].readLv = Everyone;
	OSRegister[OS_LOGIC3_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC3_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC3_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC3_Result].readLv = Everyone;
	OSRegister[OS_LOGIC4_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC4_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC4_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC4_Result].readLv = Everyone;
	OSRegister[OS_LOGIC5_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC5_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC5_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC5_Result].readLv = Everyone;
	OSRegister[OS_LOGIC6_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC6_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC6_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC6_Result].readLv = Everyone;
	OSRegister[OS_LOGIC7_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC7_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC7_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC7_Result].readLv = Everyone;
	OSRegister[OS_LOGIC8_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC8_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC8_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC8_Result].readLv = Everyone;
	OSRegister[OS_LOGIC9_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC9_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC9_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC9_Result].readLv = Everyone;
	OSRegister[OS_LOGIC10_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC10_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC10_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC10_Result].readLv = Everyone;
	OSRegister[OS_LOGIC11_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC11_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC11_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC11_Result].readLv = Everyone;
	OSRegister[OS_LOGIC12_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC12_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC12_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC12_Result].readLv = Everyone;
	OSRegister[OS_LOGIC13_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC13_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC13_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC13_Result].readLv = Everyone;
	OSRegister[OS_LOGIC14_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC14_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC14_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC14_Result].readLv = Everyone;
	OSRegister[OS_LOGIC15_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC15_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC15_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC15_Result].readLv = Everyone;
	OSRegister[OS_LOGIC16_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC16_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC16_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC16_Result].readLv = Everyone;
	OSRegister[OS_LOGIC17_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC17_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC17_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC17_Result].readLv = Everyone;
	OSRegister[OS_LOGIC18_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC18_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC18_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC18_Result].readLv = Everyone;
	OSRegister[OS_LOGIC19_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC19_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC19_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC19_Result].readLv = Everyone;
	OSRegister[OS_LOGIC20_CMD].readLv = Everyone;
	OSRegister[OS_LOGIC20_OBJ0].readLv = Everyone;
	OSRegister[OS_LOGIC20_OBJ1].readLv = Everyone;
	OSRegister[OS_LOGIC20_Result].readLv = Everyone;
	OSRegister[OS_LOGIC_IN1].readLv = Everyone;
	OSRegister[OS_LOGIC_IN2].readLv = Everyone;
	OSRegister[OS_LOGIC_OUT1].readLv = Everyone;
	OSRegister[OS_LOGIC_OUT2].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer0].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer1].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer2].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer3].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer4].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer5].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer6].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer7].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer8].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer9].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer10].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer11].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer12].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer13].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer14].readLv = Everyone;
	OSRegister[OS_LOGIC_Buffer15].readLv = Everyone;
	OSRegister[OS_Remap_0].readLv = Everyone;
	OSRegister[OS_Remap_1].readLv = Everyone;
	OSRegister[OS_Remap_2].readLv = Everyone;
	OSRegister[OS_Remap_3].readLv = Everyone;
	OSRegister[OS_Remap_4].readLv = Everyone;
	OSRegister[OS_Remap_5].readLv = Everyone;
	OSRegister[OS_Remap_6].readLv = Everyone;
	OSRegister[OS_Remap_7].readLv = Everyone;
	OSRegister[OS_Remap_8].readLv = Everyone;
	OSRegister[OS_Remap_9].readLv = Everyone;
	OSRegister[OS_Remap_10].readLv = Everyone;
	OSRegister[OS_Remap_11].readLv = Everyone;
	OSRegister[OS_Remap_12].readLv = Everyone;
	OSRegister[OS_Remap_13].readLv = Everyone;
	OSRegister[OS_Remap_14].readLv = Everyone;
	OSRegister[OS_Remap_15].readLv = Everyone;
	OSRegister[OS_Remap_16].readLv = Everyone;
	OSRegister[OS_Remap_17].readLv = Everyone;
	OSRegister[OS_Remap_18].readLv = Everyone;
	OSRegister[OS_Remap_19].readLv = Everyone;
	OSRegister[OS_Remap_20].readLv = Everyone;
	OSRegister[OS_Remap_21].readLv = Everyone;
	OSRegister[OS_Remap_22].readLv = Everyone;
	OSRegister[OS_Remap_23].readLv = Everyone;
	OSRegister[OS_Remap_24].readLv = Everyone;
	OSRegister[OS_Remap_25].readLv = Everyone;
	OSRegister[OS_Remap_26].readLv = Everyone;
	OSRegister[OS_Remap_27].readLv = Everyone;
	OSRegister[OS_Remap_28].readLv = Everyone;
	OSRegister[OS_Remap_29].readLv = Everyone;
	OSRegister[OS_Remap_30].readLv = Everyone;
	OSRegister[OS_Remap_31].readLv = Everyone;
	OSRegister[OS_Remap_32].readLv = Everyone;
	OSRegister[OS_Remap_33].readLv = Everyone;
	OSRegister[OS_Remap_34].readLv = Everyone;
	OSRegister[OS_Remap_35].readLv = Everyone;
	OSRegister[OS_Remap_36].readLv = Everyone;
	OSRegister[OS_Remap_37].readLv = Everyone;
	OSRegister[OS_Remap_38].readLv = Everyone;
	OSRegister[OS_Remap_61].readLv = Everyone;
	OSRegister[OS_Remap_62].readLv = Everyone;
	OSRegister[OS_Remap_63].readLv = Everyone;
	OSRegister[OS_Remap_64].readLv = Everyone;
	OSRegister[OS_Remap_65].readLv = Everyone;
	OSRegister[OS_Remap_66].readLv = Everyone;
	OSRegister[OS_Remap_67].readLv = Everyone;
	OSRegister[OS_Remap_68].readLv = Everyone;
	OSRegister[OS_Remap_69].readLv = Everyone;
	OSRegister[OS_Remap_70].readLv = Everyone;
	OSRegister[OS_Remap_71].readLv = Everyone;
	OSRegister[OS_Remap_72].readLv = Everyone;
	OSRegister[OS_Remap_73].readLv = Everyone;
	OSRegister[OS_Remap_74].readLv = Everyone;
	OSRegister[OS_Remap_75].readLv = Everyone;
	OSRegister[OS_Remap_76].readLv = Everyone;
	OSRegister[OS_Remap_77].readLv = Everyone;
	OSRegister[OS_Remap_78].readLv = Everyone;
	OSRegister[OS_Remap_79].readLv = Everyone;
	OSRegister[OS_Remap_80].readLv = Everyone;
	OSRegister[OS_Remap_81].readLv = Everyone;
	OSRegister[OS_Remap_82].readLv = Everyone;
	OSRegister[OS_Remap_83].readLv = Everyone;
	OSRegister[OS_Remap_84].readLv = Everyone;
	OSRegister[OS_Remap_85].readLv = Everyone;
	OSRegister[OS_Remap_86].readLv = Everyone;
	OSRegister[OS_Remap_87].readLv = Everyone;
	OSRegister[OS_Remap_88].readLv = Everyone;
	OSRegister[OS_Remap_89].readLv = Everyone;
	OSRegister[OS_Remap_90].readLv = Everyone;
	OSRegister[OS_Remap_91].readLv = Everyone;
	OSRegister[OS_Remap_92].readLv = Everyone;
	OSRegister[OS_Remap_93].readLv = Everyone;
	OSRegister[OS_Remap_94].readLv = Everyone;
	OSRegister[OS_Remap_95].readLv = Everyone;
	OSRegister[OS_Remap_96].readLv = Everyone;
	OSRegister[OS_Remap_97].readLv = Everyone;
	OSRegister[OS_Remap_98].readLv = Everyone;
	OSRegister[OS_Remap_99].readLv = Everyone;
	OSRegister[OS_Remap_100].readLv = Everyone;
	OSRegister[OS_Remap_101].readLv = Everyone;
	OSRegister[OS_Remap_102].readLv = Everyone;
	OSRegister[OS_Remap_103].readLv = Everyone;
	OSRegister[OS_Remap_104].readLv = Everyone;
	OSRegister[OS_Remap_105].readLv = Everyone;
	OSRegister[OS_Remap_106].readLv = Everyone;
	OSRegister[OS_Remap_107].readLv = Everyone;
	OSRegister[OS_Remap_108].readLv = Everyone;
	OSRegister[OS_Remap_109].readLv = Everyone;
	OSRegister[OS_Remap_110].readLv = Everyone;
	OSRegister[OS_Remap_111].readLv = Everyone;
	OSRegister[OS_Remap_112].readLv = Everyone;
	OSRegister[OS_Remap_113].readLv = Everyone;
	OSRegister[OS_Remap_114].readLv = Everyone;
	OSRegister[OS_Remap_115].readLv = Everyone;
	OSRegister[OS_Remap_116].readLv = Everyone;
	OSRegister[OS_Remap_117].readLv = Everyone;
	OSRegister[OS_Remap_118].readLv = Everyone;
	OSRegister[OS_Remap_119].readLv = Everyone;
	OSRegister[OS_Remap_120].readLv = Everyone;


	OSRegister[OS_CTRatio_Value].readLv = Admin;
	OSRegister[OS_SETRTC_YY].readLv = Everyone;
	OSRegister[OS_SETRTC_MM].readLv = Everyone;
	OSRegister[OS_SETRTC_DD].readLv = Everyone;
	OSRegister[OS_SETRTC_HH].readLv = Everyone;
	OSRegister[OS_SETRTC_M].readLv = Everyone;
	OSRegister[OS_SETRTC_SS].readLv = Everyone;
	OSRegister[OS_SET_RTC].readLv = Everyone;
	OSRegister[OS_SERIALNUM0].readLv = Everyone;
	OSRegister[OS_SERIALNUM1].readLv = Everyone;
	OSRegister[OS_SERIALNUM2].readLv = Everyone;
	OSRegister[OS_SERIALNUM3].readLv = Everyone;
	OSRegister[OS_SERIALNUM4].readLv = Everyone;
	OSRegister[OS_SERIALNUM5].readLv = Everyone;
	OSRegister[OS_QSPI_Write].readLv = Super;
	OSRegister[OS_Watchdog].readLv = Super;
	OSRegister[OS_Remote_FRESET].readLv = Super;
	OSRegister[OS_Remote_Restart].readLv = Super;
	OSRegister[OS_Remote_Restore].readLv = Super;
	OSRegister[OS_IAP_Reset].readLv = Super;
	OSRegister[OS_IAP_Reset].writeLv = Engineer;
	OSRegister[OS_Verification].readLv = 99;
	OSRegister[OS_Verification].writeLv = 99;

	OSRegister[OS_Command].readLv = Super;
	OSRegister[OS_Defult_Save].readLv = Super;
	OSRegister[OS_Kwh_Update].readLv = Super;
	OSRegister[OS_rKwh_Update].readLv = Super;

	OSRegister[OS_Active_KWH].readLv = Everyone;
	OSRegister[OS_Reactive_KWH].writeLv = Super;

	OSRegister[OS_Active_KWH].readLv = Everyone;
	OSRegister[OS_Reactive_KWH].writeLv = Super;


	OSRegister[OS_OF_Duration].readLv = Everyone;
	OSRegister[OS_OF_Duration].writeLv = Super;

	OSRegister[OS_SHOW_P_MWh_KWh].readLv = Everyone;
	OSRegister[OS_SHOW_P_MWh_KWh].writeLv = Super;



	OSRegister[OS_PT_OnOff].readLv = Admin;
	OSRegister[OS_PT_OnOff].writeLv = Super;

	OSRegister[OS_PT_2nd_Numer].readLv = Admin;
	OSRegister[OS_PT_2nd_Numer].writeLv = Super;

	OSRegister[OS_PT_2nd_Denom].readLv = Admin;
	OSRegister[OS_PT_2nd_Denom].writeLv = Super;


	OSRegister[OS_LowData_READ].readLv = Everyone;
	OSRegister[OS_LowData_SELECT].readLv = Everyone;



	OSRegister[OS_R_Gain].addr = &adsCh[R].Slope;
	OSRegister[OS_R_Offset].addr = &adsCh[R].Incpt;
	OSRegister[OS_R_Phase].addr = &adsCh[R].Phase;
	OSRegister[OS_S_Gain].addr = &adsCh[S].Slope;
	OSRegister[OS_S_Offset].addr = &adsCh[S].Incpt;
	OSRegister[OS_S_Phase].addr = &adsCh[S].Phase;
	OSRegister[OS_T_Gain].addr = &adsCh[T].Slope;
	OSRegister[OS_T_Offset].addr = &adsCh[T].Incpt;
	OSRegister[OS_T_Phase].addr = &adsCh[T].Phase;
	OSRegister[OS_L12_Gain].addr = &adsCh[L12].Slope;
	OSRegister[OS_L12_Offset].addr = &adsCh[L12].Incpt;
	OSRegister[OS_L12_Phase].addr = &adsCh[L12].Phase;
	OSRegister[OS_L23_Gain].addr = &adsCh[L23].Slope;
	OSRegister[OS_L23_Offset].addr = &adsCh[L23].Incpt;
	OSRegister[OS_L23_Phase].addr = &adsCh[L23].Phase;
	OSRegister[OS_L31_Gain].addr = &adsCh[L31].Slope;
	OSRegister[OS_L31_Offset].addr = &adsCh[L31].Incpt;
	OSRegister[OS_L31_Phase].addr = &adsCh[L31].Phase;
	OSRegister[OS_inZ_Gain].addr = &adsCh[inZ].Slope;
	OSRegister[OS_inZ_Offset].addr = &adsCh[inZ].Incpt;
	OSRegister[OS_inZ_Phase].addr = &adsCh[inZ].Phase;
	OSRegister[OS_exZ_Gain].addr = &adsCh[exZ].Slope;
	OSRegister[OS_exZ_Offset].addr = &adsCh[exZ].Incpt;
	OSRegister[OS_exZ_Phase].addr = &adsCh[exZ].Phase;
	OSRegister[OS_LoopIN_Slope0].addr = &adcCh[CL_AI0].Slope;
	OSRegister[OS_LoopIN_Intercept0].addr = &adcCh[CL_AI0].Incpt;
	OSRegister[OS_LoopIN_Slope1].addr = &adcCh[CL_AI1].Slope;
	OSRegister[OS_LoopIN_Intercept1].addr = &adcCh[CL_AI1].Incpt;
	OSRegister[OS_LoopOUT_Slope0].addr = &adcCh[CL_AO].Slope;
	OSRegister[OS_LoopOUT_Intercept0].addr = &adcCh[CL_AO].Incpt;
	OSRegister[OS_PT100_Slope].addr = &adcCh[PT100_TEMP].Slope;
	OSRegister[OS_PT100_Intercepte].addr = &adcCh[PT100_TEMP].Incpt;
	OSRegister[OS_DL12_Slope].addr = &adsP.DSlope[0];
	OSRegister[OS_DL12_intercepte].addr = &adsP.DIncpt[0];
	OSRegister[OS_DL23_Slope].addr = &adsP.DSlope[1];
	OSRegister[OS_DL23_intercepte].addr = &adsP.DIncpt[1];
	OSRegister[OS_DL31_Slope].addr = &adsP.DSlope[2];
	OSRegister[OS_DL31_intercepte].addr = &adsP.DIncpt[2];
	OSRegister[OS_DEF_R_Gain].addr = &adsCh[R].FactorySlope;
	OSRegister[OS_DEF_R_Offset].addr = &adsCh[R].FactoryIncpt;
	OSRegister[OS_DEF_R_Phase].addr = &adsCh[R].FactoryPhase;
	OSRegister[OS_DEF_S_Gain].addr = &adsCh[S].FactorySlope;
	OSRegister[OS_DEF_S_Offset].addr = &adsCh[S].FactoryIncpt;
	OSRegister[OS_DEF_S_Phase].addr = &adsCh[S].FactoryPhase;
	OSRegister[OS_DEF_T_Gain].addr = &adsCh[T].FactorySlope;
	OSRegister[OS_DEF_T_Offset].addr = &adsCh[T].FactoryIncpt;
	OSRegister[OS_DEF_T_Phase].addr = &adsCh[T].FactoryPhase;
	OSRegister[OS_DEF_L12_Gain].addr = &adsCh[L12].FactorySlope;
	OSRegister[OS_DEF_L12_Offset].addr = &adsCh[L12].FactoryIncpt;
	OSRegister[OS_DEF_L12_Phase].addr = &adsCh[L12].FactoryPhase;
	OSRegister[OS_DEF_L23_Gain].addr = &adsCh[L23].FactorySlope;
	OSRegister[OS_DEF_L23_Offset].addr = &adsCh[L23].FactoryIncpt;
	OSRegister[OS_DEF_L23_Phase].addr = &adsCh[L23].FactoryPhase;
	OSRegister[OS_DEF_L31_Gain].addr = &adsCh[L31].FactorySlope;
	OSRegister[OS_DEF_L31_Offset].addr = &adsCh[L31].FactoryIncpt;
	OSRegister[OS_DEF_L31_Phase].addr = &adsCh[L31].FactoryPhase;
	OSRegister[OS_DEF_inZ_Gain].addr = &adsCh[inZ].FactorySlope;
	OSRegister[OS_DEF_inZ_Offset].addr = &adsCh[inZ].FactoryIncpt;
	OSRegister[OS_DEF_inZ_Phase].addr = &adsCh[inZ].FactoryPhase;
	OSRegister[OS_DEF_exZ_Gain].addr = &adsCh[exZ].FactorySlope;
	OSRegister[OS_DEF_exZ_Offset].addr = &adsCh[exZ].FactoryIncpt;
	OSRegister[OS_DEF_exZ_Phase].addr = &adsCh[exZ].FactoryPhase;
	OSRegister[OS_DEF_LoopIN_Slope0].addr = &adcCh[CL_AI0].FactorySlope;
	OSRegister[OS_DEF_LoopIN_Intercept0].addr = &adcCh[CL_AI0].FactoryIncpt;
	OSRegister[OS_DEF_LoopIN_Slope1].addr = &adcCh[CL_AI1].FactorySlope;
	OSRegister[OS_DEF_LoopIN_Intercept1].addr = &adcCh[CL_AI1].FactoryIncpt;
	OSRegister[OS_DEF_LoopOUT_Slope0].addr = &adcCh[CL_AO].FactorySlope;
	OSRegister[OS_DEF_LoopOUT_Intercept0].addr = &adcCh[CL_AO].FactoryIncpt;
	OSRegister[OS_DEF_PT100_Slope].addr = &adcCh[PT100_TEMP].FactorySlope;
	OSRegister[OS_DEF_PT100_Intercepte].addr = &adcCh[PT100_TEMP].FactoryIncpt;
	OSRegister[OS_DEF_DL12_Slope].addr = &adsP.DFactorySlope[0];
	OSRegister[OS_DEF_DL12_intercepte].addr = &adsP.DFactoryIncpt[0];
	OSRegister[OS_DEF_DL23_Slope].addr = &adsP.DFactorySlope[1];
	OSRegister[OS_DEF_DL23_intercepte].addr = &adsP.DFactoryIncpt[1];
	OSRegister[OS_DEF_DL31_Slope].addr = &adsP.DFactorySlope[2];
	OSRegister[OS_DEF_DL31_intercepte].addr = &adsP.DFactoryIncpt[2];
	OSRegister[OS_I1_NUM0].addr = &adsCh[R].RMS[0];
	OSRegister[OS_I1_NUM1].addr = &adsCh[R].RMS[1];
	OSRegister[OS_I1_NUM2].addr = &adsCh[R].RMS[2];
	OSRegister[OS_I1_NUM3].addr = &adsCh[R].RMS[3];
	OSRegister[OS_I1_NUM4].addr = &adsCh[R].RMS[4];
	OSRegister[OS_I1_NUM5].addr = &adsCh[R].RMS[5];
	OSRegister[OS_I2_NUM0].addr = &adsCh[S].RMS[0];
	OSRegister[OS_I2_NUM1].addr = &adsCh[S].RMS[1];
	OSRegister[OS_I2_NUM2].addr = &adsCh[S].RMS[2];
	OSRegister[OS_I2_NUM3].addr = &adsCh[S].RMS[3];
	OSRegister[OS_I2_NUM4].addr = &adsCh[S].RMS[4];
	OSRegister[OS_I2_NUM5].addr = &adsCh[S].RMS[5];
	OSRegister[OS_I3_NUM0].addr = &adsCh[T].RMS[0];
	OSRegister[OS_I3_NUM1].addr = &adsCh[T].RMS[1];
	OSRegister[OS_I3_NUM2].addr = &adsCh[T].RMS[2];
	OSRegister[OS_I3_NUM3].addr = &adsCh[T].RMS[3];
	OSRegister[OS_I3_NUM4].addr = &adsCh[T].RMS[4];
	OSRegister[OS_I3_NUM5].addr = &adsCh[T].RMS[5];
	OSRegister[OS_L12_NUM0].addr = &adsCh[L12].RMS[0];
	OSRegister[OS_L12_NUM1].addr = &adsCh[L12].RMS[1];
	OSRegister[OS_L12_NUM2].addr = &adsCh[L12].RMS[2];
	OSRegister[OS_L12_NUM3].addr = &adsCh[L12].RMS[3];
	OSRegister[OS_L12_NUM4].addr = &adsCh[L12].RMS[4];
	OSRegister[OS_L12_NUM5].addr = &adsCh[L12].RMS[5];
	OSRegister[OS_L23_NUM0].addr = &adsCh[L23].RMS[0];
	OSRegister[OS_L23_NUM1].addr = &adsCh[L23].RMS[1];
	OSRegister[OS_L23_NUM2].addr = &adsCh[L23].RMS[2];
	OSRegister[OS_L23_NUM3].addr = &adsCh[L23].RMS[3];
	OSRegister[OS_L23_NUM4].addr = &adsCh[L23].RMS[4];
	OSRegister[OS_L23_NUM5].addr = &adsCh[L23].RMS[5];
	OSRegister[OS_L31_NUM0].addr = &adsCh[L31].RMS[0];
	OSRegister[OS_L31_NUM1].addr = &adsCh[L31].RMS[1];
	OSRegister[OS_L31_NUM2].addr = &adsCh[L31].RMS[2];
	OSRegister[OS_L31_NUM3].addr = &adsCh[L31].RMS[3];
	OSRegister[OS_L31_NUM4].addr = &adsCh[L31].RMS[4];
	OSRegister[OS_L31_NUM5].addr = &adsCh[L31].RMS[5];
	OSRegister[OS_inZ_NUM0].addr = &adsCh[inZ].RMS[0];
	OSRegister[OS_inZ_NUM1].addr = &adsCh[inZ].RMS[1];
	OSRegister[OS_inZ_NUM2].addr = &adsCh[inZ].RMS[2];
	OSRegister[OS_inZ_NUM3].addr = &adsCh[inZ].RMS[3];
	OSRegister[OS_inZ_NUM4].addr = &adsCh[inZ].RMS[4];
	OSRegister[OS_inZ_NUM5].addr = &adsCh[inZ].RMS[5];
	OSRegister[OS_exZ_NUM0].addr = &adsCh[exZ].RMS[0];
	OSRegister[OS_exZ_NUM1].addr = &adsCh[exZ].RMS[1];
	OSRegister[OS_exZ_NUM2].addr = &adsCh[exZ].RMS[2];
	OSRegister[OS_exZ_NUM3].addr = &adsCh[exZ].RMS[3];
	OSRegister[OS_exZ_NUM4].addr = &adsCh[exZ].RMS[4];
	OSRegister[OS_exZ_NUM5].addr = &adsCh[exZ].RMS[5];
	OSRegister[OS_Reverse_I].addr = &phaseDir[0];
	OSRegister[OS_Reverse_V].addr = &phaseDir[1];
	OSRegister[OS_R_HS0].addr = &adsCh[R].HalfRMS[0];
	OSRegister[OS_R_HS1].addr = &adsCh[R].HalfRMS[1];
	OSRegister[OS_S_HS0].addr = &adsCh[S].HalfRMS[0];
	OSRegister[OS_S_HS1].addr = &adsCh[S].HalfRMS[1];
	OSRegister[OS_T_HS0].addr = &adsCh[T].HalfRMS[0];
	OSRegister[OS_T_HS1].addr = &adsCh[T].HalfRMS[1];
	OSRegister[OS_L12_HS0].addr = &adsCh[L12].HalfRMS[0];
	OSRegister[OS_L12_HS1].addr = &adsCh[L12].HalfRMS[1];
	OSRegister[OS_L23_HS0].addr = &adsCh[L23].HalfRMS[0];
	OSRegister[OS_L23_HS1].addr = &adsCh[L23].HalfRMS[1];
	OSRegister[OS_L31_HS0].addr = &adsCh[L31].HalfRMS[0];
	OSRegister[OS_L31_HS1].addr = &adsCh[L31].HalfRMS[1];
	OSRegister[OS_inZ_HS0].addr = &adsCh[inZ].HalfRMS[0];
	OSRegister[OS_inZ_HS1].addr = &adsCh[inZ].HalfRMS[1];
	OSRegister[OS_exZ_HS0].addr = &adsCh[exZ].HalfRMS[0];
	OSRegister[OS_exZ_HS1].addr = &adsCh[exZ].HalfRMS[1];
	OSRegister[OS_R_HS_PTP0].addr = &adsCh[R].PtoP[0];
	OSRegister[OS_R_HS_PTP1].addr = &adsCh[R].PtoP[1];
	OSRegister[OS_S_HS_PTP0].addr = &adsCh[S].PtoP[0];
	OSRegister[OS_S_HS_PTP1].addr = &adsCh[S].PtoP[1];
	OSRegister[OS_T_HS_PTP0].addr = &adsCh[T].PtoP[0];
	OSRegister[OS_T_HS_PTP1].addr = &adsCh[T].PtoP[1];
	OSRegister[OS_L12_HS_PTP0].addr = &adsCh[L12].PtoP[0];
	OSRegister[OS_L12_HS_PTP1].addr = &adsCh[L12].PtoP[1];
	OSRegister[OS_L23_HS_PTP0].addr = &adsCh[L23].PtoP[0];
	OSRegister[OS_L23_HS_PTP1].addr = &adsCh[L23].PtoP[1];
	OSRegister[OS_L31_HS_PTP0].addr = &adsCh[L31].PtoP[0];
	OSRegister[OS_L31_HS_PTP1].addr = &adsCh[L31].PtoP[1];
	OSRegister[OS_inZ_HS_PTP0].addr = &adsCh[inZ].PtoP[0];
	OSRegister[OS_inZ_HS_PTP1].addr = &adsCh[inZ].PtoP[1];
	OSRegister[OS_exZ_HS_PTP0].addr = &adsCh[exZ].PtoP[0];
	OSRegister[OS_exZ_HS_PTP1].addr = &adsCh[exZ].PtoP[1];
	OSRegister[OS_DRMS0].addr = &adsP.DRMS[0];
	OSRegister[OS_DRMS1].addr = &adsP.DRMS[1];
	OSRegister[OS_DRMS2].addr = &adsP.DRMS[2];
	OSRegister[OS_Active_NUM0].addr = &adsP.Active[0];
	OSRegister[OS_Active_NUM1].addr = &adsP.Active[1];
	OSRegister[OS_Active_NUM2].addr = &adsP.Active[2];
	OSRegister[OS_Active_NUM3].addr = &adsP.Active[3];
	OSRegister[OS_Active_NUM4].addr = &adsP.Active[4];
	OSRegister[OS_Active_NUM5].addr = &adsP.Active[5];
	OSRegister[OS_APP_NUM0].addr = &adsP.Apparent[0];
	OSRegister[OS_APP_NUM1].addr = &adsP.Apparent[1];
	OSRegister[OS_APP_NUM2].addr = &adsP.Apparent[2];
	OSRegister[OS_APP_NUM3].addr = &adsP.Apparent[3];
	OSRegister[OS_APP_NUM4].addr = &adsP.Apparent[4];
	OSRegister[OS_APP_NUM5].addr = &adsP.Apparent[5];
	OSRegister[OS_PF0_NUM0].addr = &adsP.Pf[0];
	OSRegister[OS_PF0_NUM1].addr = &adsP.Pf[1];
	OSRegister[OS_PF0_NUM2].addr = &adsP.Pf[2];
	OSRegister[OS_PF0_NUM3].addr = &adsP.Pf[3];
	OSRegister[OS_PF0_NUM4].addr = &adsP.Pf[4];
	OSRegister[OS_PF0_NUM5].addr = &adsP.Pf[5];
	OSRegister[OS_Hour_Appearance].addr = &adsP.KVA;
	OSRegister[OS_Hour_Active].addr = &adsP.KWh;
	OSRegister[OS_Harmonic_I0].addr = &adsH[0].Res[0];
	OSRegister[OS_Harmonic_I1].addr = &adsH[0].Res[1];
	OSRegister[OS_Harmonic_I2].addr = &adsH[0].Res[2];
	OSRegister[OS_Harmonic_I3].addr = &adsH[0].Res[3];
	OSRegister[OS_Harmonic_I4].addr = &adsH[0].Res[4];
	OSRegister[OS_Harmonic_I5].addr = &adsH[0].Res[5];
	OSRegister[OS_Harmonic_I6].addr = &adsH[0].Res[6];
	OSRegister[OS_Harmonic_I7].addr = &adsH[0].Res[7];
	OSRegister[OS_Harmonic_I8].addr = &adsH[0].Res[8];
	OSRegister[OS_Harmonic_I9].addr = &adsH[0].Res[9];
	OSRegister[OS_Harmonic_I10].addr = &adsH[0].Res[10];
	OSRegister[OS_Harmonic_I11].addr = &adsH[0].Res[11];
	OSRegister[OS_Harmonic_I12].addr = &adsH[0].Res[12];
	OSRegister[OS_Harmonic_I13].addr = &adsH[0].Res[13];
	OSRegister[OS_Harmonic_I14].addr = &adsH[0].Res[14];
	OSRegister[OS_Harmonic_I15].addr = &adsH[0].Res[15];
	OSRegister[OS_Harmonic_I16].addr = &adsH[0].Res[16];
	OSRegister[OS_Harmonic_I17].addr = &adsH[0].Res[17];
	OSRegister[OS_Harmonic_I18].addr = &adsH[0].Res[18];
	OSRegister[OS_Harmonic_I19].addr = &adsH[0].Res[19];
	OSRegister[OS_Harmonic_I20].addr = &adsH[0].Res[20];
	OSRegister[OS_Harmonic_I21].addr = &adsH[0].Res[21];
	OSRegister[OS_Harmonic_I22].addr = &adsH[0].Res[22];
	OSRegister[OS_Harmonic_I23].addr = &adsH[0].Res[23];
	OSRegister[OS_Harmonic_I24].addr = &adsH[0].Res[24];
	OSRegister[OS_Harmonic_I25].addr = &adsH[0].Res[25];
	OSRegister[OS_Harmonic_I26].addr = &adsH[0].Res[26];
	OSRegister[OS_Harmonic_I27].addr = &adsH[0].Res[27];
	OSRegister[OS_Harmonic_I28].addr = &adsH[0].Res[28];
	OSRegister[OS_Harmonic_I29].addr = &adsH[0].Res[29];
	OSRegister[OS_Harmonic_I30].addr = &adsH[0].Res[30];
	OSRegister[OS_Harmonic_I31].addr = &adsH[0].Res[31];
	OSRegister[OS_Harmonic_I32].addr = &adsH[0].Res[32];
	OSRegister[OS_Harmonic_I33].addr = &adsH[0].Res[33];
	OSRegister[OS_Harmonic_I34].addr = &adsH[0].Res[34];
	OSRegister[OS_Harmonic_I35].addr = &adsH[0].Res[35];
	OSRegister[OS_Harmonic_I36].addr = &adsH[0].Res[36];
	OSRegister[OS_Harmonic_I37].addr = &adsH[0].Res[37];
	OSRegister[OS_Harmonic_I38].addr = &adsH[0].Res[38];
	OSRegister[OS_Harmonic_I39].addr = &adsH[0].Res[39];
	OSRegister[OS_Harmonic_I40].addr = &adsH[0].Res[40];
	OSRegister[OS_Harmonic_I41].addr = &adsH[0].Res[41];
	OSRegister[OS_Harmonic_I42].addr = &adsH[0].Res[42];
	OSRegister[OS_Harmonic_I43].addr = &adsH[0].Res[43];
	OSRegister[OS_Harmonic_I44].addr = &adsH[0].Res[44];
	OSRegister[OS_Harmonic_I45].addr = &adsH[0].Res[45];
	OSRegister[OS_Harmonic_I46].addr = &adsH[0].Res[46];
	OSRegister[OS_Harmonic_I47].addr = &adsH[0].Res[47];
	OSRegister[OS_Harmonic_I48].addr = &adsH[0].Res[48];
	OSRegister[OS_Harmonic_I49].addr = &adsH[0].Res[49];
	OSRegister[OS_Harmonic_I50].addr = &adsH[0].Res[50];
	OSRegister[OS_Harmonic_I51].addr = &adsH[0].Res[51];
	OSRegister[OS_Harmonic_I52].addr = &adsH[0].Res[52];
	OSRegister[OS_Harmonic_I53].addr = &adsH[0].Res[53];
	OSRegister[OS_Harmonic_I54].addr = &adsH[0].Res[54];
	OSRegister[OS_Harmonic_I55].addr = &adsH[0].Res[55];
	OSRegister[OS_Harmonic_I56].addr = &adsH[0].Res[56];
	OSRegister[OS_Harmonic_I57].addr = &adsH[0].Res[57];
	OSRegister[OS_Harmonic_I58].addr = &adsH[0].Res[58];
	OSRegister[OS_Harmonic_I59].addr = &adsH[0].Res[59];
	OSRegister[OS_Harmonic_I60].addr = &adsH[0].Res[60];
	OSRegister[OS_Harmonic_I61].addr = &adsH[0].Res[61];
	OSRegister[OS_Harmonic_I62].addr = &adsH[0].Res[62];
	OSRegister[OS_Harmonic_I63].addr = &adsH[0].Res[63];
	OSRegister[OS_Harmonic_V0].addr = &adsH[1].Res[0];
	OSRegister[OS_Harmonic_V1].addr = &adsH[1].Res[1];
	OSRegister[OS_Harmonic_V2].addr = &adsH[1].Res[2];
	OSRegister[OS_Harmonic_V3].addr = &adsH[1].Res[3];
	OSRegister[OS_Harmonic_V4].addr = &adsH[1].Res[4];
	OSRegister[OS_Harmonic_V5].addr = &adsH[1].Res[5];
	OSRegister[OS_Harmonic_V6].addr = &adsH[1].Res[6];
	OSRegister[OS_Harmonic_V7].addr = &adsH[1].Res[7];
	OSRegister[OS_Harmonic_V8].addr = &adsH[1].Res[8];
	OSRegister[OS_Harmonic_V9].addr = &adsH[1].Res[9];
	OSRegister[OS_Harmonic_V10].addr = &adsH[1].Res[10];
	OSRegister[OS_Harmonic_V11].addr = &adsH[1].Res[11];
	OSRegister[OS_Harmonic_V12].addr = &adsH[1].Res[12];
	OSRegister[OS_Harmonic_V13].addr = &adsH[1].Res[13];
	OSRegister[OS_Harmonic_V14].addr = &adsH[1].Res[14];
	OSRegister[OS_Harmonic_V15].addr = &adsH[1].Res[15];
	OSRegister[OS_Harmonic_V16].addr = &adsH[1].Res[16];
	OSRegister[OS_Harmonic_V17].addr = &adsH[1].Res[17];
	OSRegister[OS_Harmonic_V18].addr = &adsH[1].Res[18];
	OSRegister[OS_Harmonic_V19].addr = &adsH[1].Res[19];
	OSRegister[OS_Harmonic_V20].addr = &adsH[1].Res[20];
	OSRegister[OS_Harmonic_V21].addr = &adsH[1].Res[21];
	OSRegister[OS_Harmonic_V22].addr = &adsH[1].Res[22];
	OSRegister[OS_Harmonic_V23].addr = &adsH[1].Res[23];
	OSRegister[OS_Harmonic_V24].addr = &adsH[1].Res[24];
	OSRegister[OS_Harmonic_V25].addr = &adsH[1].Res[25];
	OSRegister[OS_Harmonic_V26].addr = &adsH[1].Res[26];
	OSRegister[OS_Harmonic_V27].addr = &adsH[1].Res[27];
	OSRegister[OS_Harmonic_V28].addr = &adsH[1].Res[28];
	OSRegister[OS_Harmonic_V29].addr = &adsH[1].Res[29];
	OSRegister[OS_Harmonic_V30].addr = &adsH[1].Res[30];
	OSRegister[OS_Harmonic_V31].addr = &adsH[1].Res[31];
	OSRegister[OS_Harmonic_V32].addr = &adsH[1].Res[32];
	OSRegister[OS_Harmonic_V33].addr = &adsH[1].Res[33];
	OSRegister[OS_Harmonic_V34].addr = &adsH[1].Res[34];
	OSRegister[OS_Harmonic_V35].addr = &adsH[1].Res[35];
	OSRegister[OS_Harmonic_V36].addr = &adsH[1].Res[36];
	OSRegister[OS_Harmonic_V37].addr = &adsH[1].Res[37];
	OSRegister[OS_Harmonic_V38].addr = &adsH[1].Res[38];
	OSRegister[OS_Harmonic_V39].addr = &adsH[1].Res[39];
	OSRegister[OS_Harmonic_V40].addr = &adsH[1].Res[40];
	OSRegister[OS_Harmonic_V41].addr = &adsH[1].Res[41];
	OSRegister[OS_Harmonic_V42].addr = &adsH[1].Res[42];
	OSRegister[OS_Harmonic_V43].addr = &adsH[1].Res[43];
	OSRegister[OS_Harmonic_V44].addr = &adsH[1].Res[44];
	OSRegister[OS_Harmonic_V45].addr = &adsH[1].Res[45];
	OSRegister[OS_Harmonic_V46].addr = &adsH[1].Res[46];
	OSRegister[OS_Harmonic_V47].addr = &adsH[1].Res[47];
	OSRegister[OS_Harmonic_V48].addr = &adsH[1].Res[48];
	OSRegister[OS_Harmonic_V49].addr = &adsH[1].Res[49];
	OSRegister[OS_Harmonic_V50].addr = &adsH[1].Res[50];
	OSRegister[OS_Harmonic_V51].addr = &adsH[1].Res[51];
	OSRegister[OS_Harmonic_V52].addr = &adsH[1].Res[52];
	OSRegister[OS_Harmonic_V53].addr = &adsH[1].Res[53];
	OSRegister[OS_Harmonic_V54].addr = &adsH[1].Res[54];
	OSRegister[OS_Harmonic_V55].addr = &adsH[1].Res[55];
	OSRegister[OS_Harmonic_V56].addr = &adsH[1].Res[56];
	OSRegister[OS_Harmonic_V57].addr = &adsH[1].Res[57];
	OSRegister[OS_Harmonic_V58].addr = &adsH[1].Res[58];
	OSRegister[OS_Harmonic_V59].addr = &adsH[1].Res[59];
	OSRegister[OS_Harmonic_V60].addr = &adsH[1].Res[60];
	OSRegister[OS_Harmonic_V61].addr = &adsH[1].Res[61];
	OSRegister[OS_Harmonic_V62].addr = &adsH[1].Res[62];
	OSRegister[OS_Harmonic_V63].addr = &adsH[1].Res[63];
	OSRegister[OS_Harmonic_Z0].addr = &adsH[2].Res[0];
	OSRegister[OS_Harmonic_Z1].addr = &adsH[2].Res[1];
	OSRegister[OS_Harmonic_Z2].addr = &adsH[2].Res[2];
	OSRegister[OS_Harmonic_Z3].addr = &adsH[2].Res[3];
	OSRegister[OS_Harmonic_Z4].addr = &adsH[2].Res[4];
	OSRegister[OS_Harmonic_Z5].addr = &adsH[2].Res[5];
	OSRegister[OS_Harmonic_Z6].addr = &adsH[2].Res[6];
	OSRegister[OS_Harmonic_Z7].addr = &adsH[2].Res[7];
	OSRegister[OS_Harmonic_Z8].addr = &adsH[2].Res[8];
	OSRegister[OS_Harmonic_Z9].addr = &adsH[2].Res[9];
	OSRegister[OS_Harmonic_Z10].addr = &adsH[2].Res[10];
	OSRegister[OS_Harmonic_Z11].addr = &adsH[2].Res[11];
	OSRegister[OS_Harmonic_Z12].addr = &adsH[2].Res[12];
	OSRegister[OS_Harmonic_Z13].addr = &adsH[2].Res[13];
	OSRegister[OS_Harmonic_Z14].addr = &adsH[2].Res[14];
	OSRegister[OS_Harmonic_Z15].addr = &adsH[2].Res[15];
	OSRegister[OS_Harmonic_Z16].addr = &adsH[2].Res[16];
	OSRegister[OS_Harmonic_Z17].addr = &adsH[2].Res[17];
	OSRegister[OS_Harmonic_Z18].addr = &adsH[2].Res[18];
	OSRegister[OS_Harmonic_Z19].addr = &adsH[2].Res[19];
	OSRegister[OS_Harmonic_Z20].addr = &adsH[2].Res[20];
	OSRegister[OS_Harmonic_Z21].addr = &adsH[2].Res[21];
	OSRegister[OS_Harmonic_Z22].addr = &adsH[2].Res[22];
	OSRegister[OS_Harmonic_Z23].addr = &adsH[2].Res[23];
	OSRegister[OS_Harmonic_Z24].addr = &adsH[2].Res[24];
	OSRegister[OS_Harmonic_Z25].addr = &adsH[2].Res[25];
	OSRegister[OS_Harmonic_Z26].addr = &adsH[2].Res[26];
	OSRegister[OS_Harmonic_Z27].addr = &adsH[2].Res[27];
	OSRegister[OS_Harmonic_Z28].addr = &adsH[2].Res[28];
	OSRegister[OS_Harmonic_Z29].addr = &adsH[2].Res[29];
	OSRegister[OS_Harmonic_Z30].addr = &adsH[2].Res[30];
	OSRegister[OS_Harmonic_Z31].addr = &adsH[2].Res[31];
	OSRegister[OS_Harmonic_Z32].addr = &adsH[2].Res[32];
	OSRegister[OS_Harmonic_Z33].addr = &adsH[2].Res[33];
	OSRegister[OS_Harmonic_Z34].addr = &adsH[2].Res[34];
	OSRegister[OS_Harmonic_Z35].addr = &adsH[2].Res[35];
	OSRegister[OS_Harmonic_Z36].addr = &adsH[2].Res[36];
	OSRegister[OS_Harmonic_Z37].addr = &adsH[2].Res[37];
	OSRegister[OS_Harmonic_Z38].addr = &adsH[2].Res[38];
	OSRegister[OS_Harmonic_Z39].addr = &adsH[2].Res[39];
	OSRegister[OS_Harmonic_Z40].addr = &adsH[2].Res[40];
	OSRegister[OS_Harmonic_Z41].addr = &adsH[2].Res[41];
	OSRegister[OS_Harmonic_Z42].addr = &adsH[2].Res[42];
	OSRegister[OS_Harmonic_Z43].addr = &adsH[2].Res[43];
	OSRegister[OS_Harmonic_Z44].addr = &adsH[2].Res[44];
	OSRegister[OS_Harmonic_Z45].addr = &adsH[2].Res[45];
	OSRegister[OS_Harmonic_Z46].addr = &adsH[2].Res[46];
	OSRegister[OS_Harmonic_Z47].addr = &adsH[2].Res[47];
	OSRegister[OS_Harmonic_Z48].addr = &adsH[2].Res[48];
	OSRegister[OS_Harmonic_Z49].addr = &adsH[2].Res[49];
	OSRegister[OS_Harmonic_Z50].addr = &adsH[2].Res[50];
	OSRegister[OS_Harmonic_Z51].addr = &adsH[2].Res[51];
	OSRegister[OS_Harmonic_Z52].addr = &adsH[2].Res[52];
	OSRegister[OS_Harmonic_Z53].addr = &adsH[2].Res[53];
	OSRegister[OS_Harmonic_Z54].addr = &adsH[2].Res[54];
	OSRegister[OS_Harmonic_Z55].addr = &adsH[2].Res[55];
	OSRegister[OS_Harmonic_Z56].addr = &adsH[2].Res[56];
	OSRegister[OS_Harmonic_Z57].addr = &adsH[2].Res[57];
	OSRegister[OS_Harmonic_Z58].addr = &adsH[2].Res[58];
	OSRegister[OS_Harmonic_Z59].addr = &adsH[2].Res[59];
	OSRegister[OS_Harmonic_Z60].addr = &adsH[2].Res[60];
	OSRegister[OS_Harmonic_Z61].addr = &adsH[2].Res[61];
	OSRegister[OS_Harmonic_Z62].addr = &adsH[2].Res[62];
	OSRegister[OS_Harmonic_Z63].addr = &adsH[2].Res[63];
	OSRegister[OS_Freq].addr = &adsF.Frequency;
	OSRegister[OS_Cloop_IN0].addr = &adcCh[CL_AI0].Value;
	OSRegister[OS_Cloop_IN1].addr = &adcCh[CL_AI1].Value;
	OSRegister[OS_Cloop_OUT].addr = &adcCh[CL_AO].Value;
	OSRegister[OS_Channel0].addr = &adcCh[LOGIC_X0].Value;
	OSRegister[OS_Channel1].addr = &adcCh[LOGIC_X1].Value;
	OSRegister[OS_HDC_TEMP].addr = &adcCh[HDC_TEMP].Value;
	OSRegister[OS_HDC_Humidity].addr = &adcCh[HDC_HUMID].Value;
	OSRegister[OS_PT100].addr = &adcCh[PT100_TEMP].Value;
	OSRegister[OS_Voltage_R].addr = &wt[V_L12].setValue;
	OSRegister[OS_Voltage_S].addr = &wt[V_L23].setValue;
	OSRegister[OS_Voltage_T].addr = &wt[V_L31].setValue;
	OSRegister[OS_Voltage_UB].addr = &wt[V_un].setValue;
	OSRegister[OS_IL1].addr = &wt[IR].setValue;
	OSRegister[OS_IL2].addr = &wt[IS].setValue;
	OSRegister[OS_IL3].addr = &wt[IT].setValue;
	OSRegister[OS_Current_exZI].addr = &wt[IZ].setValue;
	OSRegister[OS_POWER_ACT].addr = &wt[P_Active].setValue;
	OSRegister[OS_POWER_APP].addr = &wt[P_Appearance].setValue;
	OSRegister[OS_POWER_F].addr = &wt[PF].setValue;
	OSRegister[OS_POWER_H].addr = &wt[P_Hours].setValue;
	OSRegister[OS_Current_AVG].addr = &OSRegister[OS_Current_AVG].value;
	OSRegister[OS_Current_MAX].addr = &OSRegister[OS_Current_MAX].value;
	OSRegister[OS_Current_MIN].addr = &OSRegister[OS_Current_MIN].value;
	OSRegister[OS_CurrentUB].addr = &OSRegister[OS_CurrentUB].value;
	OSRegister[OS_Voltage_AVG].addr = &OSRegister[OS_Voltage_AVG].value;
	OSRegister[OS_Voltage_MAX].addr = &OSRegister[OS_Voltage_MAX].value;
	OSRegister[OS_Voltage_MIN].addr = &OSRegister[OS_Voltage_MIN].value;
	OSRegister[OS_F1].addr = &wt[F1].setValue;
	OSRegister[OS_F3].addr = &wt[F3].setValue;
	OSRegister[OS_F5].addr = &wt[F5].setValue;
	OSRegister[OS_F7].addr = &wt[F7].setValue;
	OSRegister[OS_F9].addr = &wt[F9].setValue;
	OSRegister[OS_F11].addr = &wt[F11].setValue;
	OSRegister[OS_F13].addr = &wt[F13].setValue;
	OSRegister[OS_F15].addr = &wt[F15].setValue;
	OSRegister[OS_F17].addr = &wt[F17].setValue;
	OSRegister[OS_F19].addr = &wt[F19].setValue;
	OSRegister[OS_F21].addr = &wt[F21].setValue;
	OSRegister[OS_F23].addr = &wt[F23].setValue;
	OSRegister[OS_F25].addr = &wt[F25].setValue;
	OSRegister[OS_F27].addr = &wt[F27].setValue;
	OSRegister[OS_F29].addr = &wt[F29].setValue;
	OSRegister[OS_F31].addr = &wt[F31].setValue;
	OSRegister[OS_F33].addr = &wt[F33].setValue;
	OSRegister[OS_F35].addr = &wt[F35].setValue;
	OSRegister[OS_F37].addr = &wt[F37].setValue;
	OSRegister[OS_F39].addr = &wt[F39].setValue;
	OSRegister[OS_F41].addr = &wt[F41].setValue;
	OSRegister[OS_F43].addr = &wt[F43].setValue;
	OSRegister[OS_F45].addr = &wt[F45].setValue;
	OSRegister[OS_F47].addr = &wt[F47].setValue;
	OSRegister[OS_F49].addr = &wt[F49].setValue;
	OSRegister[OS_F51].addr = &wt[F51].setValue;
	OSRegister[OS_PT_TEMP].addr = &wt[TEMP_PT100].setValue;
	OSRegister[OS_ADC_TEMP].addr = &wt[TEMP_Temperature].setValue;
	OSRegister[OS_ADC_HUMI].addr = &wt[TEMP_Humidity].setValue;
	OSRegister[OS_AI0].addr = &wt[AI0].setValue;
	OSRegister[OS_AI1].addr = &wt[AI1].setValue;
	OSRegister[OS_AO1].addr = &OSRegister[OS_AO1].value;
	OSRegister[OS_LOAD_I].addr = &wt[LOAD_I].setValue;
	OSRegister[OS_LOAD_V].addr = &wt[LOAD_V].setValue;
	OSRegister[OS_LOAD_P].addr = &wt[LOAD_P].setValue;
	OSRegister[OS_LOAD_ZI].addr = &wt[LOAD_Z].setValue;
	OSRegister[OS_Relay_Status].addr = &OSRegister[OS_Relay_Status].value;
	OSRegister[OS_MTR_LIFE_Days].addr = &wt[MTR_LIFE_Days].setValue;
	OSRegister[OS_MTR_LIFE_Hrs].addr = &wt[MTR_LIFE_Hrs].setValue;
	OSRegister[OS_MTR_CNT_Starts].addr = &wt[MTR_CNT_Starts].setValue;
	OSRegister[OS_MTR_LIFE_Min].addr = &OSRegister[OS_MTR_LIFE_Min].value;
	OSRegister[OS_STATUS_PLI].addr = &OSRegister[OS_STATUS_PLI].value;
	OSRegister[OS_STATUS_PLV].addr = &OSRegister[OS_STATUS_PLV].value;
	OSRegister[OS_Active_KWH].addr =  &wt[P_Hours_KWh].setValue;
	OSRegister[OS_Reactive_KWH].addr = &OSRegister[OS_Reactive_KWH].value;
	OSRegister[OS_OF_Duration].addr = &wt[OF_Freq_Duration].setValue;
	OSRegister[OS_SHOW_P_MWh_KWh].addr = &wt[SHOWP_MWh_KWh].setValue;
	OSRegister[OS_REV_ONOFF].addr = &wt[REV_OnOff].setValue;
	OSRegister[OS_REV_Threshold].addr = &wt[THRES_Threshold].setValue;
	OSRegister[OS_REV_Duration].addr = &wt[DELAY_Duration].setValue;
	OSRegister[OS_OC_STATUS].addr = &wt[OC_Type].setValue;
	OSRegister[OS_OC_Threshold].addr = &wt[DEF_Threshold].setValue;
	OSRegister[OS_OC_Duration].addr = &wt[DEF_Duration].setValue;
	OSRegister[OS_INV_Threshold].addr = &wt[INV_Threshold].setValue;
	OSRegister[OS_INV_CLASS].addr = &wt[INV_Class].setValue;
	OSRegister[OS_UC_Threshold].addr = &wt[UC_Threshold].setValue;
	OSRegister[OS_UC_Duration].addr = &wt[UC_Duration].setValue;
	OSRegister[OS_SC_Threshold].addr = &wt[SHORT_Threshold].setValue;
	OSRegister[OS_SC_Duration].addr = &wt[SHORT_Duration].setValue;
	OSRegister[OS_I_PL_ONOFF].addr = &wt[PL_OnOff].setValue;
	OSRegister[OS_I_PL_Duration].addr = &wt[PL_Duration].setValue;
	OSRegister[OS_I_UB_Threshold].addr = &wt[UNB_Threshold].setValue;
	OSRegister[OS_I_UB_Duration].addr = &wt[UNB_Duration].setValue;
	OSRegister[OS_STALL_Threshold].addr = &wt[STALL_Threshold].setValue;
	OSRegister[OS_STALL_Duration].addr = &wt[STALL_Duration].setValue;
	OSRegister[OS_JAM_Threshold].addr = &wt[JAM_Threshold].setValue;
	OSRegister[OS_JAM_Duration].addr = &wt[JAM_Duration].setValue;
	OSRegister[OS_EF_Threshold].addr = &wt[EF_Threshold].setValue;
	OSRegister[OS_EF_Duration].addr = &wt[EF_Duration].setValue;
	OSRegister[OS_EF_InEX].addr = &wt[EF_InEx].setValue;
	OSRegister[OS_EF_CT_Numer].addr = &wt[EF_CT_Numer].setValue;
	OSRegister[OS_EF_CT_Denom].addr = &wt[EF_CT_Denom].setValue;
	OSRegister[OS_CT_Numer].addr = &wt[CT_Numer].setValue;
	OSRegister[OS_CT_Denom].addr = &wt[CT_Denom].setValue;
	OSRegister[OS_V_REV_Rate].addr = &wt[V_Rated].setValue;
	OSRegister[OS_V_REV_STATUS].addr = &wt[VREV_OnOff].setValue;
	OSRegister[OS_OV_Threshold].addr = &wt[OV_Threshold].setValue;
	OSRegister[OS_OV_Duration].addr = &wt[OV_Duration].setValue;
	OSRegister[OS_UV_Threshold].addr = &wt[UV_Threshold].setValue;
	OSRegister[OS_UV_Duration].addr = &wt[UV_Duration].setValue;
	OSRegister[OS_V_PL_Threshold].addr = &wt[VPL_Threshold].setValue;
	OSRegister[OS_V_PL_Duration].addr = &wt[VPL_Duration].setValue;
	OSRegister[OS_V_UB_Threshold].addr = &wt[VUNB_Threshold].setValue;
	OSRegister[OS_V_UB_Duration].addr = &wt[VUNB_Duration].setValue;
	OSRegister[OS_OF_FREQ].addr = &wt[OF_Frequency].setValue;
	OSRegister[OS_POWER_RATE].addr = &wt[P_Rated].setValue;
	OSRegister[OS_OP_Threshold].addr = &wt[OP_Threshold].setValue;
	OSRegister[OS_OP_Duration].addr = &wt[OP_Duration].setValue;
	OSRegister[OS_UP_Threshold].addr = &wt[UP_Threshold].setValue;
	OSRegister[OS_UP_Duration].addr = &wt[UP_Duration].setValue;
	OSRegister[OS_OPF_Threshold].addr = &wt[HPF_Threshold].setValue;
	OSRegister[OS_OPF_Duration].addr = &wt[HPF_Duration].setValue;
	OSRegister[OS_UPF_Threshold].addr = &wt[LPF_Threshold].setValue;
	OSRegister[OS_UPF_Duration].addr = &wt[LPF_Duration].setValue;
	OSRegister[OS_F_Rated].addr = &wt[HF_Rated].setValue;
	OSRegister[OS_SHOW_HDISPLAY].addr = &wt[HTARGET_Channel].setValue;
	OSRegister[OS_SHOW_HDISPLAY_V].addr = &wt[HTARGET_V_Channel].setValue;
	OSRegister[OS_SHOW_I].addr = &wt[SHOWI_OnOff].setValue;
	OSRegister[OS_SHOW_V].addr = &wt[SHOWV_OnOff].setValue;
	OSRegister[OS_SHOW_P].addr = &wt[SHOWP_OnOff].setValue;
	OSRegister[OS_SHOW_H].addr = &wt[SHOWH_OnOff].setValue;
	OSRegister[OS_SHOW_T].addr = &wt[SHOWT_OnOff].setValue;
	OSRegister[OS_SHOW_420].addr = &wt[SHOW420_OnOff].setValue;
	OSRegister[OS_SHOW_LOAD].addr = &wt[SHOWL_OnOff].setValue;
	OSRegister[OS_SHOW_Motor].addr = &wt[SHOWM_OnOff].setValue;
	OSRegister[OS_SHOW_LOGIC].addr = &wt[SHOWLGC_OnOff].setValue;
	OSRegister[OS_SHOW_Speed].addr = &wt[SHOWSPEED_NorFast].setValue;
	OSRegister[OS_SHOW_EnergySave].addr = &wt[SCRSAVE_OnOff].setValue;
	OSRegister[OS_Brightness].addr = &wt[BRIGHTNESS].setValue;
	OSRegister[OS_EVT1_TYPE].addr = &wt[EVT1_TYPE].setValue;
	OSRegister[OS_EVT1_INT].addr = &wt[EVT1_INT].setValue;
	OSRegister[OS_EVT1_FRACTION].addr = &wt[EVT1_FRACTION].setValue;
	OSRegister[OS_EVT1_HH].addr = &wt[EVT1_HH].setValue;
	OSRegister[OS_EVT1_MM].addr = &wt[EVT1_MM].setValue;
	OSRegister[OS_EVT1_SS].addr = &wt[EVT1_SS].setValue;
	OSRegister[OS_EVT1_YYYY].addr = &wt[EVT1_YYYY].setValue;
	OSRegister[OS_EVT1_MN].addr = &wt[EVT1_MN].setValue;
	OSRegister[OS_EVT1_DD].addr = &wt[EVT1_DD].setValue;
	OSRegister[OS_EVT1_R].addr = &OSRegister[OS_EVT1_R].value;
	OSRegister[OS_EVT1_S].addr = &OSRegister[OS_EVT1_S].value;
	OSRegister[OS_EVT1_T].addr = &OSRegister[OS_EVT1_T].value;
	OSRegister[OS_EVT1_AP].addr = &OSRegister[OS_EVT1_AP].value;
	OSRegister[OS_EVT1_RP].addr = &OSRegister[OS_EVT1_RP].value;
	OSRegister[OS_EVT1_PF].addr = &OSRegister[OS_EVT1_PF].value;
	OSRegister[OS_EVT1_IL1].addr = &OSRegister[OS_EVT1_IL1].value;
	OSRegister[OS_EVT1_IL2].addr = &OSRegister[OS_EVT1_IL2].value;
	OSRegister[OS_EVT1_IL3].addr = &OSRegister[OS_EVT1_IL3].value;
	OSRegister[OS_EVT1_GND].addr = &OSRegister[OS_EVT1_GND].value;
	OSRegister[OS_EVT2_TYPE].addr = &wt[EVT2_TYPE].setValue;
	OSRegister[OS_EVT2_INT].addr = &wt[EVT2_INT].setValue;
	OSRegister[OS_EVT2_FRACTION].addr = &wt[EVT2_FRACTION].setValue;
	OSRegister[OS_EVT2_HH].addr = &wt[EVT2_HH].setValue;
	OSRegister[OS_EVT2_MM].addr = &wt[EVT2_MM].setValue;
	OSRegister[OS_EVT2_SS].addr = &wt[EVT2_SS].setValue;
	OSRegister[OS_EVT2_YYYY].addr = &wt[EVT2_YYYY].setValue;
	OSRegister[OS_EVT2_MN].addr = &wt[EVT2_MN].setValue;
	OSRegister[OS_EVT2_DD].addr = &wt[EVT2_DD].setValue;
	OSRegister[OS_EVT2_R].addr = &OSRegister[OS_EVT2_R].value;
	OSRegister[OS_EVT2_S].addr = &OSRegister[OS_EVT2_S].value;
	OSRegister[OS_EVT2_T].addr = &OSRegister[OS_EVT2_T].value;
	OSRegister[OS_EVT2_AP].addr = &OSRegister[OS_EVT2_AP].value;
	OSRegister[OS_EVT2_RP].addr = &OSRegister[OS_EVT2_RP].value;
	OSRegister[OS_EVT2_PF].addr = &OSRegister[OS_EVT2_PF].value;
	OSRegister[OS_EVT2_IL1].addr = &OSRegister[OS_EVT2_IL1].value;
	OSRegister[OS_EVT2_IL2].addr = &OSRegister[OS_EVT2_IL2].value;
	OSRegister[OS_EVT2_IL3].addr = &OSRegister[OS_EVT2_IL3].value;
	OSRegister[OS_EVT2_GND].addr = &OSRegister[OS_EVT2_GND].value;
	OSRegister[OS_EVT3_TYPE].addr = &wt[EVT3_TYPE].setValue;
	OSRegister[OS_EVT3_INT].addr = &wt[EVT3_INT].setValue;
	OSRegister[OS_EVT3_FRACTION].addr = &wt[EVT3_FRACTION].setValue;
	OSRegister[OS_EVT3_HH].addr = &wt[EVT3_HH].setValue;
	OSRegister[OS_EVT3_MM].addr = &wt[EVT3_MM].setValue;
	OSRegister[OS_EVT3_SS].addr = &wt[EVT3_SS].setValue;
	OSRegister[OS_EVT3_YYYY].addr = &wt[EVT3_YYYY].setValue;
	OSRegister[OS_EVT3_MN].addr = &wt[EVT3_MN].setValue;
	OSRegister[OS_EVT3_DD].addr = &wt[EVT3_DD].setValue;
	OSRegister[OS_EVT3_R].addr = &OSRegister[OS_EVT3_R].value;
	OSRegister[OS_EVT3_S].addr = &OSRegister[OS_EVT3_S].value;
	OSRegister[OS_EVT3_T].addr = &OSRegister[OS_EVT3_T].value;
	OSRegister[OS_EVT3_AP].addr = &OSRegister[OS_EVT3_AP].value;
	OSRegister[OS_EVT3_RP].addr = &OSRegister[OS_EVT3_RP].value;
	OSRegister[OS_EVT3_PF].addr = &OSRegister[OS_EVT3_PF].value;
	OSRegister[OS_EVT3_IL1].addr = &OSRegister[OS_EVT3_IL1].value;
	OSRegister[OS_EVT3_IL2].addr = &OSRegister[OS_EVT3_IL2].value;
	OSRegister[OS_EVT3_IL3].addr = &OSRegister[OS_EVT3_IL3].value;
	OSRegister[OS_EVT3_GND].addr = &OSRegister[OS_EVT3_GND].value;
	OSRegister[OS_PHASES_Nbr].addr = &wt[PHASES_Nbr].setValue;
	OSRegister[OS_ALR_STATUS].addr = &wt[ALR_OnOff].setValue;
	OSRegister[OS_ALR_OC].addr = &wt[ALR_OverCurrent].setValue;
	OSRegister[OS_ALR_TempOver].addr = &wt[ALR_TempOver].setValue;
	OSRegister[OS_ALR_TempUnder].addr = &wt[ALR_TempUnder].setValue;
	OSRegister[OS_ALR_HumOver].addr = &wt[ALR_HumidOver].setValue;
	OSRegister[OS_ALR_HumUnder].addr = &wt[ALR_HumidUnder].setValue;
	OSRegister[OS_ALR_PT100Over].addr = &wt[ALR_PT100Over].setValue;
	OSRegister[OS_ALR_PT100Under].addr = &wt[ALR_PT100Under].setValue;
	OSRegister[OS_ALR_420AOver].addr = &wt[ALR_CurrentLoop0Over].setValue;
	OSRegister[OS_Reseved0].addr = &OSRegister[OS_Reseved0].value;
	OSRegister[OS_ALR_420BOver].addr = &wt[ALR_CurrentLoop1Over].setValue;
	OSRegister[OS_Reseved1].addr = &OSRegister[OS_Reseved1].value;
	OSRegister[OS_ALR_HarmonicTarget].addr = &wt[ALR_HarmonicTarget].setValue;
	OSRegister[OS_ALR_HarmonicOder].addr = &wt[ALR_HarmonicOrder].setValue;
	OSRegister[OS_ALR_HarmonicPercent].addr = &wt[ALR_HarmonicPercentage].setValue;
	OSRegister[OS_ALR_MotorDay].addr = &wt[ALR_MotorDays].setValue;
	OSRegister[OS_ALR_MotorCount].addr = &wt[ALR_MotorCountOfRun].setValue;
	OSRegister[OS_ALR_MODE].addr = &wt[ALR_ModeNorInvPul].setValue;
	OSRegister[OS_EOCR_Year].addr = &wt[DATE_YYYY].setValue;
	OSRegister[OS_EOCR_Month].addr = &wt[DATE_MM].setValue;
	OSRegister[OS_EOCR_Day].addr = &wt[DATE_DD].setValue;
	OSRegister[OS_EOCR_Hour].addr = &wt[TIME_HH].setValue;
	OSRegister[OS_EOCR_Min].addr = &wt[TIME_MM].setValue;
	OSRegister[OS_EOCR_SEC].addr = &wt[TIME_SS].setValue;
	//OSRegister[OS_EOCR_TimeSync].addr = &wt[TIME_OnOff].setValue;
	OSRegister[OS_EOCR_Curloop].addr = &wt[CURLOOP_AO_Target].setValue;
	OSRegister[OS_Modbus_Select].addr = &wt[MODBUS_TCPRTU].setValue;
	OSRegister[OS_Modbus_IP1].addr = &wt[IP_1].setValue;
	OSRegister[OS_Modbus_IP2].addr = &wt[IP_2].setValue;
	OSRegister[OS_Modbus_IP3].addr = &wt[IP_3].setValue;
	OSRegister[OS_Modbus_IP4].addr = &wt[IP_4].setValue;
	OSRegister[OS_Modbus_Sub1].addr = &wt[SUB_1].setValue;
	OSRegister[OS_Modbus_Sub2].addr = &wt[SUB_2].setValue;
	OSRegister[OS_Modbus_Sub3].addr = &wt[SUB_3].setValue;
	OSRegister[OS_Modbus_Sub4].addr = &wt[SUB_4].setValue;
	OSRegister[OS_Modbus_Gate1].addr = &wt[GATEWAY_1].setValue;
	OSRegister[OS_Modbus_Gate2].addr = &wt[GATEWAY_2].setValue;
	OSRegister[OS_Modbus_Gate3].addr = &wt[GATEWAY_3].setValue;
	OSRegister[OS_Modbus_Gate4].addr = &wt[GATEWAY_4].setValue;
	OSRegister[OS_Modbus_MAC1].addr = &OSRegister[OS_Modbus_MAC1].value;
	OSRegister[OS_Modbus_MAC2].addr = &OSRegister[OS_Modbus_MAC2].value;
	OSRegister[OS_Modbus_MAC3].addr = &OSRegister[OS_Modbus_MAC3].value;
	OSRegister[OS_Modbus_MAC4].addr = &OSRegister[OS_Modbus_MAC4].value;
	OSRegister[OS_Modbus_MAC5].addr = &OSRegister[OS_Modbus_MAC5].value;
	OSRegister[OS_Modbus_MAC6].addr = &OSRegister[OS_Modbus_MAC6].value;
	OSRegister[OS_SNTP_IP1].addr = &OSRegister[OS_SNTP_IP1].value;
	OSRegister[OS_SNTP_IP2].addr = &OSRegister[OS_SNTP_IP2].value;
	OSRegister[OS_SNTP_IP3].addr = &OSRegister[OS_SNTP_IP3].value;
	OSRegister[OS_SNTP_IP4].addr = &OSRegister[OS_SNTP_IP4].value;
	OSRegister[OS_Modbus_ID].addr = &wt[RTU_Id].setValue;
	OSRegister[OS_Modbus_Boardrate].addr = &wt[RTU_Speed].setValue;
	OSRegister[OS_RST_Mode].addr = &wt[RST_Mode].setValue;
	OSRegister[OS_RST_Duration].addr = &wt[RST_Duration].setValue;
	OSRegister[OS_YD_OnOff].addr = &wt[YD_OnOff].setValue;
	OSRegister[OS_FAIL_SAFE].addr = &wt[FAILSAFE_OnOff].setValue;
	OSRegister[OS_CurrentLoop_Rage].addr = &wt[CURRENTLOOP_Range].setValue;
	OSRegister[OS_Remote_ONOFF].addr = &wt[REMOTE_OnOff].setValue;
	OSRegister[OS_PW_STATUS].addr = &wt[PWCONFIG_OnOff].setValue;
	OSRegister[OS_PW_VALUE1].addr = &wt[PIN_1].setValue;
	OSRegister[OS_PW_VALUE2].addr = &wt[PIN_2].setValue;
	OSRegister[OS_PW_VALUE3].addr = &wt[PIN_3].setValue;
	OSRegister[OS_PW_VALUE4].addr = &wt[PIN_4].setValue;
	OSRegister[OS_FRESET].addr = &wt[FRESET_Confirm].setValue;
	OSRegister[OS_Motor_Reset_Confirm].addr = &wt[MTR_Reset_Confirm].setValue;
	OSRegister[OS_EOCR_RUN_day].addr = &wt[RUN_Days].setValue;
	OSRegister[OS_EOCR_RUN_Hour].addr = &wt[RUN_Hours].setValue;
	OSRegister[OS_EOCR_Version].addr = &OSRegister[OS_EOCR_Version].value;
	OSRegister[OS_PW1].addr = &wt[PW1].setValue;
	OSRegister[OS_PW2].addr = &wt[PW2].setValue;
	OSRegister[OS_PW3].addr = &wt[PW3].setValue;
	OSRegister[OS_PW4].addr = &wt[PW4].setValue;
	OSRegister[OS_RESTART].addr = &wt[RESTART_Confirm].setValue;
	OSRegister[OS_Level].addr = &OSRegister[OS_Level].value;
	OSRegister[OS_Admin].addr = &OSRegister[OS_Admin].value;
	OSRegister[OS_Engineer].addr = &OSRegister[OS_Engineer].value;
	OSRegister[OS_Super].addr = &OSRegister[OS_Super].value;
	OSRegister[OS_RLY_PRTOECT].addr = &OSRegister[OS_RLY_PRTOECT].value;
	OSRegister[OS_RLY_ARM].addr = &OSRegister[OS_RLY_ARM].value;
	OSRegister[OS_RLY_Z].addr = &OSRegister[OS_RLY_Z].value;
	OSRegister[OS_RLY_LOGIC0].addr = &OSRegister[OS_RLY_LOGIC0].value;
	OSRegister[OS_RLY_LOGIC1].addr = &OSRegister[OS_RLY_LOGIC1].value;
	OSRegister[OS_OC_FAULT].addr = &OSRegister[OS_OC_FAULT].value;
	OSRegister[OS_UC_FAULT].addr = &OSRegister[OS_UC_FAULT].value;
	OSRegister[OS_SC_FAULT].addr = &OSRegister[OS_SC_FAULT].value;
	OSRegister[OS_IPL_FAULT].addr = &OSRegister[OS_IPL_FAULT].value;
	OSRegister[OS_IUB_FAULT].addr = &OSRegister[OS_IUB_FAULT].value;
	OSRegister[OS_STALL_FAULT].addr = &OSRegister[OS_STALL_FAULT].value;
	OSRegister[OS_JAM_FAULT].addr = &OSRegister[OS_JAM_FAULT].value;
	OSRegister[OS_EF_FAULT].addr = &OSRegister[OS_EF_FAULT].value;
	OSRegister[OS_OV_FAULT].addr = &OSRegister[OS_OV_FAULT].value;
	OSRegister[OS_UV_FAULT].addr = &OSRegister[OS_UV_FAULT].value;
	OSRegister[OS_VPL_FAULT].addr = &OSRegister[OS_VPL_FAULT].value;
	OSRegister[OS_VUB_FAULT].addr = &OSRegister[OS_VUB_FAULT].value;
	OSRegister[OS_OVF_FAULT].addr = &OSRegister[OS_OVF_FAULT].value;
	OSRegister[OS_OP_FAULT].addr = &OSRegister[OS_OP_FAULT].value;
	OSRegister[OS_UP_FAULT].addr = &OSRegister[OS_UP_FAULT].value;
	OSRegister[OS_OPF_FAULT].addr = &OSRegister[OS_OPF_FAULT].value;
	OSRegister[OS_UPF_FAULT].addr = &OSRegister[OS_UPF_FAULT].value;
	OSRegister[OS_Rev_I_FAULT].addr = &OSRegister[OS_Rev_I_FAULT].value;
	OSRegister[OS_Rev_V_FAULT].addr = &OSRegister[OS_Rev_V_FAULT].value;
	OSRegister[OS_MOTOR_STATUS].addr = &OSRegister[OS_MOTOR_STATUS].value;
	OSRegister[OS_Alert_FAULT].addr = &OSRegister[OS_Alert_FAULT].value;
	OSRegister[OS_LOGIC0_CMD].addr = &OSRegister[OS_LOGIC0_CMD].value;
	OSRegister[OS_LOGIC0_OBJ0].addr = &OSRegister[OS_LOGIC0_OBJ0].value;
	OSRegister[OS_LOGIC0_OBJ1].addr = &OSRegister[OS_LOGIC0_OBJ1].value;
	OSRegister[OS_LOGIC0_Result].addr = &OSRegister[OS_LOGIC0_Result].value;
	OSRegister[OS_LOGIC1_CMD].addr = &OSRegister[OS_LOGIC1_CMD].value;
	OSRegister[OS_LOGIC1_OBJ0].addr = &OSRegister[OS_LOGIC1_OBJ0].value;
	OSRegister[OS_LOGIC1_OBJ1].addr = &OSRegister[OS_LOGIC1_OBJ1].value;
	OSRegister[OS_LOGIC1_Result].addr = &OSRegister[OS_LOGIC1_Result].value;
	OSRegister[OS_LOGIC2_CMD].addr = &OSRegister[OS_LOGIC2_CMD].value;
	OSRegister[OS_LOGIC2_OBJ0].addr = &OSRegister[OS_LOGIC2_OBJ0].value;
	OSRegister[OS_LOGIC2_OBJ1].addr = &OSRegister[OS_LOGIC2_OBJ1].value;
	OSRegister[OS_LOGIC2_Result].addr = &OSRegister[OS_LOGIC2_Result].value;
	OSRegister[OS_LOGIC3_CMD].addr = &OSRegister[OS_LOGIC3_CMD].value;
	OSRegister[OS_LOGIC3_OBJ0].addr = &OSRegister[OS_LOGIC3_OBJ0].value;
	OSRegister[OS_LOGIC3_OBJ1].addr = &OSRegister[OS_LOGIC3_OBJ1].value;
	OSRegister[OS_LOGIC3_Result].addr = &OSRegister[OS_LOGIC3_Result].value;
	OSRegister[OS_LOGIC4_CMD].addr = &OSRegister[OS_LOGIC4_CMD].value;
	OSRegister[OS_LOGIC4_OBJ0].addr = &OSRegister[OS_LOGIC4_OBJ0].value;
	OSRegister[OS_LOGIC4_OBJ1].addr = &OSRegister[OS_LOGIC4_OBJ1].value;
	OSRegister[OS_LOGIC4_Result].addr = &OSRegister[OS_LOGIC4_Result].value;
	OSRegister[OS_LOGIC5_CMD].addr = &OSRegister[OS_LOGIC5_CMD].value;
	OSRegister[OS_LOGIC5_OBJ0].addr = &OSRegister[OS_LOGIC5_OBJ0].value;
	OSRegister[OS_LOGIC5_OBJ1].addr = &OSRegister[OS_LOGIC5_OBJ1].value;
	OSRegister[OS_LOGIC5_Result].addr = &OSRegister[OS_LOGIC5_Result].value;
	OSRegister[OS_LOGIC6_CMD].addr = &OSRegister[OS_LOGIC6_CMD].value;
	OSRegister[OS_LOGIC6_OBJ0].addr = &OSRegister[OS_LOGIC6_OBJ0].value;
	OSRegister[OS_LOGIC6_OBJ1].addr = &OSRegister[OS_LOGIC6_OBJ1].value;
	OSRegister[OS_LOGIC6_Result].addr = &OSRegister[OS_LOGIC6_Result].value;
	OSRegister[OS_LOGIC7_CMD].addr = &OSRegister[OS_LOGIC7_CMD].value;
	OSRegister[OS_LOGIC7_OBJ0].addr = &OSRegister[OS_LOGIC7_OBJ0].value;
	OSRegister[OS_LOGIC7_OBJ1].addr = &OSRegister[OS_LOGIC7_OBJ1].value;
	OSRegister[OS_LOGIC7_Result].addr = &OSRegister[OS_LOGIC7_Result].value;
	OSRegister[OS_LOGIC8_CMD].addr = &OSRegister[OS_LOGIC8_CMD].value;
	OSRegister[OS_LOGIC8_OBJ0].addr = &OSRegister[OS_LOGIC8_OBJ0].value;
	OSRegister[OS_LOGIC8_OBJ1].addr = &OSRegister[OS_LOGIC8_OBJ1].value;
	OSRegister[OS_LOGIC8_Result].addr = &OSRegister[OS_LOGIC8_Result].value;
	OSRegister[OS_LOGIC9_CMD].addr = &OSRegister[OS_LOGIC9_CMD].value;
	OSRegister[OS_LOGIC9_OBJ0].addr = &OSRegister[OS_LOGIC9_OBJ0].value;
	OSRegister[OS_LOGIC9_OBJ1].addr = &OSRegister[OS_LOGIC9_OBJ1].value;
	OSRegister[OS_LOGIC9_Result].addr = &OSRegister[OS_LOGIC9_Result].value;
	OSRegister[OS_LOGIC10_CMD].addr = &OSRegister[OS_LOGIC10_CMD].value;
	OSRegister[OS_LOGIC10_OBJ0].addr = &OSRegister[OS_LOGIC10_OBJ0].value;
	OSRegister[OS_LOGIC10_OBJ1].addr = &OSRegister[OS_LOGIC10_OBJ1].value;
	OSRegister[OS_LOGIC10_Result].addr = &OSRegister[OS_LOGIC10_Result].value;
	OSRegister[OS_LOGIC11_CMD].addr = &OSRegister[OS_LOGIC11_CMD].value;
	OSRegister[OS_LOGIC11_OBJ0].addr = &OSRegister[OS_LOGIC11_OBJ0].value;
	OSRegister[OS_LOGIC11_OBJ1].addr = &OSRegister[OS_LOGIC11_OBJ1].value;
	OSRegister[OS_LOGIC11_Result].addr = &OSRegister[OS_LOGIC11_Result].value;
	OSRegister[OS_LOGIC12_CMD].addr = &OSRegister[OS_LOGIC12_CMD].value;
	OSRegister[OS_LOGIC12_OBJ0].addr = &OSRegister[OS_LOGIC12_OBJ0].value;
	OSRegister[OS_LOGIC12_OBJ1].addr = &OSRegister[OS_LOGIC12_OBJ1].value;
	OSRegister[OS_LOGIC12_Result].addr = &OSRegister[OS_LOGIC12_Result].value;
	OSRegister[OS_LOGIC13_CMD].addr = &OSRegister[OS_LOGIC13_CMD].value;
	OSRegister[OS_LOGIC13_OBJ0].addr = &OSRegister[OS_LOGIC13_OBJ0].value;
	OSRegister[OS_LOGIC13_OBJ1].addr = &OSRegister[OS_LOGIC13_OBJ1].value;
	OSRegister[OS_LOGIC13_Result].addr = &OSRegister[OS_LOGIC13_Result].value;
	OSRegister[OS_LOGIC14_CMD].addr = &OSRegister[OS_LOGIC14_CMD].value;
	OSRegister[OS_LOGIC14_OBJ0].addr = &OSRegister[OS_LOGIC14_OBJ0].value;
	OSRegister[OS_LOGIC14_OBJ1].addr = &OSRegister[OS_LOGIC14_OBJ1].value;
	OSRegister[OS_LOGIC14_Result].addr = &OSRegister[OS_LOGIC14_Result].value;
	OSRegister[OS_LOGIC15_CMD].addr = &OSRegister[OS_LOGIC15_CMD].value;
	OSRegister[OS_LOGIC15_OBJ0].addr = &OSRegister[OS_LOGIC15_OBJ0].value;
	OSRegister[OS_LOGIC15_OBJ1].addr = &OSRegister[OS_LOGIC15_OBJ1].value;
	OSRegister[OS_LOGIC15_Result].addr = &OSRegister[OS_LOGIC15_Result].value;
	OSRegister[OS_LOGIC16_CMD].addr = &OSRegister[OS_LOGIC16_CMD].value;
	OSRegister[OS_LOGIC16_OBJ0].addr = &OSRegister[OS_LOGIC16_OBJ0].value;
	OSRegister[OS_LOGIC16_OBJ1].addr = &OSRegister[OS_LOGIC16_OBJ1].value;
	OSRegister[OS_LOGIC16_Result].addr = &OSRegister[OS_LOGIC16_Result].value;
	OSRegister[OS_LOGIC17_CMD].addr = &OSRegister[OS_LOGIC17_CMD].value;
	OSRegister[OS_LOGIC17_OBJ0].addr = &OSRegister[OS_LOGIC17_OBJ0].value;
	OSRegister[OS_LOGIC17_OBJ1].addr = &OSRegister[OS_LOGIC17_OBJ1].value;
	OSRegister[OS_LOGIC17_Result].addr = &OSRegister[OS_LOGIC17_Result].value;
	OSRegister[OS_LOGIC18_CMD].addr = &OSRegister[OS_LOGIC18_CMD].value;
	OSRegister[OS_LOGIC18_OBJ0].addr = &OSRegister[OS_LOGIC18_OBJ0].value;
	OSRegister[OS_LOGIC18_OBJ1].addr = &OSRegister[OS_LOGIC18_OBJ1].value;
	OSRegister[OS_LOGIC18_Result].addr = &OSRegister[OS_LOGIC18_Result].value;
	OSRegister[OS_LOGIC19_CMD].addr = &OSRegister[OS_LOGIC19_CMD].value;
	OSRegister[OS_LOGIC19_OBJ0].addr = &OSRegister[OS_LOGIC19_OBJ0].value;
	OSRegister[OS_LOGIC19_OBJ1].addr = &OSRegister[OS_LOGIC19_OBJ1].value;
	OSRegister[OS_LOGIC19_Result].addr = &OSRegister[OS_LOGIC19_Result].value;
	OSRegister[OS_LOGIC20_CMD].addr = &OSRegister[OS_LOGIC20_CMD].value;
	OSRegister[OS_LOGIC20_OBJ0].addr = &OSRegister[OS_LOGIC20_OBJ0].value;
	OSRegister[OS_LOGIC20_OBJ1].addr = &OSRegister[OS_LOGIC20_OBJ1].value;
	OSRegister[OS_LOGIC20_Result].addr = &OSRegister[OS_LOGIC20_Result].value;
	OSRegister[OS_LOGIC_IN1].addr = &wt[LOGIC_IN1].setValue;
	OSRegister[OS_LOGIC_IN2].addr = &wt[LOGIC_IN2].setValue;
	OSRegister[OS_LOGIC_OUT1].addr = &wt[LOGIC_OUT1].setValue;
	OSRegister[OS_LOGIC_OUT2].addr = &wt[LOGIC_OUT2].setValue;
	OSRegister[OS_LOGIC_Buffer0].addr = &OSRegister[OS_LOGIC_Buffer0].value;
	OSRegister[OS_LOGIC_Buffer1].addr = &OSRegister[OS_LOGIC_Buffer1].value;
	OSRegister[OS_LOGIC_Buffer2].addr = &OSRegister[OS_LOGIC_Buffer2].value;
	OSRegister[OS_LOGIC_Buffer3].addr = &OSRegister[OS_LOGIC_Buffer3].value;
	OSRegister[OS_LOGIC_Buffer4].addr = &OSRegister[OS_LOGIC_Buffer4].value;
	OSRegister[OS_LOGIC_Buffer5].addr = &OSRegister[OS_LOGIC_Buffer5].value;
	OSRegister[OS_LOGIC_Buffer6].addr = &OSRegister[OS_LOGIC_Buffer6].value;
	OSRegister[OS_LOGIC_Buffer7].addr = &OSRegister[OS_LOGIC_Buffer7].value;
	OSRegister[OS_LOGIC_Buffer8].addr = &OSRegister[OS_LOGIC_Buffer8].value;
	OSRegister[OS_LOGIC_Buffer9].addr = &OSRegister[OS_LOGIC_Buffer9].value;
	OSRegister[OS_LOGIC_Buffer10].addr = &OSRegister[OS_LOGIC_Buffer10].value;
	OSRegister[OS_LOGIC_Buffer11].addr = &OSRegister[OS_LOGIC_Buffer11].value;
	OSRegister[OS_LOGIC_Buffer12].addr = &OSRegister[OS_LOGIC_Buffer12].value;
	OSRegister[OS_LOGIC_Buffer13].addr = &OSRegister[OS_LOGIC_Buffer13].value;
	OSRegister[OS_LOGIC_Buffer14].addr = &OSRegister[OS_LOGIC_Buffer14].value;
	OSRegister[OS_LOGIC_Buffer15].addr = &OSRegister[OS_LOGIC_Buffer15].value;
	OSRegister[OS_Remap_0].addr = OSRegister[OS_Current_MAX].addr;
	OSRegister[OS_Remap_1].addr = OSRegister[OS_IL1].addr;
	OSRegister[OS_Remap_2].addr = OSRegister[OS_IL2].addr;
	OSRegister[OS_Remap_3].addr = OSRegister[OS_IL3].addr;
	OSRegister[OS_Remap_4].addr = OSRegister[OS_Voltage_MIN].addr;
	OSRegister[OS_Remap_5].addr = OSRegister[OS_Voltage_R].addr;
	OSRegister[OS_Remap_6].addr = OSRegister[OS_Voltage_S].addr;
	OSRegister[OS_Remap_7].addr = OSRegister[OS_Voltage_T].addr;
	OSRegister[OS_Remap_8].addr = OSRegister[OS_HDC_TEMP].addr;
	OSRegister[OS_Remap_9].addr = OSRegister[OS_HDC_Humidity].addr;
	OSRegister[OS_Remap_10].addr = OSRegister[OS_POWER_ACT].addr;
	OSRegister[OS_Remap_11].addr = &OSRegister[OS_Remap_11].value;
	OSRegister[OS_Remap_12].addr = &OSRegister[OS_Remap_12].value;
	OSRegister[OS_Remap_13].addr = &OSRegister[OS_Remap_13].value;
	OSRegister[OS_Remap_14].addr = OSRegister[OS_POWER_F].addr;
	OSRegister[OS_Remap_15].addr = &OSRegister[OS_Remap_15].value;
	OSRegister[OS_Remap_16].addr = OSRegister[OS_MTR_LIFE_Days].addr;
	OSRegister[OS_Remap_17].addr = OSRegister[OS_MTR_LIFE_Hrs].addr;
	OSRegister[OS_Remap_18].addr = OSRegister[OS_MTR_CNT_Starts].addr;
	OSRegister[OS_Remap_19].addr = OSRegister[OS_Current_exZI].addr;
	OSRegister[OS_Remap_20].addr = OSRegister[OS_PT100].addr;
	OSRegister[OS_Remap_21].addr = OSRegister[OS_AI0].addr;
	OSRegister[OS_Remap_22].addr = OSRegister[OS_AI1].addr;
	OSRegister[OS_Remap_23].addr = OSRegister[OS_EVT1_TYPE].addr;
	OSRegister[OS_Remap_24].addr = OSRegister[OS_EVT1_IL1].addr;
	OSRegister[OS_Remap_25].addr = OSRegister[OS_EVT1_IL2].addr;
	OSRegister[OS_Remap_26].addr = OSRegister[OS_EVT1_IL3].addr;
	OSRegister[OS_Remap_27].addr = OSRegister[OS_STATUS_PLI].addr;
	OSRegister[OS_Remap_28].addr = OSRegister[OS_STATUS_PLV].addr;
	OSRegister[OS_Remap_29].addr = OSRegister[OS_LOGIC_IN1].addr;
	OSRegister[OS_Remap_30].addr = OSRegister[OS_LOGIC_IN2].addr;
	OSRegister[OS_Remap_31].addr = OSRegister[OS_Active_KWH].addr;
	OSRegister[OS_Remap_32].addr = OSRegister[OS_Reactive_KWH].addr;
	OSRegister[OS_Remap_33].addr = OSRegister[OS_Relay_Status].addr;
	OSRegister[OS_Remap_34].addr = OSRegister[OS_MOTOR_STATUS].addr;
	OSRegister[OS_Remap_35].addr = OSRegister[OS_Freq].addr;
	OSRegister[OS_Remap_36].addr = OSRegister[OS_CurrentUB].addr;
	OSRegister[OS_Remap_37].addr = OSRegister[OS_Voltage_UB].addr;
	OSRegister[OS_Remap_38].addr = OSRegister[OS_MTR_LIFE_Min].addr;
	OSRegister[OS_Remap_61].addr = OSRegister[OS_Harmonic_I1].addr;
	OSRegister[OS_Remap_62].addr = OSRegister[OS_Harmonic_I2].addr;
	OSRegister[OS_Remap_63].addr = OSRegister[OS_Harmonic_I3].addr;
	OSRegister[OS_Remap_64].addr = OSRegister[OS_Harmonic_I4].addr;
	OSRegister[OS_Remap_65].addr = OSRegister[OS_Harmonic_I5].addr;
	OSRegister[OS_Remap_66].addr = OSRegister[OS_Harmonic_I6].addr;
	OSRegister[OS_Remap_67].addr = OSRegister[OS_Harmonic_I7].addr;
	OSRegister[OS_Remap_68].addr = OSRegister[OS_Harmonic_I8].addr;
	OSRegister[OS_Remap_69].addr = OSRegister[OS_Harmonic_I9].addr;
	OSRegister[OS_Remap_70].addr = OSRegister[OS_Harmonic_I10].addr;
	OSRegister[OS_Remap_71].addr = OSRegister[OS_Harmonic_I11].addr;
	OSRegister[OS_Remap_72].addr = OSRegister[OS_Harmonic_I13].addr;
	OSRegister[OS_Remap_73].addr = OSRegister[OS_Harmonic_I15].addr;
	OSRegister[OS_Remap_74].addr = OSRegister[OS_Harmonic_I17].addr;
	OSRegister[OS_Remap_75].addr = OSRegister[OS_Harmonic_I19].addr;
	OSRegister[OS_Remap_76].addr = OSRegister[OS_Harmonic_I21].addr;
	OSRegister[OS_Remap_77].addr = OSRegister[OS_Harmonic_I23].addr;
	OSRegister[OS_Remap_78].addr = OSRegister[OS_Harmonic_I25].addr;
	OSRegister[OS_Remap_79].addr = OSRegister[OS_Harmonic_I27].addr;
	OSRegister[OS_Remap_80].addr = OSRegister[OS_Harmonic_I29].addr;
	OSRegister[OS_Remap_81].addr = OSRegister[OS_Harmonic_V1].addr;
	OSRegister[OS_Remap_82].addr = OSRegister[OS_Harmonic_V2].addr;
	OSRegister[OS_Remap_83].addr = OSRegister[OS_Harmonic_V3].addr;
	OSRegister[OS_Remap_84].addr = OSRegister[OS_Harmonic_V4].addr;
	OSRegister[OS_Remap_85].addr = OSRegister[OS_Harmonic_V5].addr;
	OSRegister[OS_Remap_86].addr = OSRegister[OS_Harmonic_V6].addr;
	OSRegister[OS_Remap_87].addr = OSRegister[OS_Harmonic_V7].addr;
	OSRegister[OS_Remap_88].addr = OSRegister[OS_Harmonic_V8].addr;
	OSRegister[OS_Remap_89].addr = OSRegister[OS_Harmonic_V9].addr;
	OSRegister[OS_Remap_90].addr = OSRegister[OS_Harmonic_V10].addr;
	OSRegister[OS_Remap_91].addr = OSRegister[OS_Harmonic_V11].addr;
	OSRegister[OS_Remap_92].addr = OSRegister[OS_Harmonic_V13].addr;
	OSRegister[OS_Remap_93].addr = OSRegister[OS_Harmonic_V15].addr;
	OSRegister[OS_Remap_94].addr = OSRegister[OS_Harmonic_V17].addr;
	OSRegister[OS_Remap_95].addr = OSRegister[OS_Harmonic_V19].addr;
	OSRegister[OS_Remap_96].addr = OSRegister[OS_Harmonic_V21].addr;
	OSRegister[OS_Remap_97].addr = OSRegister[OS_Harmonic_V23].addr;
	OSRegister[OS_Remap_98].addr = OSRegister[OS_Harmonic_V25].addr;
	OSRegister[OS_Remap_99].addr = OSRegister[OS_Harmonic_V27].addr;
	OSRegister[OS_Remap_100].addr = OSRegister[OS_Harmonic_V29].addr;
	OSRegister[OS_Remap_101].addr = OSRegister[OS_Harmonic_Z1].addr;
	OSRegister[OS_Remap_102].addr = OSRegister[OS_Harmonic_Z2].addr;
	OSRegister[OS_Remap_103].addr = OSRegister[OS_Harmonic_Z3].addr;
	OSRegister[OS_Remap_104].addr = OSRegister[OS_Harmonic_Z4].addr;
	OSRegister[OS_Remap_105].addr = OSRegister[OS_Harmonic_Z5].addr;
	OSRegister[OS_Remap_106].addr = OSRegister[OS_Harmonic_Z6].addr;
	OSRegister[OS_Remap_107].addr = OSRegister[OS_Harmonic_Z7].addr;
	OSRegister[OS_Remap_108].addr = OSRegister[OS_Harmonic_Z8].addr;
	OSRegister[OS_Remap_109].addr = OSRegister[OS_Harmonic_Z9].addr;
	OSRegister[OS_Remap_110].addr = OSRegister[OS_Harmonic_Z10].addr;
	OSRegister[OS_Remap_111].addr = OSRegister[OS_Harmonic_Z11].addr;
	OSRegister[OS_Remap_112].addr = OSRegister[OS_Harmonic_Z13].addr;
	OSRegister[OS_Remap_113].addr = OSRegister[OS_Harmonic_Z15].addr;
	OSRegister[OS_Remap_114].addr = OSRegister[OS_Harmonic_Z17].addr;
	OSRegister[OS_Remap_115].addr = OSRegister[OS_Harmonic_Z19].addr;
	OSRegister[OS_Remap_116].addr = OSRegister[OS_Harmonic_Z21].addr;
	OSRegister[OS_Remap_117].addr = OSRegister[OS_Harmonic_Z23].addr;
	OSRegister[OS_Remap_118].addr = OSRegister[OS_Harmonic_Z25].addr;
	OSRegister[OS_Remap_119].addr = OSRegister[OS_Harmonic_Z27].addr;
	OSRegister[OS_Remap_120].addr = OSRegister[OS_Harmonic_Z29].addr;



	OSRegister[OS_CTRatio_Value].addr = &OSRegister[OS_CTRatio_Value].value;



	OSRegister[OS_SETRTC_YY].addr = &OSRegister[OS_SETRTC_YY].value;
	OSRegister[OS_SETRTC_MM].addr = &OSRegister[OS_SETRTC_MM].value;
	OSRegister[OS_SETRTC_DD].addr = &OSRegister[OS_SETRTC_DD].value;
	OSRegister[OS_SETRTC_HH].addr = &OSRegister[OS_SETRTC_HH].value;
	OSRegister[OS_SETRTC_M].addr = &OSRegister[OS_SETRTC_M].value;
	OSRegister[OS_SETRTC_SS].addr = &OSRegister[OS_SETRTC_SS].value;
	OSRegister[OS_SET_RTC].addr = &OSRegister[OS_SET_RTC].value;
	OSRegister[OS_SERIALNUM0].addr = &OSRegister[OS_SERIALNUM0].value;
	OSRegister[OS_SERIALNUM1].addr = &OSRegister[OS_SERIALNUM1].value;
	OSRegister[OS_SERIALNUM2].addr = &OSRegister[OS_SERIALNUM2].value;
	OSRegister[OS_SERIALNUM3].addr = &OSRegister[OS_SERIALNUM3].value;
	OSRegister[OS_SERIALNUM4].addr = &OSRegister[OS_SERIALNUM4].value;
	OSRegister[OS_SERIALNUM5].addr = &OSRegister[OS_SERIALNUM5].value;
	OSRegister[OS_QSPI_Write].addr = &OSRegister[OS_QSPI_Write].value;


	OSRegister[OS_Watchdog].addr = &OSRegister[OS_Watchdog].value;
	OSRegister[OS_Remote_FRESET].addr = &OSRegister[OS_Remote_FRESET].value;
	OSRegister[OS_Remote_Restart].addr = &OSRegister[OS_Remote_Restart].value;
	OSRegister[OS_Remote_Restore].addr = &OSRegister[OS_Remote_Restore].value;
	OSRegister[OS_Verification].addr = &OSRegister[OS_Verification].value;
	OSRegister[OS_IAP_Reset].addr = &OSRegister[OS_IAP_Reset].value;
	OSRegister[OS_Command].addr = &OSRegister[OS_Command].value;
	OSRegister[OS_Defult_Save].addr = &OSRegister[OS_Defult_Save].value;
	OSRegister[OS_Kwh_Update].addr = &OSRegister[OS_Kwh_Update].value;
	OSRegister[OS_rKwh_Update].addr = &OSRegister[OS_rKwh_Update].value;


	OSRegister[OS_LowData_READ].addr = &OSRegister[OS_LowData_READ].value;
	OSRegister[OS_LowData_SELECT].addr = &OSRegister[OS_LowData_SELECT].value;



	OSRegister[OS_PT_OnOff].addr = &wt[PT_OnOff].setValue;
	OSRegister[OS_PT_2nd_Numer].addr = &wt[PT_2nd_Numer].setValue;
	OSRegister[OS_PT_2nd_Denom].addr = &wt[PT_2nd_Denom].setValue;

	OSRegister[2000].addr = &OSRegister[2000].value;
	for(uint16_t i = 0 ; i < RMS_LOW_CNT * 2 ; i++)
	{
		OSRegister[RMS_LOW_ADDR + i].readLv = Admin;
		OSRegister[RMS_LOW_ADDR + i].writeLv = Super;
		OSRegister[RMS_LOW_ADDR + i].addr = &OSRegister[RMS_LOW_ADDR + i].value;

	}



}
