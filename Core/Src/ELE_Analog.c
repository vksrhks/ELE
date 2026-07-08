/*
 * ELE_analog.c
 *
 *  Created on: Apr 27, 2020
 *      Author: 024KHS
 *
 *  revision: v1.1 18 AUG 2020 by KKH
 *  PT100 Init and Cal algorithm modified
 *
 *  revision: v1.1a 18 AUG 2020 by KKH
 *  HDC Functioni modified
 *
 *  revision: v1.1b 17 SEP 2020 by KKH
 *  HDC Functioni modified
 *
 *  revision: v1.1c 6 OCT 2020 Optimized and debugged by KKH
 *  Renewed, need to add phase shift and ADS value, OCal & GCal optional
 * 
 *  revision: v1.2a 19 OCT 2020 Optimized by KKH, Debugged by SH Jung 
 *  Phase shift added, Power calibrated, Const merged 
 *  Need to add OCal & GCal optional
 *
 */
#include <ELE_Analog.h>
#include <stdio.h>


TIM_HandleTypeDef *htimADS = &htim8;//connect handler to pointer
SPI_HandleTypeDef *hspix = &hspi2; //connect handler to pointer

TIM_HandleTypeDef *htimADC = &htim2;//connect handler to pointer
ADC_HandleTypeDef *hadcx = &hadc2;//connect handler to pointer
ADC_HandleTypeDef *hadcRef = &hadc1;//connect handler to pointer

DAC_HandleTypeDef *hdacx = &hdac;//connect handler to pointer
I2C_HandleTypeDef *hi2cx = &hi2c1; // connect spi handler to hspi
ADS_HarmonicsTypeDef adsH[3];
ADS_FundamentalFreqTypeDef adsF;
ADS_ChTypeDef adsCh[8];

ADS_PowerTypeDef adsP;

ANA_ADC_TypeDef adcCh[8];

// [수정 12.1] 공장 초기 SPI TX 버퍼 패턴을 상수로 보관 (Idle 기준 원본)
static const uint8_t ads_idle_tx_buf[48] = {
	0, 0, 0, 0,
	0x0C, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x80, 0x00, 0, 0, 0x00, 0x00, 0, 0, //Register 04h to 07h
	0x0C, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x80, 0x00, 0, 0, 0x00, 0x00, 0, 0,
	0x0C, 0x00, 0, 0}; //Register 08h to 0Ch

uint8_t smpIndex;   // sampling index 0 to 255 //init ADS_DET_CNT - 1
uint8_t rmsIndex;  // accumulated RMS index 0 to MOVING_AVG_NBR // init ADS_MOVING_AVG_NBR - 1
static uint8_t indexFor30Smp = 0;
static uint8_t every30SmpIndex = 0;
static uint8_t everyPeriodIndex = 0;
static uint16_t periodIndex = 0;
static uint8_t hsRmsIndex = 0; // ADS_HS_MOVING_AVG_NBR - 1

int16_t phaseDir[2];

//uint8_t spiTxBuffer[40] = {0, };
uint8_t spiTxBuffer[48] = {
	1, 1, 0, 0,
	0x0C, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x80, 0x00, 0, 0, 0x00, 0x00, 0, 0, //Register 04h to 07h
	0x0C, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x00, 0x00, 0, 0, 0x80, 0x00, 0, 0, 0x00, 0x00, 0, 0,
	0x0C, 0x00, 0, 0}; //Register 08h to 0Ch
uint8_t spiRxBuffer[48];

uint16_t adcRxBuffer[2][3] = {0,};

uint8_t calculateCase = 0x00;
uint8_t flgHSampling;
uint16_t testTemp[64] = {0,};
//                                      22.43662077	175.3947806	-107.0590803
//#define PT100_A			       	 	15.2293562F 142.768399F -107.992589F

uint8_t harmonicAdd = 0;
extern float PT100_A;
extern float PT100_B;
extern float PT100_C;


extern Main_Register OSRegister[20000];
void ANA_INIT()
{
	//Parameters Preset
	for(uint8_t i = T; i <= R; i++)
	{
		adsCh[i].Unit = 100; // A Not x100;		
		adsCh[i].CutOffMin = (int16_t)(0.05F * adsCh[i].Unit); // A * Unit
		adsCh[i].CutOffMax = (int16_t)(300.0F * adsCh[i].Unit); // A * Unit

		adsCh[i].GainThr = (int16_t)(6.0F * adsCh[i].Unit); // A * Unit
		adsCh[i].GainIndex = ADS_GAIN_4;
		adsCh[i].Gain = ADS_GAIN_1;
	}

	for(uint8_t v = L31; v <= L12; v++)
	{
		adsCh[v].Unit = 1; // V x100;		
		adsCh[v].CutOffMin = (int16_t)(40.0F * adsCh[v].Unit); // V * Unit
		adsCh[v].CutOffMax = (int16_t)(30000.0F * adsCh[v].Unit); // V * Unit

		adsCh[v].GainThr = (int16_t)(30000.0F * adsCh[v].Unit); // V * Unit
		adsCh[v].GainIndex = ADS_GAIN_1;
		adsCh[v].Gain = ADS_GAIN_1;
	}

	for(uint8_t z = inZ; z <= exZ; z = z + 4)
	{
		adsCh[z].Unit = 1000; // mA x100;
		adsCh[z].CutOffMin = (int16_t)(0.002F * adsCh[z].Unit); // A * Unit
		adsCh[z].CutOffMax = (int16_t)(30.0F * adsCh[z].Unit); //A * Unit

		adsCh[z].GainThr = (int16_t)(0.1F * adsCh[z].Unit); //A * Unit
		adsCh[z].GainIndex = ADS_GAIN_16;
		adsCh[z].Gain = adsCh[z].GainIndex; // [수정 10.1] 초기 소프트웨어 이득을 하드웨어(GAIN_16)와 일치시킴
	}

	for(uint8_t ch = 0; ch < 8; ch++)
	{
		adsCh[ch].Gain = adsCh[ch].GainIndex;
		Assert_Slope(&adsCh[ch].Slope);
		Assert_Slope(&adcCh[ch].Slope);
	}

	for(uint8_t phs = 0; phs < 3; phs++)
	{
		Assert_Slope(&adsP.DSlope[phs]);
	}

	ADS_HA_Ch_Update();

	ANA_ADS_INIT();
	ANA_ADC_INIT();

//	return HAL_OK;
}

// [수정 5.5] 측정 데이터만 부분 소거 (상수/설정값 보존)
void ANA_DataReset(void)
{
	for(int i=0; i<8; i++) {
		adsCh[i].Raw = 0;
		adsCh[i].SqSum = 0;
		for(int j=0; j<6; j++) adsCh[i].RMS[j] = 0;
		adsCh[i].HalfRMS[0] = 0;
		adsCh[i].HalfRMS[1] = 0;
		adsCh[i].Max = 0;
		adsCh[i].Min = 0;
	}
	smpIndex = 0;
	rmsIndex = 0;
}

uint8_t ads_reset_busy = 0; // ADS 초기화 중 로직 방해 금지용 플래그

void ANA_ADS_INIT(void)
{
	HAL_TIM_Base_Stop_IT(htimADS); // TIM8 인터럽트 중지 (데이터 유입 차단)
	HAL_SPI_DMAStop(hspix);        // SPI DMA 중지

	// [수정 5.5] SPI 하드웨어 레지스터 강제 리셋 및 상태 정화
	__HAL_SPI_DISABLE(hspix);
	CLEAR_BIT(hspix->Instance->CR1, SPI_CR1_SPE);
	HAL_Delay(10);
	SET_BIT(hspix->Instance->CR1, SPI_CR1_SPE);
	__HAL_SPI_ENABLE(hspix);

	__HAL_SPI_CLEAR_OVRFLAG(hspix);
	hspix->State = HAL_SPI_STATE_READY;
	hspix->ErrorCode = HAL_SPI_ERROR_NONE;

	// 초기화 전 데이터 완전 소거
	ANA_DataReset(); 

	ads_reset_busy = 1; // 초기화 시작

	ADS_MCLK_Update();

	HAL_TIM_PWM_Start(htimADS, TIM_CHANNEL_4);
	HAL_TIM_Base_Start(htimADS);

	HAL_Delay(100); // 클럭 안정화 시간 대폭 확대

	HAL_GPIO_WritePin(ADS_NRST_GPIO_Port, ADS_NRST_Pin, GPIO_PIN_SET);
	HAL_Delay(20);
	HAL_GPIO_WritePin(ADS_NRST_GPIO_Port, ADS_NRST_Pin, GPIO_PIN_RESET);
	HAL_Delay(50); // 리셋 펄스 유지 시간 확대
	HAL_GPIO_WritePin(ADS_NRST_GPIO_Port, ADS_NRST_Pin, GPIO_PIN_SET);
	HAL_Delay(100); // 칩 내부 초기화 대기 시간 확대

	HAL_TIM_Base_Stop(htimADS);

	//	ADS_SendCommand(ADS_OPCODE_RESET, 4);

//	HAL_Delay(200);
//	   uint16_t testTemp[64] = {0,};
//	   //ADS_SendCommand(ADS_OPCODE_NULL,&testTemp[4], 3);
//
//	   for(uint8_t i = 0; i < 64 ; i ++)
//	   {
//		   ADS_ReadSingleRegister(0x00 + i, &testTemp[i], 3);
//	   }


	HAL_Delay(1);

	ADS_WriteSingleRegister(ADS_CLOCK_ADDRESS,
	((ADS_CLOCK_DEFAULT & ~ADS_CLOCK_OSR_MASK) | ADS_CLOCK_OSR_256), 3);

	ADS_WriteSingleRegister(ADS_CLOCK_ADDRESS,
	ADS_CLOCK_CH7_EN_DISABLED | ADS_CLOCK_CH6_EN_DISABLED | ADS_CLOCK_CH5_EN_DISABLED | ADS_CLOCK_CH4_EN_DISABLED
	| ADS_CLOCK_CH3_EN_DISABLED | ADS_CLOCK_CH2_EN_DISABLED | ADS_CLOCK_CH1_EN_DISABLED | ADS_CLOCK_CH0_EN_DISABLED
	| ADS_CLOCK_OSR_256 | ADS_CLOCK_PWR_HR, 3);
//	ADS_ReadSingleRegister(ADS_CLOCK_ADDRESS, &testTemp[0], 4);

	ADS_WriteSingleRegister(ADS_MODE_ADDRESS,
	ADS_MODE_RESET_NO_RESET | ADS_MODE_WLENGTH_24BIT | ADS_MODE_DRDY_FMT_NEG_PULSE_FIXED_WIDTH | ADS_MODE_TIMEOUT_ENABLED, 3);
//	 ADS_ReadSingleRegister(ADS_MODE_ADDRESS, &testTemp[1], 4);

	ADS_WriteSingleRegister(ADS_GAIN1_ADDRESS,
	ADS_GAIN1_PGAGAIN3_4 | ADS_GAIN1_PGAGAIN2_4 | ADS_GAIN1_PGAGAIN1_4 | ADS_GAIN1_PGAGAIN0_16, 3);

	ADS_WriteSingleRegister(ADS_GAIN2_ADDRESS,
	ADS_GAIN2_PGAGAIN7_1 | ADS_GAIN2_PGAGAIN6_1 | ADS_GAIN2_PGAGAIN5_1 | ADS_GAIN2_PGAGAIN4_16, 3);

	ADS_WriteSingleRegister(ADS_THRSHLD_LSB_ADDRESS,
	ADS_THRSHLD_LSB_DCBLOCK_622m, 3);

	ADS_WriteSingleRegister(ADS_MODE_ADDRESS,
	ADS_MODE_WLENGTH_32BIT_MSB_SIGN_EXT | ADS_MODE_DRDY_FMT_NEG_PULSE_FIXED_WIDTH | ADS_MODE_TIMEOUT_ENABLED, 3);

	// Voltages phase shift
//	ADS_WriteSingleRegister(ADS_CH7_CFG_ADDRESS,
//	0x0030 << 6, 4); //0.7 degree phase shifted
//	ADS_WriteSingleRegister(ADS_CH6_CFG_ADDRESS,
//	0x0030 << 6, 4); //0.7 degree phase shifted
//	ADS_WriteSingleRegister(ADS_CH5_CFG_ADDRESS,
//	0x0030 << 6, 4); //0.7 degree phase shifted

	ADS_WriteSingleRegister(ADS_CLOCK_ADDRESS,
	ADS_CLOCK_CH7_EN_ENABLED | ADS_CLOCK_CH6_EN_ENABLED | ADS_CLOCK_CH5_EN_ENABLED | ADS_CLOCK_CH4_EN_ENABLED
	| ADS_CLOCK_CH3_EN_ENABLED | ADS_CLOCK_CH2_EN_ENABLED | ADS_CLOCK_CH1_EN_ENABLED | ADS_CLOCK_CH0_EN_ENABLED
	| ADS_CLOCK_OSR_256 | ADS_CLOCK_PWR_HR, 4);

//	HAL_Delay(1);
//
//	   for(uint8_t i = 0; i < 64 ; i ++)
//	   {
//		   ADS_ReadSingleRegister(0x00 + i, &testTemp[i], 4);
//	   }

	HAL_SPI_TransmitReceive(hspix, spiTxBuffer, spiRxBuffer, 40, 10);
	HAL_Delay(1);

	HAL_SPI_TransmitReceive(hspix, spiTxBuffer, spiRxBuffer, 40, 10);
	HAL_Delay(1);

//	ADS_HA_Ch_Update();

	HAL_TIM_Base_Start_IT(htimADS);

	ads_reset_busy = 0; // 초기화 완료
}
void ANA_ADS_Restart()
{

	ANA_ADC_Stop();
	ANA_ADS_Stop();
//	HAL_SPI_DMAStop(hspix);
//	HAL_SPI_DeInit(hspix);
//	HAL_SPI_Init(hspix);


	smpIndex  = 0;

	rmsIndex  = 0;
	hsRmsIndex = 0;
	indexFor30Smp = 0;
	every30SmpIndex = 0;
	everyPeriodIndex = 0;
	periodIndex = 0;
	//__HAL_SPI_ENABLE(hspix);

	ADS_SendCommand(ADS_OPCODE_RESET,testTemp, 4);
//	ANA_ADS_INIT();
//	ANA_ADC_INIT();

//	ANA_INIT();
}

void ANA_ADS_Restart2()
{
	ANA_ADS_INIT();
	ANA_ADC_INIT();
}
void ANA_ADS_Stop()
{
	HAL_TIM_Base_Stop_IT(htimADS);
	HAL_TIM_PWM_Stop(htimADS, TIM_CHANNEL_4);

	__HAL_SPI_DISABLE(hspix);
}

HAL_StatusTypeDef ANA_ADS_SPI_DMA_Start(void)
{
	HAL_StatusTypeDef spiStatus = HAL_ERROR;

	spiStatus = HAL_SPI_TransmitReceive_DMA(hspix, spiTxBuffer, spiRxBuffer, 40);

	return spiStatus;
}

HAL_StatusTypeDef ADS_WriteSingleRegister(uint8_t addrMask, uint16_t data, uint8_t byteLength)
{
	uint8_t spiTxBuf[8] = {0, };
	uint8_t spiRxBuf[8];
	uint16_t cmd[2];

	cmd[0] = (ADS_OPCODE_WREG | ((uint16_t)addrMask << 7));
	cmd[1] = data;

	for(uint8_t i = 0; i < 2; i ++)
	{
		spiTxBuf[byteLength * i] = (uint8_t)((cmd[i] >> 8 ) & 0xFF);
		spiTxBuf[byteLength * i + 1] = (uint8_t)(cmd[i] & 0xFF);
	}

	HAL_SPI_TransmitReceive(hspix, spiTxBuf, spiRxBuf, byteLength * 2, 10);
	__HAL_SPI_DISABLE(hspix);

	return 0;
}

HAL_StatusTypeDef ADS_ReadSingleRegister(uint8_t addrMask, uint16_t *data, char byteLength)
{
	uint8_t spiTxBuf[4] = {0, };
	uint8_t spiRxBuf[4] = {0, };
	uint16_t cmd;

	cmd = (ADS_OPCODE_RREG | ((uint16_t)addrMask << 7));;

	spiTxBuf[0] = (uint8_t)((cmd >> 8 ) & 0xFF); // MSB
	spiTxBuf[1] = (uint8_t)(cmd & 0xFF); // LSB

	HAL_SPI_TransmitReceive(hspix, spiTxBuf, spiRxBuf, byteLength, 10);
	__HAL_SPI_DISABLE(hspix);
	ADS_SendCommand(ADS_OPCODE_NULL, data, byteLength);

	 return 0;
}

HAL_StatusTypeDef ADS_SendCommand(uint16_t opcode, uint16_t *response, uint8_t byteLength)
{

/* Assert if this function is used to send any of the following opcodes */
//    assert(ADS_OPCODE_RREG != opcode);      / Use "readSingleRegister()"   /
//    assert(ADS_OPCODE_WREG != opcode);      / Use "writeSingleRegister()"  /
//    assert(ADS_OPCODE_LOCK != opcode);      / Use "lockRegisters()"        /
//    assert(ADS_OPCODE_UNLOCK != opcode);    / Use "unlockRegisters()"      /
//    assert(ADS_OPCODE_RESET != opcode);     / Use "resetDevice()"          /
// #define ADS_OPCODE_NULL                             ((uint16_t) 0x0000)
// #define ADS_OPCODE_RESET                            ((uint16_t) 0x0011)
// #define ADS_OPCODE_STANDBY                          ((uint16_t) 0x0022)
// #define ADS_OPCODE_WAKEUP                           ((uint16_t) 0x0033)
// #define ADS_OPCODE_LOCK                             ((uint16_t) 0x0555)
// #define ADS_OPCODE_UNLOCK                           ((uint16_t) 0x0655)
	uint8_t spiTxBuf[4] = {0, };
	uint8_t spiRxBuf[4] = {0, };
	uint16_t cmd;

	cmd = opcode;

	spiTxBuf[0] = (uint8_t)((cmd >> 8 ) & 0xFF);
	spiTxBuf[1] = (uint8_t)(cmd & 0xFF);

	HAL_SPI_TransmitReceive(hspix, spiTxBuf, spiRxBuf, byteLength, 10);
	__HAL_SPI_DISABLE(hspix);

	*response = ((uint16_t)spiRxBuf[0] << 8) | spiRxBuf[1];

	 return 0;
}


HAL_StatusTypeDef ANA_ADS_Update() // Put this function into SPI Callback;
{
	HAL_StatusTypeDef spiStatus = HAL_OK;
	int32_t testTemp[8];

 	__HAL_SPI_DISABLE(hspix);

    //Convert the bytes to the RMS
	for(uint8_t ch = 0; ch < 8; ch++)
	{
		uint8_t i = ch * 4;
		adsCh[ch].Raw = (int32_t)spiRxBuffer[i + 4] << 24 | (int32_t)spiRxBuffer[i + 5] << 16
						| (int32_t)spiRxBuffer[i + 6] << 8 | (int32_t)spiRxBuffer[i + 7];

		testTemp[ch] = (int32_t)spiRxBuffer[i + 4] << 24 | (int32_t)spiRxBuffer[i + 5] << 16
				| (int32_t)spiRxBuffer[i + 6] << 8 | (int32_t)spiRxBuffer[i + 7];
	}


	if(*OSRegister[OS_LowData_READ].addr != 0)
	{
		*OSRegister[RMS_LOW_ADDR + (periodIndex * 2)].addr = (uint16_t)(adsCh[*OSRegister[OS_LowData_SELECT].addr].Raw);

		*OSRegister[RMS_LOW_ADDR + (periodIndex * 2) + 1].addr = (uint16_t)(adsCh[*OSRegister[OS_LowData_SELECT].addr].Raw >> 16);
	}
	//Accumulate Raw data a period a second for the harmonic analysis
	if(everyPeriodIndex % 10 == 0)
	{
		flgHSampling = 1;
		for(uint8_t ivz = 0; ivz < 3; ivz++)
		{
			adsH[ivz].Raw[smpIndex] = (float)adsCh[adsH[ivz].Ch].Raw;
		}
	}
	else
	{
		flgHSampling = 0;
	}

	//Accumulate data every 30 sample for a second to find the fundamental frequency
	if (indexFor30Smp < 30 - 1)
	{
		indexFor30Smp++;
	}
	else
	{
		adsF.Raw[adsF.Odd][every30SmpIndex] = (float)adsCh[L31].Raw;

		if(every30SmpIndex < 256 - 1)
		{
			every30SmpIndex++;
		}
		else
		{
			adsF.Odd ^= 0x01; // Where to take place
			every30SmpIndex= 0;
		}

		indexFor30Smp = 0;
	}

	if (smpIndex % 4 == 0)  // 32 samples for RMS
	{
		for(uint8_t ch = 0; ch < 8; ch++)
		{
			// Calculate square sums for RMS
			adsCh[ch].SqSum += (float)adsCh[ch].Raw * adsCh[ch].Raw;

			// Find the max and the min of Raws
			if (adsCh[ch].Raw > adsCh[ch].Max)
			{
				adsCh[ch].Max = adsCh[ch].Raw;
				adsCh[ch].MaxIndex = smpIndex;//index?
			}
			if (adsCh[ch].Raw < adsCh[ch].Min)
			{
				adsCh[ch].Min = adsCh[ch].Raw;
				adsCh[ch].MinIndex = smpIndex;//index?
			}
		}

		int32_t deltaI[3];
		deltaI[P12] = adsCh[R].Raw - adsCh[S].Raw;
		deltaI[P23] = adsCh[S].Raw - adsCh[T].Raw;
		deltaI[P31] = adsCh[T].Raw - adsCh[R].Raw;

		for(uint8_t p = P12; p <= P31; p++)
		{
			adsP.ActSum[p][0] += (float)adsCh[L12 - p].Raw * deltaI[p];
			adsP.ActSum[p][1] += (float)deltaI[p];
			adsP.ActSum[p][2] += (float)adsCh[L12 - p].Raw;
			
			adsP.DSqSum[p] += (float)deltaI[p] * deltaI[p];
		}
	}
	else if (smpIndex % 64 == 64 - 3) // 16 samples for a half RMS
	{
//		HAL_GPIO_WritePin(GPIOE, LED_R_Pin, 0);
		ADS_Constant_Update();
		ADS_CalculateHalfRMS_UpdateGain();
	}
	else if (smpIndex == 128 - 2) // if 0x7f
	{
//		HAL_GPIO_WritePin(GPIOE, LED_G_Pin, 0);
		ADS_CalculateRMS_UpdateGain_FindPtoP();

//		if (wt[PHASES_Nbr].setValue == 0)
//		{
//			if(adsCh[T].RMS[rmsIndex] < adsCh[T].CutOffMin || adsCh[R].RMS[rmsIndex] < adsCh[R].CutOffMin || adsCh[S].RMS[rmsIndex] > adsCh[S].CutOffMin
//			|| adsCh[L31].RMS[rmsIndex] < adsCh[L31].CutOffMin || adsCh[L23].RMS[rmsIndex] > adsCh[L23].CutOffMin || adsCh[L12].RMS[rmsIndex] > adsCh[L12].CutOffMin)
//			{
//				calculateCase = 0x00; // to be '0' warning
//			}
//			else
//			{
//				calculateCase = I_DETECT_MASK | V_DETECT_MASK;
//			}
//			adsCh[S].RMS[rmsIndex] = 0;
//			adsCh[L12].RMS[rmsIndex] = 0;
//			adsCh[L23].RMS[rmsIndex] = 0;
//		}
//		else
//		{
//			if(adsCh[T].RMS[rmsIndex] < adsCh[T].CutOffMin || adsCh[S].RMS[rmsIndex] < adsCh[S].CutOffMin || adsCh[R].RMS[rmsIndex] < adsCh[R].CutOffMin)
//			{
//				calculateCase &= ~I_DETECT_MASK;
//			}
//			else
//			{
//				calculateCase |= I_DETECT_MASK;
//			}
//			if(adsCh[L31].RMS[rmsIndex] < adsCh[L31].CutOffMin || adsCh[L23].RMS[rmsIndex] < adsCh[L23].CutOffMin || adsCh[L12].RMS[rmsIndex] < adsCh[L12].CutOffMin)
//			{
//				calculateCase &= ~V_DETECT_MASK;
//			}
//			else
//			{
//				calculateCase |= V_DETECT_MASK;
//			}
//		}


		if(adsCh[T].RMS[rmsIndex] < adsCh[T].CutOffMin || adsCh[R].RMS[rmsIndex] < adsCh[R].CutOffMin
		|| adsCh[L31].RMS[rmsIndex] < adsCh[L31].CutOffMin)
		{
			calculateCase = 0x00; // to be '0' warning

			if((adsCh[T].RMS[rmsIndex] > adsCh[T].CutOffMin && adsCh[L12].RMS[rmsIndex] > adsCh[L12].CutOffMin) ||
			   (adsCh[S].RMS[rmsIndex] > adsCh[S].CutOffMin && adsCh[L23].RMS[rmsIndex] > adsCh[L23].CutOffMin) ||
			   (adsCh[R].RMS[rmsIndex] > adsCh[R].CutOffMin && adsCh[L31].RMS[rmsIndex] > adsCh[L31].CutOffMin))
			{
				calculateCase = I_DETECT_MASK | V_DETECT_MASK;
			}

			if((adsCh[T].RMS[rmsIndex] >= adsCh[T].CutOffMin || adsCh[R].RMS[rmsIndex] >= adsCh[R].CutOffMin))
			{
				harmonicAdd = 1;
			}
			else
			{
				harmonicAdd = 0;
			}

		}
		else
		{
			calculateCase = I_DETECT_MASK | V_DETECT_MASK;
		}


		if (wt[PHASES_Nbr].setValue == 0)
		{
			adsCh[S].RMS[rmsIndex] = 0;
			adsCh[L12].RMS[rmsIndex] = 0;
			adsCh[L23].RMS[rmsIndex] = 0;
		}



		ADS_Calculate_Power();
		ADS_PhaseDir_Update();

		if (rmsIndex < ADS_MOVING_AVG_NBR - 1)
		{
			rmsIndex++;
		}
		else
		{
			rmsIndex = 0;
		}

		if (everyPeriodIndex < wt[HF].setValue - 1)
		{
			everyPeriodIndex++;
		}
		else
		{
			everyPeriodIndex = 0;
			ADS_HA_Ch_Update();
			ADS_MCLK_Update();
		}
	}

	if(smpIndex < 128 - 1)
	{
		smpIndex++;
	}
	else
	{
		smpIndex = 0;

	}

	if(*OSRegister[OS_LowData_READ].addr > 0)
	{
		if(periodIndex < (7680 - 1))
		{
			periodIndex++;
		}
		else
		{
			*OSRegister[OS_LowData_READ].addr = 0;
			periodIndex = 0;
		}
	}
		
	return spiStatus;
}

void ADS_PhaseDir_Update(void)
{
	for(uint8_t iv = 0; iv < 2; iv++)
	{
		phaseDir[iv] = 0;
		if((calculateCase & (iv + 1)) == iv + 1)
		{
			int8_t dirIndex[3];
			for(uint8_t i = 0; i < 3; i++)
			{
				uint8_t phs = iv * 4 + 3 - i; // starts from R/L12
				uint8_t e = iv * 4 + 1;

				dirIndex[2 * i] = (int8_t)adsCh[phs].MaxIndex; // R -> S -> T
				dirIndex[2 * i + 1] = (int8_t)adsCh[(phs - e + 1) % 3 + e].MinIndex; // T -> R -> S
			}

			for(uint8_t i = 0; i < 6; i++)
			{
				int8_t indexDiff;

				indexDiff = dirIndex[(i + 1) % 6] - dirIndex[i];
				if(dirIndex[i] > 106) // 127 - 21
				{
					indexDiff += 127;
				}

				if(indexDiff < 13 || indexDiff > 29) // 21 +/- 8
				{
					phaseDir[iv] += 0x01;
				}			
			}
		}
	}
}

void ANA_ADS_Ratio_Update(void)
{
	if(wt[CT_Denom].setValue  < *OSRegister[OS_CTRatio_Value].addr)
	{
		for(uint8_t i = T; i <= R; i++)
		{
			adsCh[i].Unit = 100; // A Not x100;		
			// adsCh[i].CutOffMin = 5; // 0.05A
			adsCh[i].CutOffMax = 30000; // 300A

			adsCh[i].GainThr = 600; // 6A * Unit
			// adsCh[i].GainIndex = ADS_GAIN_4;
		}
	}
	else
	{
		for(uint8_t i = T; i <= R; i++)
		{
			adsCh[i].Unit = 1; // A x100;		
			// adsCh[i].CutOffMin = 5; // 0.5A * Unit
			adsCh[i].CutOffMax = 3600; //3600 A * Unit

			adsCh[i].GainThr = 3600; // 3600A * Unit
			adsCh[i].GainIndex = ADS_GAIN_4;
		}
	}

	for(uint8_t i = T; i <= R; i++)
	{
		adsCh[i].Ratio = (float)wt[CT_Denom].setValue / wt[CT_Numer].setValue;
	}

	adsCh[exZ].Ratio = (float)wt[EF_CT_Denom].setValue / wt[EF_CT_Numer].setValue;

}

void ADS_Constant_Update(void)
{
	float PT_Value = 1.0f;

    if (*OSRegister[OS_PT_OnOff].addr > 0)
    {
        uint16_t numer = *OSRegister[OS_PT_2nd_Numer].addr;
        uint16_t denom = *OSRegister[OS_PT_2nd_Denom].addr;

        if (denom != 0)
        {
            // 사용자가 말한 대로 Numer / Denom 이 PT 배율
            PT_Value = (float)denom/ (float)numer;
        }
        else
        {
            // 0 나누기 방지: 그냥 1.0 으로 둠
            PT_Value = 1.0f;
        }
    }



	for(uint8_t i = T; i <= R; i++)
	{
		adsCh[i].Const = ADS_I_Constant_A * adsCh[i].Ratio * adsCh[i].Unit / (1 << adsCh[i].Gain) * adsCh[i].Slope / CAL_SLOPE_SCALE;
	}

//	for(uint8_t v = L31; v <= L12; v++)
//	{
//		adsCh[v].Const = ADS_V_Constant_A * adsCh[v].Unit / (1 << adsCh[v].Gain) * adsCh[v].Slope / CAL_SLOPE_SCALE;
//	}
    for (uint8_t v = L31; v <= L12; v++)
    {
        adsCh[v].Const = ADS_V_Constant_A
                       * PT_Value
                       * adsCh[v].Unit
                       / (1 << adsCh[v].Gain)
                       * adsCh[v].Slope / CAL_SLOPE_SCALE;
    }
	for(uint8_t z = inZ; z <= exZ; z = z + 4)
	{
		if(z == inZ)
		{
			adsCh[z].Const = ADS_inZ_Constant_A;
		}
		else
		{
			adsCh[z].Const = ADS_exZ_Constant_A * adsCh[exZ].Ratio;
		}
		adsCh[z].Const *= adsCh[z].Unit / (1 << adsCh[z].Gain) * adsCh[z].Slope / CAL_SLOPE_SCALE;
	}
}

void ADS_CalculateRMS_UpdateGain_FindPtoP(void)
{
	float temp;

	for(uint8_t ch = inZ; ch <= exZ; ch++)
	{
		adsCh[ch].RMS[rmsIndex] = (int16_t)(((uint16_t)adsCh[ch].HalfRMS[0] + adsCh[ch].HalfRMS[1] + 1) / 2);
	}

	for(uint8_t v = L31; v <= L12; v++)
	{
		arm_sqrt_f32(adsCh[v].SqSum / ADS_QUARTER_SAMPLE, &temp);
		adsCh[v].SqSum = 0;
		Assert_ADS(&temp, 256);
		adsCh[v].RMS[rmsIndex] = (int16_t)(temp * adsCh[v].Const) + adsCh[v].Incpt; // Unit V, x100
		Assert_RMS(&adsCh[v].RMS[rmsIndex], adsCh[v].CutOffMin, adsCh[v].CutOffMax);
	}

    //Update Voltage Gains
	// for(uint8_t v = L31; v <= L12; v++)
	// {
	// 	if (adsCh[v].RMS[rmsIndex] < adsCh[v].GainThr)
	// 	{
	// 		adsCh[v].Gain = adsCh[v].GainIndex;
	// 	}
	// 	else
	// 	{
	// 		adsCh[v].Gain = ADS_GAIN_1;
	// 	}
	// }

	//Peak to Peak
	for(uint8_t ch = 0; ch < 8; ch++)
	{
		temp = (float)adsCh[ch].Max - adsCh[ch].Min;
		adsCh[ch].Max = 0;
		adsCh[ch].Min = 0;
		
		adsCh[ch].PtoP[0] = (int16_t)(temp * adsCh[ch].Const) + adsCh[ch].Incpt;
		Assert_REAL(&adsCh[ch].PtoP[0],-30000, 30000);
	}

}

void ADS_CalculateHalfRMS_UpdateGain()
{
	float temp;
	uint8_t gainFlag = 0;

	//Half RMS: Calculate half Irms of R, S, T, inZ and exZ
	for(uint8_t ch = inZ; ch <= exZ; ch++)
	{
		arm_sqrt_f32(adsCh[ch].SqSum / ADS_HALF_QUARTER_SAMPLE, &temp);
		adsCh[ch].SqSum = 0;
		Assert_ADS(&temp, 512);
		adsCh[ch].HalfRMS[hsRmsIndex] = (int16_t)(temp * adsCh[ch].Const) + adsCh[ch].Incpt;
		Assert_RMS(&adsCh[ch].HalfRMS[hsRmsIndex], adsCh[ch].CutOffMin, adsCh[ch].CutOffMax);
	}

	// [수정 10.2] 이득이 실제로 변경될 때만 명령을 생성하도록 로직 최적화
	for(uint8_t ch = inZ; ch <= exZ; ch++)
	{
		uint8_t nextGain;
		if (adsCh[ch].RMS[rmsIndex] < adsCh[ch].GainThr)
		{
			nextGain = adsCh[ch].GainIndex;
		}
		else
		{
			nextGain = ADS_GAIN_1;
		}

		if (adsCh[ch].Gain != nextGain)
		{
			adsCh[ch].Gain = nextGain;
			gainFlag = 1;
		}
	}

	if(gainFlag == 1)
	{
		// [수정 12.1] 이득 변경 시에도 공장 Idle 패턴을 먼저 복사한 뒤 필요한 부분만 덮어씀
		memcpy(spiTxBuffer, ads_idle_tx_buf, sizeof(ads_idle_tx_buf));

		uint16_t data = ADS_OPCODE_WREG | ((uint16_t)ADS_GAIN1_ADDRESS << 7) | 0x02;
		spiTxBuffer[0] = (uint8_t)(data >> 8);
		spiTxBuffer[1] = (uint8_t)data;

		data = (adsCh[R].Gain << 12) | (adsCh[S].Gain << 8) | (adsCh[T].Gain << 4) | adsCh[inZ].Gain;
		spiTxBuffer[4] = (uint8_t)(data >> 8);
		spiTxBuffer[5] = (uint8_t)data;

		data = (adsCh[L12].Gain << 12) | (adsCh[L23].Gain << 8) | (adsCh[L31].Gain << 4) | adsCh[exZ].Gain;
		spiTxBuffer[8] = (uint8_t)(data >> 8);
		spiTxBuffer[9] = (uint8_t)data;
	}
	else
	{
		// [수정 12.1] 이득 변경이 없을 때는 공장 Idle 패턴과 100% 동일하게 복구
		memcpy(spiTxBuffer, ads_idle_tx_buf, sizeof(ads_idle_tx_buf));
	}

	// [수정 11.1] 이득 변경 여부와 상관없이 매 64샘플마다 인덱스를 반드시 교체해야 함 (절반 측정 방지)
	hsRmsIndex ^= 0x01;
}

void Assert_RMS(int16_t* value, int16_t min, int16_t max)
{
	if(*value <= min)
	{
		*value  = 0;
    }
	else if(*value >= max)
	{
		*value  = max;
    }
}

void Assert_REAL(int16_t* value, int16_t min, int16_t max)
{
	if(*value <= min)
	{
		if(*value < 0)
		{
			*value = min;
		}
		else
		{
			*value  = 0;
		}
    }
	else if(*value >= max)
	{
		*value  = max;
    }
}

void Assert_ADS(float* value, float cutOff)
{
	if(*value < cutOff)
	{
		*value = 0;
	}
}
void ADS_Calculate_Power()
{
	float activeP = 0;
	float apparentP = 0;
	float powerFactor = 0;
	int usedPhases = 0;

	uint8_t phaseNbr = wt[PHASES_Nbr].setValue * 2 + 1;

	if (calculateCase == (I_DETECT_MASK | V_DETECT_MASK))
	{
		for (uint8_t phs = 0; phs < phaseNbr; phs++)
		{
			uint8_t p = P31 - phs;
			uint8_t i = T + phs;
			uint8_t v = L31 + phs;

			float DConst = ADS_I_Constant_A * adsCh[i].Ratio * adsCh[i].Unit / (1 << adsCh[i].Gain) * adsP.DSlope[p] / CAL_SLOPE_SCALE;
			float temp;

			// Delta Irms 계산
			arm_sqrt_f32(adsP.DSqSum[p] / ADS_QUARTER_SAMPLE, &temp);
			adsP.DSqSum[p] = 0;
			temp = temp * DConst + adsP.DIncpt[p];

			if (temp >= adsCh[i].CutOffMin) // 유의미한 전류인 경우만 계산
			{
				usedPhases++;

				// 유효전력 계산
				activeP += (float)adsP.ActSum[p][0] * DConst * adsCh[v].Const
				         + (float)DConst * adsCh[v].Incpt * adsP.ActSum[p][1]
				         + (float)adsP.DIncpt[p] * adsCh[v].Const * adsP.ActSum[p][2]
				         + (float)adsP.DIncpt[p] * adsCh[v].Incpt;

				// 피상전력 계산
				apparentP += temp * adsCh[v].RMS[rmsIndex];

				adsP.DRMS[p] = (int16_t)temp;
				Assert_RMS(&adsP.DRMS[p], adsCh[i].CutOffMin, adsCh[i].CutOffMax);
			}

			// 누적값 초기화
			adsP.ActSum[p][0] = 0;
			adsP.ActSum[p][1] = 0;
			adsP.ActSum[p][2] = 0;
		}

		// 유효전력 평균화 (샘플 기준)
		activeP /= ADS_QUARTER_SAMPLE;

		// 상수 평균화는 실제 사용된 상으로만!
		if (usedPhases > 0) {
			activeP /= usedPhases;
			apparentP /= usedPhases;
			if (apparentP > 1e-3F)
				powerFactor = activeP / apparentP;
			else
				powerFactor = 0.0F;
		} else {
			activeP = 0;
			apparentP = 0;
			powerFactor = 0;
		}
	}
	else
	{
		for (uint8_t phs = 0; phs < phaseNbr; phs++)
		{
			uint8_t p = P31 - phs;
			adsP.DSqSum[p] = 0;
		}
	}

	// ✅ 단위 유지
	adsP.Active[rmsIndex] = (int16_t)(activeP / 1000);       // kW
	Assert_RMS(&adsP.Active[rmsIndex], 2, 30000);

	adsP.Apparent[rmsIndex] = (int16_t)(apparentP / 1000);   // kVA
	Assert_RMS(&adsP.Apparent[rmsIndex], 2, 30000);

	adsP.Pf[rmsIndex] = (int16_t)(powerFactor * 10000);      // 고정 소수점: 0.85 → 8500
	Assert_RMS(&adsP.Pf[rmsIndex], -10000, 10000);
}
//void ADS_Calculate_Power()
//{
//	float activeP = 0;
//	float apparentP = 0;
//	float powerFactor = 0;
//
//	uint8_t phaseNbr = wt[PHASES_Nbr].setValue * 2 + 1;
//
//	if(calculateCase == (I_DETECT_MASK | V_DETECT_MASK))
//	{
//		for (uint8_t phs = 0; phs < phaseNbr; phs++) //From P31 >> P23 >> P12 due to the single phase power calculation
//		{
//			uint8_t p = P31 - phs;
//			uint8_t i = T + phs;
//			uint8_t v = L31 + phs;
//
//			float DConst = ADS_I_Constant_A * adsCh[i].Ratio * adsCh[i].Unit / (1 << adsCh[i].Gain) * adsP.DSlope[p] / CAL_SLOPE_SCALE;
////			float DConst = ADS_I_Constant_A * adsCh[i].Unit * wt[CT_Denom].setValue / wt[CT_Numer].setValue / (1 << adsCh[i].Gain) * adsP.DSlope[p] / CAL_SLOPE_SCALE;
//			float temp;
//
//			activeP += (float)adsP.ActSum[p][0] * DConst * adsCh[v].Const
//					+ (float)DConst * adsCh[v].Incpt * adsP.ActSum[p][1]
//					+ (float)adsP.DIncpt[p] * adsCh[v].Const * adsP.ActSum[p][2]
//					+ (float)adsP.DIncpt[p] * adsCh[v].Incpt; // Warning!!
////						+ (float)DConst * adsP.DSlope[p] / 10000 * adsCh[v].Incpt * adsP.DSqSum[p]
////						+ (float)adsP.DIncpt[p] * adsCh[v].Const * adsCh[v].Slope / 10000 *  adsCh[v].SqSum
////						+ (float)adsP.DIncpt[p] * adsCh[v].Incpt; // Warning!!
//			adsP.ActSum[p][0] = 0;
//			adsP.ActSum[p][1] = 0;
//			adsP.ActSum[p][2] = 0;
//
//			//Calculate delta Irms
//			arm_sqrt_f32(adsP.DSqSum[p] / ADS_QUARTER_SAMPLE, &temp);
//			adsP.DSqSum[p] = 0;
//			temp = temp * DConst + adsP.DIncpt[p];
//			apparentP += temp * adsCh[v].RMS[rmsIndex];
//			adsP.DRMS[p] = (int16_t)temp; // /100; // Float // Apply Delta constant Warning!
//			Assert_RMS(&adsP.DRMS[p], adsCh[i].CutOffMin, adsCh[i].CutOffMax);
//
//		}
//		// active
//		activeP /= ADS_QUARTER_SAMPLE; // Warning!! ADS_V_Constant_A * ADS_I_Constant_A * wt[CT_Denom].setValue / wt[CT_Numer].setValue;
//		activeP /= phaseNbr;
//		apparentP /= phaseNbr;
//		powerFactor = activeP / apparentP + 0.001F;
//	}
//	else
//	{
//		for (uint8_t phs = 0; phs < phaseNbr; phs++) //From P31 >> P23 >> P12 due to the single phase power calculation
//		{
//			uint8_t p = P31 - phs;
//			adsP.DSqSum[p] = 0;
//		}
//	}
//	adsP.Active[rmsIndex] = (int16_t)(activeP / 1000); // kW Not x100 applied by adsCh[R + cnt].Unit in DConst;
//	Assert_RMS(&adsP.Active[rmsIndex], 2, 30000); //?? 0.02 to 300kVA
//
//	adsP.Apparent[rmsIndex] = (int16_t)(apparentP / 1000); // kVA Not x100 applied by adsCh[R + cnt].Unit in DConst;;
//	Assert_RMS(&adsP.Apparent[rmsIndex], 2, 30000); //?? 0.02 to 300kVA
//
//	adsP.Pf[rmsIndex] = (int16_t)(powerFactor * 100 * 100); // Not x100
//	Assert_RMS(&adsP.Pf[rmsIndex], -10000, 10000);
//
//	// for(uint8_t v = L31; v <= L12; v++)
//	// {
//	// 	adsCh[v].SqSum = 0;  Move to RMS Calculation
//	// }
//}


void ADS_MCLK_Update(void)
{
	htimADS->Instance->CNT = 4;
	htimADS->Instance->ARR = (uint32_t)(200000000.0F / 2 / 256 / 128 / wt[HF_Rated].setValue + 0.5F) - 1;
	htimADS->Instance->CCR4 = htimADS->Instance->ARR / 2 - 1;
}

void Assert_Slope(int16_t *s)
{
	if (*s < (int16_t)(((float)1.0 - CAL_SLOPE_TOL) * CAL_SLOPE_SCALE)
     || *s > (int16_t)(((float)1.0 + CAL_SLOPE_TOL) * CAL_SLOPE_SCALE))
	{
		*s  = CAL_SLOPE_SCALE;
    }
}

void ANA_DSP() // put this every 1s task
{
	// adsP.appKwh = adsP.wh;
	// adsP.wh = 0;

	ADS_HA_Update();
	ADS_FF_Update();
}

void ADS_HA_Ch_Update(void)
{
	if(wt[HTARGET_Channel].setValue != 0)
	{
		adsH[aI].Ch = 4 - wt[HTARGET_Channel].setValue;
	}
	else
	{
		adsH[aI].Ch = 8;
	}
	
	if(wt[HTARGET_V_Channel].setValue != 0)
	{
		adsH[aV].Ch = 8 - wt[HTARGET_V_Channel].setValue;
	}
	else
	{
		adsH[aV].Ch = 8;
	}

	if(wt[EF_InEx].setValue != 0)
	{
		adsH[aZ].Ch = (wt[EF_InEx].setValue - 1) * 4;
	}
	else
	{
		adsH[aZ].Ch = 8;
	}
}

void ADS_HA_Update(void)
{
	for(uint8_t ivz = 0; ivz < 3; ivz++)
	{
		if(adsH[ivz].Ch != 8 && calculateCase != 0)
		{
			ADS_Harmonic_Analysis(&adsH[ivz]);	
		}
		else
		{
			if(harmonicAdd > 0)
			{
				if(ivz == 1)
				{
					for (uint8_t i = 0; i < 64; i++)
					{
						adsH[ivz].Res[i] = 0;
					}
				}
				else
				{
					ADS_Harmonic_Analysis(&adsH[ivz]);
				}

			}
			else
			{
				for (uint8_t i = 0; i < 64; i++)
				{
					adsH[ivz].Res[i] = 0;
				}
			}
		}			
	}
}

void ADS_FF_Update(void)
{				
	if((calculateCase & V_DETECT_MASK) == V_DETECT_MASK)
	{
		ADS_Find_FundamentalFreq(&adsF);
	}
	else
	{
		if(harmonicAdd > 0)
		{
			ADS_Find_FundamentalFreq(&adsF);
		}
		else
		{
			adsF.Frequency = 0;
		}
	}
}

HAL_StatusTypeDef ADS_Harmonic_Analysis(ADS_HarmonicsTypeDef* H)
{
	float buffer[128];
	float result[128];
	float magnitude[64];
	float magnitudeSum = 0;
	arm_rfft_fast_instance_f32 obj;

	if(flgHSampling == 1)
	{
		// [수정] HAL_Delay(20) 제거: TIM6 ISR 내 블로킹 금지
		// 이 딜레이가 TIM8 SPI DMA 시작을 지연시켜 강제 콜백 조건을 유발했음
		// memcpy(buffer, H->Raw, 512)로 스냅샷 복사하므로 대기 불필요
	}

	// for(uint8_t i = 0; i < 128; i++)
	// {
	// 	buffer[i] = H->Raw[i];
	// }
	memcpy(buffer, H->Raw, 512);
	
	arm_rfft_fast_init_f32(&obj, 128);
	arm_rfft_fast_f32(&obj, buffer, result, 0);
	arm_cmplx_mag_f32(result, magnitude, 64);  //??

	for (uint8_t i = 0; i < 64; i++)
	{
		magnitudeSum += magnitude[i];
	}
	for (uint8_t i = 0; i < 64; i++)
	{
		//H->Res[i] = (uint16_t) (magnitude[i] / magnitudeSum * 100); //x100 in wt
		H->Res[i] = (uint16_t) (magnitude[i] / magnitudeSum * 10000); //210701 x100 Delete 소수점 2자리까지 표현하기 위해
	}

	return HAL_OK;
}

HAL_StatusTypeDef ADS_Find_FundamentalFreq(ADS_FundamentalFreqTypeDef* F)
{
	float buffer[256];
	float result[256];
	float magnitude[128];  // 256??
	float magnitudeMax = 0;

	arm_rfft_fast_instance_f32 obj;

//	for(uint8_t i = 0; i < 128; i++)
//	{
//		buffer[i] = F->Raw[F->Odd ^ 1][i];
//	}

	memcpy(buffer, F->Raw[F->Odd ^ 0x01], 1024);

	arm_rfft_fast_init_f32(&obj, 256);
	arm_rfft_fast_f32(&obj, buffer, result, 0);
	arm_cmplx_mag_f32(result, magnitude, 128);

	for (uint8_t f = 0; f < 128; f++)
	{
		if (magnitude[f] > magnitudeMax)
		{
			magnitudeMax = magnitude[f];
			F->Frequency = f;
		}
	}

	return HAL_OK;
}

void ADS_GCal_RegVal(float gcal, uint16_t *reg)
{
	uint32_t bit = 0;

	if ((gcal > ADS_GCAL_UNDER_1) && (gcal < 1)) // undefined interval [under_1 ~ 1)
	{
		if ( gcal >= (ADS_GCAL_UNDER_1 + (1 - ADS_GCAL_UNDER_1) / 2))
		{
			bit = ADS_GCAL_1;
		}
		else
		{
			bit = ADS_GCAL_UNDER_1;
		}
	}
	else if ((gcal < ADS_GCAL_UNDER_1) && (gcal > 0)) // (0 ~ under_1)
	{
		bit = (float)gcal / ADS_GCAL_UNIT;
	}
	else if (gcal >= 1 && gcal <= ADS_GCAL_UNDER_2) // [1 ~ under_2]
	{
		bit = ADS_GCAL_1 + (gcal - 1) / ADS_GCAL_UNIT;
	}
	else // out of range -> default;
	{
		bit = ADS_GCAL_1;
	}
	reg[0] = bit >> 8;
	reg[1] = bit << 8;
}

void ADS_Phase_bit(float ph, uint16_t *reg)
{
	int cycles = 0;
	int phQuotient = 0;
	float phRemainder = 0;

	phQuotient = ph / ADS_P_SHIFT_UNIT;

	phRemainder = (ph - ADS_P_SHIFT_UNIT * phQuotient)/ADS_P_SHIFT_UNIT;

	if (phRemainder >= 0)
	{
		if (phRemainder >= 0.5) cycles = phQuotient + 1;
		else cycles = phQuotient;
	}
	else if (phRemainder < 0)
	{
		if (phRemainder <= -0.5) cycles = phQuotient - 1;
		else cycles = phQuotient;
	}


//	if (cycles > 127 || cycles < -128) cycles = 0;
	if (cycles > 127 || cycles < -33) cycles = 0;

//	*reg = (ADS_CH0_CFG_DEFAULT & ~ADS_CH0_CFG_PHASE0_MASK) | Transform_10bit_2sComplement(cycles);
}

//void ADS_Init_Registers(void)
//{
//    ANA_ADS_Registers[ADS_ID_ADDRESS]             =   0x00;               /* NOTE: This a read-only register */
//    ANA_ADS_Registers[ADS_STATUS_ADDRESS]         =   ADS_STATUS_DEFAULT;
//    ANA_ADS_Registers[ADS_MODE_ADDRESS]           =   ADS_MODE_DEFAULT;
//    ANA_ADS_Registers[ADS_CLOCK_ADDRESS]          =   ADS_CLOCK_DEFAULT;
//    ANA_ADS_Registers[ADS_GAIN1_ADDRESS]          =   ADS_GAIN1_DEFAULT;
//    ANA_ADS_Registers[ADS_GAIN2_ADDRESS]          =   ADS_GAIN2_DEFAULT;
//    ANA_ADS_Registers[ADS_CFG_ADDRESS]            =   ADS_CFG_DEFAULT;
//    ANA_ADS_Registers[ADS_THRSHLD_MSB_ADDRESS]    =   ADS_THRSHLD_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_THRSHLD_LSB_ADDRESS]    =   ADS_THRSHLD_LSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH0_CFG_ADDRESS]        =   ADS_CH0_CFG_DEFAULT;
//    ANA_ADS_Registers[ADS_CH0_OCAL_MSB_ADDRESS]   =   ADS_CH0_OCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH0_OCAL_LSB_ADDRESS]   =   ADS_CH0_OCAL_LSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH0_GCAL_MSB_ADDRESS]   =   ADS_CH0_GCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH0_GCAL_LSB_ADDRESS]   =   ADS_CH0_GCAL_LSB_DEFAULT;
//#if (ADS_CHANNEL_COUNT > 1)
//    ANA_ADS_Registers[ADS_CH1_CFG_ADDRESS]        =   ADS_CH1_CFG_DEFAULT;
//    ANA_ADS_Registers[ADS_CH1_OCAL_MSB_ADDRESS]   =   ADS_CH1_OCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH1_OCAL_LSB_ADDRESS]   =   ADS_CH1_OCAL_LSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH1_GCAL_MSB_ADDRESS]   =   ADS_CH1_GCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH1_GCAL_LSB_ADDRESS]   =   ADS_CH1_GCAL_LSB_DEFAULT;
//#endif
//#if (ADS_CHANNEL_COUNT > 2)
//    ANA_ADS_Registers[ADS_CH2_CFG_ADDRESS]        =   ADS_CH2_CFG_DEFAULT;
//    ANA_ADS_Registers[ADS_CH2_OCAL_MSB_ADDRESS]   =   ADS_CH2_OCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH2_OCAL_LSB_ADDRESS]   =   ADS_CH2_OCAL_LSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH2_GCAL_MSB_ADDRESS]   =   ADS_CH2_GCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH2_GCAL_LSB_ADDRESS]   =   ADS_CH2_GCAL_LSB_DEFAULT;
//#endif
//#if (ADS_CHANNEL_COUNT > 3)
//    ANA_ADS_Registers[ADS_CH3_CFG_ADDRESS]        =   ADS_CH3_CFG_DEFAULT;
//    ANA_ADS_Registers[ADS_CH3_OCAL_MSB_ADDRESS]   =   ADS_CH3_OCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH3_OCAL_LSB_ADDRESS]   =   ADS_CH3_OCAL_LSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH3_GCAL_MSB_ADDRESS]   =   ADS_CH3_GCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH3_GCAL_LSB_ADDRESS]   =   ADS_CH3_GCAL_LSB_DEFAULT;
//#endif
//#if (ADS_CHANNEL_COUNT > 4)
//    ANA_ADS_Registers[ADS_CH4_CFG_ADDRESS]        =   ADS_CH4_CFG_DEFAULT;
//    ANA_ADS_Registers[ADS_CH4_OCAL_MSB_ADDRESS]   =   ADS_CH4_OCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH4_OCAL_LSB_ADDRESS]   =   ADS_CH4_OCAL_LSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH4_GCAL_MSB_ADDRESS]   =   ADS_CH4_GCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH4_GCAL_LSB_ADDRESS]   =   ADS_CH4_GCAL_LSB_DEFAULT;
//#endif
//#if (ADS_CHANNEL_COUNT > 5)
//    ANA_ADS_Registers[ADS_CH5_CFG_ADDRESS]        =   ADS_CH5_CFG_DEFAULT;
//    ANA_ADS_Registers[ADS_CH5_OCAL_MSB_ADDRESS]   =   ADS_CH5_OCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH5_OCAL_LSB_ADDRESS]   =   ADS_CH5_OCAL_LSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH5_GCAL_MSB_ADDRESS]   =   ADS_CH5_GCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH5_GCAL_LSB_ADDRESS]   =   ADS_CH5_GCAL_LSB_DEFAULT;
//#endif
//#if (ADS_CHANNEL_COUNT > 6)
//    ANA_ADS_Registers[ADS_CH6_CFG_ADDRESS]        =   ADS_CH6_CFG_DEFAULT;
//    ANA_ADS_Registers[ADS_CH6_OCAL_MSB_ADDRESS]   =   ADS_CH6_OCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH6_OCAL_LSB_ADDRESS]   =   ADS_CH6_OCAL_LSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH6_GCAL_MSB_ADDRESS]   =   ADS_CH6_GCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH6_GCAL_LSB_ADDRESS]   =   ADS_CH6_GCAL_LSB_DEFAULT;
//#endif
//#if (ADS_CHANNEL_COUNT > 7)
//    ANA_ADS_Registers[ADS_CH7_CFG_ADDRESS]        =   ADS_CH7_CFG_DEFAULT;
//    ANA_ADS_Registers[ADS_CH7_OCAL_MSB_ADDRESS]   =   ADS_CH7_OCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH7_OCAL_LSB_ADDRESS]   =   ADS_CH7_OCAL_LSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH7_GCAL_MSB_ADDRESS]   =   ADS_CH7_GCAL_MSB_DEFAULT;
//    ANA_ADS_Registers[ADS_CH7_GCAL_LSB_ADDRESS]   =   ADS_CH7_GCAL_LSB_DEFAULT;
//#endif
//    ANA_ADS_Registers[ADS_REGMAP_CRC_ADDRESS]     =   ADS_REGMAP_CRC_DEFAULT;
//}

void ANA_ADC_INIT()
{
	//Put this into ADC_ConvCpltCallback
	HAL_ADC_Start_DMA(hadcx, (uint32_t*)adcRxBuffer[DATA], 3);
	HAL_ADC_Start_DMA(hadcRef, (uint32_t*)adcRxBuffer[REF], 3);

	HAL_TIM_Base_Start(htimADC);
	HAL_DAC_Start(hdacx, DAC_CHANNEL_2);

//	HDC_SOFTRESET();
	HDC_INIT();
}

void ANA_ADC_Stop()
{
	HAL_TIM_Base_Stop(htimADC);

	HAL_ADC_Stop_DMA(hadcx);
	HAL_ADC_Stop_DMA(hadcRef);

	HAL_DAC_Stop(hdacx, DAC_CHANNEL_2);
//	ANA_DataReset();
//	HDC_SOFTRESET();
}

void ANA_ADC_Update()
{
	PT100_UpdateEvery20ms();
	CL_UpdateEvery20ms();
	LogicIn_UpdateEvery20ms();
}

void PT100_UpdateEvery20ms()
{
	static float pt100Buffer[50] = {0,};
	static float pt100Sum = 0;
	static uint8_t pt100BufferIndex = 0;
	// static float pt100Slope;
	// static float pt100Incpt;
	float pt100Raw;
	float pt100Temp;

	if(adcRxBuffer[REF][PT100_TEMP] == 0)
	{
		pt100Buffer[pt100BufferIndex] = 0;
	}
	else
	{
		pt100Buffer[pt100BufferIndex] = (float)adcRxBuffer[DATA][PT100_TEMP] / adcRxBuffer[REF][PT100_TEMP];
	}
	pt100Sum += pt100Buffer[pt100BufferIndex];

	if(pt100BufferIndex < 50 - 1)
	{
		pt100Sum -= pt100Buffer[pt100BufferIndex + 1];
		pt100BufferIndex++;
	}
	else
	{
		pt100Sum -= pt100Buffer[0];
		pt100BufferIndex = 0;
	}

	if(adcRxBuffer[DATA][PT100_TEMP] < 2950)
	{
		pt100Raw = 1.21F * pt100Sum / 50;
		pt100Temp = PT100_A * pt100Raw * pt100Raw + PT100_B * pt100Raw + PT100_C;


		adcCh[PT100_TEMP].Value = (int16_t)(pt100Temp * 100 * adcCh[PT100_TEMP].Slope / CAL_SLOPE_SCALE ) + adcCh[PT100_TEMP].Incpt; //Not x100;

		if(adcCh[PT100_TEMP].Value > 30000)
		{
			adcCh[PT100_TEMP].Value = 30000;
		}
	}
	else
	{
		adcCh[PT100_TEMP].Value = -100;
	}
}

void CL_UpdateEvery20ms()
{
	static uint8_t clCount;
	static float clInSum[2];

	for (uint8_t i = 0; i < 2; i++)
	{
		clInSum[i] += (float)adcRxBuffer[DATA][i] / adcRxBuffer[REF][i];
	}

	if (clCount < 5 - 1)
	{
		clCount++;
	}
	else
	{
		for (uint8_t i = 0; i < 2; i++)
		{
			adcCh[i].Value = (uint16_t)((uint32_t)CL_IN_Constant_A * clInSum[i] / 5 * adcCh[i].Slope / CAL_SLOPE_SCALE + adcCh[i].Incpt);
			Assert_RMS(&adcCh[i].Value, 100, 3000);
			clInSum[i] = 0;
		}
	
		float dacTxBuffer = CL_OUT_Constant_A * adcCh[CL_AO].Value * adcCh[CL_AO].Slope / CAL_SLOPE_SCALE + adcCh[CL_AO].Incpt;
		HAL_DAC_SetValue(hdacx, DAC_CHANNEL_2, DAC_ALIGN_12B_R, (uint32_t)dacTxBuffer);

		clCount = 0;
	}
}


void LogicIn_UpdateEvery20ms()
{
	static uint8_t lgcCount;
	static uint8_t lgcInBuffer[2];

	if (HAL_GPIO_ReadPin(I0_GPIO_Port, I0_Pin) == 0)
	{
		lgcInBuffer[0]++;
	}

	if (HAL_GPIO_ReadPin(I1_GPIO_Port, I1_Pin) == 0)
	{
		lgcInBuffer[1]++;
	}

	if (lgcCount < 5 - 1)
	{
		lgcCount++;
	}
	else
	{
		adcCh[LOGIC_X0].Value = lgcInBuffer[0] / 3;
		adcCh[LOGIC_X1].Value = lgcInBuffer[1] / 3;

		lgcCount = 0;
		lgcInBuffer[0] = 0;
		lgcInBuffer[1] = 0;
	}
}

void HDC_UpdateEvery1s() // 1s task
{
	int16_t hdcT, hdcH;

	static uint16_t calCount = 0;
	static int16_t calT = 0;
	static int16_t calH = 0;

	if (calCount < 300)
	{
		if ((calCount % 60) == 59)
		{
			calT += 100; 		//Celsius degree Not x100
			calH += 7; 			//Percentage
		}
		calCount++;
	}

	HDC_GetData(&hdcT, &hdcH);

	adcCh[HDC_TEMP].Value = hdcT - calT;
	adcCh[HDC_HUMID].Value = hdcH + hdcH * calH / 100;
	if(adcCh[HDC_HUMID].Value > 100) // x100
	{
		adcCh[HDC_HUMID].Value = 100; // x100
	}
}

HAL_StatusTypeDef HDC_INIT()
{
	HAL_StatusTypeDef i2cStt = HAL_OK;

	//Soft Reset
	i2cStt = HDC_WriteReg(HDC_REG_RESET_CR, (0b1<<7) | (0b000<<4) | (0b0<<3) | (0b0<<2) | (0b0<<1) | (0b0));
	HAL_Delay(10);

	// Auto 2HZ, heater off, DR pin dis, active low, level sensitive
	i2cStt = HDC_WriteReg(HDC_REG_RESET_CR, (0b0<<7) | (0b110<<4) | (0b0<<3) | (0b0<<2) | (0b0<<1) | (0b0));

	// start measurement
	i2cStt = HDC_WriteReg(HDC_REG_MODE_CR, 0x01);

	return i2cStt;
}

HAL_StatusTypeDef HDC_WriteReg(uint8_t addr, uint8_t data)
{
	HAL_StatusTypeDef i2cStt = HAL_OK;
	uint8_t i2cTxBuffer[2];

	while(HAL_I2C_GetState(hi2cx) == HAL_I2C_STATE_BUSY); //HAL_I2C_STATE_READY

	i2cTxBuffer[0] = addr;
	i2cTxBuffer[1] = data;

	// HDCI2CTxBuf[0] = regAddr;
	// HDCI2CTxBuf[1] = data;

	i2cStt = HAL_I2C_Master_Transmit(hi2cx, HDC_ADDR << 1, i2cTxBuffer, 2, 100);
	
	return i2cStt;
}

HAL_StatusTypeDef HDC_ReadReg(uint8_t addr, uint8_t* data)
{
	HAL_StatusTypeDef i2cStt = HAL_OK;

	while(HAL_I2C_GetState(hi2cx) == HAL_I2C_STATE_BUSY); 
	i2cStt = HAL_I2C_Master_Transmit(hi2cx, HDC_ADDR << 1, &addr, 1, 100);

	while(HAL_I2C_GetState(hi2cx) == HAL_I2C_STATE_BUSY); 
	i2cStt = HAL_I2C_Master_Receive(hi2cx, HDC_ADDR << 1, data, 1, 100);

	return i2cStt;
}

HAL_StatusTypeDef HDC_GetData(int16_t* temperature, int16_t* humidity)
{
	HAL_StatusTypeDef i2cStt = HAL_OK;
	uint8_t i2cTxBuffer = HDC_REG_TEMP_L;
	uint8_t i2cRxBuffer[4];

	i2cTxBuffer = HDC_REG_TEMP_L;
	i2cStt = HAL_I2C_Master_Transmit(hi2cx, HDC_ADDR << 1, &i2cTxBuffer, 1, 100);
//	HAL_Delay(1);

	i2cStt = HAL_I2C_Master_Receive(hi2cx, HDC_ADDR << 1, i2cRxBuffer, 4, 100);
//	HAL_Delay(1);

	*temperature = (int16_t)((int32_t)(((uint16_t)i2cRxBuffer[1] << 8) + i2cRxBuffer[0]) * 165 * 100 / 0xFFFF - 40 * 100); // Not x100
	*humidity = (int16_t)((int32_t)(((uint16_t)i2cRxBuffer[3] << 8) + i2cRxBuffer[2]) * 100 / 0xFFFF); // x100

	return i2cStt;
}

void ADS_Chip_HardwareReset(void)
{
    /* 1) 주변장치 안전 정지 (짧게) */
    __disable_irq();           // 짧게만 사용: IRQ 꼬임 방지
    ANA_ADC_Stop();            // ADC 샘플링 / TIM / DMA 정지 (프로젝트 내 함수)
    ANA_ADS_Stop();            // ADS 관련 TIM/SPI/DMA 정지 (프로젝트 내 함수)
    __enable_irq();

    /* 2) 안정화 짧게 대기 (1ms) */
    HAL_Delay(1);


    HAL_GPIO_WritePin(ADS_NRST_GPIO_Port, ADS_NRST_Pin, GPIO_PIN_RESET);
    HAL_Delay(20);    // 데이터시트의 최소 reset hold time 참고
    HAL_GPIO_WritePin(ADS_NRST_GPIO_Port, ADS_NRST_Pin, GPIO_PIN_SET);
    HAL_Delay(10);    // 안정화 지연

    /* 4) ADS/ADC 재초기화 (DMA/TIM 포함) */
    __disable_irq();
    ANA_ADS_Restart2();
    __enable_irq();
}

