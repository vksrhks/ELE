/*
 * EOCR_Function.c
 *
 *  Created on: 2019. 6. 17.
 *      Author: 017JSH
 */
#include "ELE_Analog.h"
#include "EOCR.h"
#include "main.h"
#include "Display.h"

extern int16_t AnalogRegister[512];
protect_buffer protectBuf[30];

extern Main_Register OSRegister[2048];
uint8_t fualtBuf[50];
uint8_t AlertBuf[9];
uint8_t invFlag = 0;
uint8_t reversCnt = 0;

float loadPercent = 0;
uint8_t statusCount = 0 , startflag = 0;


void Register_Write(void);
void MotorCheck(void)
{
	static int8_t MotorH = 0;
	static uint8_t preMotorStatus = Stopped;

	static int8_t MotorctnFlag = 0;


	if(OSRegister[OS_MOTOR_STATUS].value >= Starting)
	{

		if(MotorctnFlag == 0)
		{
			MotorctnFlag = 1;
			*OSRegister[OS_MTR_CNT_Starts].addr = *OSRegister[OS_MTR_CNT_Starts].addr + 1;
			Register_Write();

		}
		if(MotorH > 60)
		{
			OSRegister[OS_MTR_LIFE_Min].value = OSRegister[OS_MTR_LIFE_Min].value + 1;
			MotorH = 0;
		}

		if(OSRegister[OS_MTR_LIFE_Min].value > 60)
		{
			*OSRegister[OS_MTR_LIFE_Hrs].addr = *OSRegister[OS_MTR_LIFE_Hrs].addr + 1;
			*OSRegister[OS_Remap_15].addr = *OSRegister[OS_Remap_15].addr + 1;
			OSRegister[OS_MTR_LIFE_Min].value = 0;
			Register_Write();
		}

		if(*OSRegister[OS_MTR_LIFE_Hrs].addr > 24)
		{
			*OSRegister[OS_MTR_LIFE_Days].addr = *OSRegister[OS_MTR_LIFE_Days].addr + 1;
			*OSRegister[OS_MTR_LIFE_Hrs].addr = 0;

		}

		MotorH++;

		preMotorStatus = Running;
	}

	if(preMotorStatus == Running && OSRegister[OS_MOTOR_STATUS].value == Stopped)
	{
		MotorctnFlag= 0;
		preMotorStatus = Stopped;
		*OSRegister[OS_Remap_15].addr = 0;
	}
}
void EFCheck(void)
{
	int16_t EFBuf = 0;
	int16_t Zbuf[2] = {0};
	int16_t shortBuf[3] = {0};
	int16_t maxCurrent = 0 , minCurrent = 0;

	for(uint8_t i = 0 ; i < 2 ; i ++)
	{

		if(*OSRegister[OS_EF_InEX].addr == 1 )
		{
			Zbuf[i] = *OSRegister[OS_inZ_HS0 + i].addr;
		}
		else
		{
			Zbuf[i] = *OSRegister[OS_exZ_HS0 + i].addr;
		}
	}

	for(uint8_t i = 0; i < 3 ; i ++)
	{
		uint32_t temp = 0;
		for(uint8_t j = 0 ; j < 2 ; j ++)
		{
			temp += (uint32_t)*OSRegister[OS_R_HS0 + (i * 2 + j)].addr;
		}
		shortBuf[i] = (uint16_t)(temp / 2);
	}

	EFBuf = (int16_t)((Zbuf[0] + Zbuf[1])/2);


	minCurrent = shortBuf[0];
	maxCurrent = shortBuf[0];

	if(*OSRegister[OS_PHASES_Nbr].addr == 0 )
	{
		if(maxCurrent < shortBuf[2])
		{
			maxCurrent =  shortBuf[2];
		}
		if(minCurrent > shortBuf[2])
		{
			minCurrent =  shortBuf[2];
		}
	}
	else
	{
		for(uint8_t i = 0 ; i < 2 ; i++)
		{
			if(maxCurrent < shortBuf[i + 1])
			{
				maxCurrent =  shortBuf[i + 1];
			}
			if(minCurrent > shortBuf[i + 1])
			{
				minCurrent =  shortBuf[i + 1];
			}
		}
	}

	if(maxCurrent >= wt[THRES_Threshold].setValue)
	{
		if(EFBuf > (wt[EF_Threshold].setValue)
				&& wt[EF_Threshold].setValue > wt[EF_Threshold].min)
		{
			if(protectBuf[PTT_EF].Duration >= wt[EF_Duration].setValue - 2 || *OSRegister[OS_YD_OnOff].addr == 1)
			{
				OSRegister[OS_EF_FAULT].value= ERR;  //EF data for Overload
				*OSRegister[OS_IL1].addr = shortBuf[0];
				*OSRegister[OS_IL2].addr = shortBuf[1];
				*OSRegister[OS_IL3].addr = shortBuf[2];
				*OSRegister[OS_Current_AVG].addr = (shortBuf[0] + shortBuf[0] + shortBuf[0]) / 3;
				*OSRegister[OS_Current_MAX].addr = maxCurrent;
				*OSRegister[OS_Current_MIN].addr = minCurrent;
				wt[IZ].setValue = EFBuf;
			}
			else
			{
				protectBuf[PTT_EF].Duration++;
			}

		}
		else
		{
			protectBuf[PTT_EF].Duration = 0;
			OSRegister[OS_EF_FAULT].value= noERR;
		}

		if(maxCurrent > (wt[SHORT_Threshold].setValue)
				&& wt[SHORT_Threshold].setValue > wt[SHORT_Threshold].min)
		{
			if(protectBuf[PTT_SC].Duration >= wt[SHORT_Duration].setValue - 2 || *OSRegister[OS_YD_OnOff].addr == 1)
			{
				OSRegister[OS_SC_FAULT].value= ERR;

				*OSRegister[OS_IL1].addr = shortBuf[0];
				*OSRegister[OS_IL2].addr = shortBuf[1];
				*OSRegister[OS_IL3].addr = shortBuf[2];
				*OSRegister[OS_Current_AVG].addr = (shortBuf[0] + shortBuf[0] + shortBuf[0]) / 3;
				*OSRegister[OS_Current_MAX].addr = maxCurrent;
				*OSRegister[OS_Current_MIN].addr = minCurrent;
				wt[IZ].setValue = EFBuf;
			}
			else
			{
				protectBuf[PTT_SC].Duration++;
			}

		}
		else
		{
			protectBuf[PTT_SC].Duration = 0;
			OSRegister[OS_SC_FAULT].value= noERR;

		}
	}
}
void CurrentCheck(void)
{
	int16_t cur[3] = {0};
	int16_t maxCurrent = cur[0];
	int16_t minCurrent = cur[0];
	int16_t avgCurrent;
	int16_t Zbuf = 0;
	float unBalanceRate;
	int16_t OC_Target;
	static int16_t firstTime = 0;;

	uint8_t sfilter;
	for(uint8_t i = 0; i < 3 ; i ++) // Current ADC Read
	{
		uint32_t temp = 0;
		for(uint8_t j = 0 ; j < 3 ; j ++)
		{

			temp += (uint32_t)*OSRegister[OS_I1_NUM0 + (i * 6 + j)].addr;

		}
		cur[i] = (uint16_t)(temp / 3);
	}
	uint32_t temp = 0;
	for(uint8_t j = 0 ; j < 3 ; j ++)
	{
		if(*OSRegister[OS_EF_InEX].addr == 1 ) //Z ADC Read
		{
			temp += *OSRegister[OS_inZ_NUM0 + j].addr;
		}
		else
		{
			temp += *OSRegister[OS_exZ_NUM0 + j].addr;
		}
	}
	Zbuf =	(float)temp / 3;

	minCurrent = cur[0];
	maxCurrent = cur[0];

	if(*OSRegister[OS_PHASES_Nbr].addr == 0 ) // MAX MIN Value
	{
		if(maxCurrent < cur[2])
		{
			maxCurrent =  cur[2];
		}
		if(minCurrent > cur[2])
		{
			minCurrent =  cur[2];
		}
	}
	else
	{

		for(uint8_t i = 0 ; i < 2 ; i++)
		{
			if(maxCurrent < cur[i + 1])
			{
				maxCurrent =  cur[i + 1];
			}
			if(minCurrent > cur[i + 1])
			{
				minCurrent =  cur[i + 1];
			}
		}
	}
	avgCurrent = (uint16_t)((uint32_t)(cur[0] + cur[1] + cur[2]) / 3);


	if(*OSRegister[OS_CT_Denom].addr >= 80) //hysteresis Check
	{
		sfilter = 1;
	}
	else
	{
		sfilter  = 5;
	}

	if(avgCurrent != 0)
	{
		unBalanceRate = ((float)(maxCurrent - minCurrent) / avgCurrent) * 10000;
	}

	if((maxCurrent > wt[THRES_Threshold].setValue ) || ((maxCurrent  > ( wt[THRES_Threshold].setValue) - sfilter) && statusCount > 0)) //Thres Current Check
	{
		if(statusCount <= (wt[DELAY_Duration].setValue) / 5 ) //Starting time check
		{
			statusCount ++;
			OSRegister[OS_MOTOR_STATUS].value = Starting;
			firstTime = wt[REV_OnOff].setValue;
			if(firstTime < wt[VREV_OnOff].setValue) firstTime = wt[VREV_OnOff].setValue;
			startflag = 0;

		}
		else
		{
			OSRegister[OS_MOTOR_STATUS].value = Running;
		}

		if(*OSRegister[OS_PHASES_Nbr].addr >= 1 && reversCnt <= firstTime / 5) // Reverse Check
		{
			if(*OSRegister[OS_Reverse_I].addr > 1 && *OSRegister[OS_REV_ONOFF].addr > 0)
			{
				if(protectBuf[PTT_RevI].Duration >= (wt[REV_OnOff].setValue / 5))
				{
					*OSRegister[OS_Rev_I_FAULT].addr = ERR;
				}
				else
				{
					protectBuf[PTT_RevI].Duration ++;
				}
			}
			else
			{
				protectBuf[PTT_RevI].Duration  = 0;
				*OSRegister[OS_Rev_I_FAULT].addr = noERR;
			}


			if(*OSRegister[OS_Reverse_V].addr > 1 && *OSRegister[OS_V_REV_STATUS].addr > 0)
			{
				if(protectBuf[PTT_RevV].Duration >= (wt[VREV_OnOff].setValue / 5))
				{
					*OSRegister[OS_Rev_V_FAULT].addr = ERR;
				}
				else
				{
					protectBuf[PTT_RevV].Duration ++;
				}
			}
			else
			{
				protectBuf[PTT_RevV].Duration = 0;
				*OSRegister[OS_Rev_V_FAULT].addr = noERR;
			}
		}


		if(reversCnt > firstTime / 5)
		{
			protectBuf[PTT_RevV].Duration = 0;
			protectBuf[PTT_RevI].Duration = 0;
		}
		else reversCnt ++;


	}
	else
	{
		if(startflag == 0)
		{
			for(uint8_t i  = 0 ; i < 20 ; i ++)
			{
				protectBuf[i].Duration = 0;
			}
			startflag = 1;
		}
		OSRegister[OS_MOTOR_STATUS].value = Stopped;
		reversCnt = 0;
		DISP_Write_Release();
		statusCount = 0;
		wt[IR].setValue = 0;
		wt[IS].setValue = 0;
		wt[IT].setValue = 0;

	}

	*OSRegister[OS_IL1].addr = cur[0];
	*OSRegister[OS_IL2].addr = cur[1];
	*OSRegister[OS_IL3].addr = cur[2];
	*OSRegister[OS_Current_AVG].addr = avgCurrent;
	*OSRegister[OS_Current_MAX].addr = maxCurrent;
	*OSRegister[OS_Current_MIN].addr = minCurrent;
	*OSRegister[OS_CurrentUB].addr = unBalanceRate;


	if(*OSRegister[OS_OC_STATUS].addr >= 1)			//inverseion On off check
	{
		if(*OSRegister[OS_INV_Threshold].addr > wt[INV_Threshold].min)
		{
			inversionCurve(*OSRegister[OS_INV_Threshold].addr, *OSRegister[OS_INV_CLASS].addr, maxCurrent);  // Inversion Function
		}
		wt[LOAD_I].setValue= (int16_t) (((float) maxCurrent / (*OSRegister[OS_INV_Threshold].addr) ) * 10000);;
		OC_Target = *OSRegister[OS_INV_Threshold].addr;
	}
	else
	{

		wt[LOAD_I].setValue= (int16_t) (((float) maxCurrent / (wt[DEF_Threshold].setValue) ) * 10000);;
		OC_Target = wt[DEF_Threshold].setValue;
	}

	if(wt[EF_Threshold].setValue > wt[EF_Threshold].min)
	{
		wt[LOAD_Z].setValue = ((float)Zbuf /(wt[EF_Threshold].setValue) ) * 10000;
	}
	else
	{
		wt[LOAD_Z].setValue = 0;
	}

	wt[IZ].setValue = Zbuf;


	if(OSRegister[OS_MOTOR_STATUS].value != Stopped)
	{
		if(OSRegister[OS_MOTOR_STATUS].value == Starting)
		{
			//
			if((maxCurrent > (OC_Target * (float)wt[STALL_Threshold].setValue / 100)
					||(protectBuf[PTT_STALL].Duration > 0 && maxCurrent > (OC_Target * (float)wt[STALL_Threshold].setValue / 100) - sfilter) )
					&& wt[STALL_Threshold].setValue > wt[STALL_Threshold].min)
			{

				if(protectBuf[PTT_STALL].Duration >= (wt[STALL_Duration].setValue / 5) - 1|| *OSRegister[OS_YD_OnOff].addr == 1) //
				{
					OSRegister[OS_STALL_FAULT].value= ERR;
				}
				else
				{
					protectBuf[PTT_STALL].Duration++;
				}

			}
			else
			{
				protectBuf[PTT_STALL].Duration = 0;
				OSRegister[OS_STALL_FAULT].value= noERR;
			}

		}
		else //if(OSRegister[OS_MOTOR_STATUS].value == Running)
		{
			// Stall protection
			if(maxCurrent < OC_Target * wt[STALL_Threshold].setValue / 100)
			{
				protectBuf[PTT_STALL].Duration = 0;
				OSRegister[OS_STALL_FAULT].value= noERR;
			}

			if((maxCurrent  > OC_Target * (float)wt[JAM_Threshold].setValue / 100
					||(protectBuf[PTT_JAM].Duration > 0 && maxCurrent > (OC_Target * (float)wt[JAM_Threshold].setValue / 100) - sfilter) )
					&& wt[JAM_Threshold].setValue > wt[JAM_Threshold].min)
			{
				if(protectBuf[PTT_JAM].Duration >= (wt[JAM_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)

				{
					OSRegister[OS_JAM_FAULT].value= ERR;
				}
				else
				{
					protectBuf[PTT_JAM].Duration++;
				}

			}
			else{
				protectBuf[PTT_JAM].Duration = 0;
				OSRegister[OS_JAM_FAULT].value= noERR;
			}


			if(*OSRegister[OS_OC_STATUS].addr < 1)
			{
				if((maxCurrent > OC_Target
						||(protectBuf[PTT_OC].Duration > 0 && maxCurrent > OC_Target - sfilter)))
				{
					if(protectBuf[PTT_OC].Duration >= (wt[DEF_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
					{
						OSRegister[OS_OC_FAULT].value= ERR;
					}
					else
					{
						protectBuf[PTT_OC].Duration++;
					}
				}
				else{
					protectBuf[PTT_OC].Duration = 0;
					OSRegister[OS_OC_FAULT].value= noERR;
				}
			}
			if((minCurrent < wt[UC_Threshold].setValue
					||(protectBuf[PTT_UC].Duration > 0 && minCurrent < wt[UC_Threshold].setValue + 5))
					&& wt[UC_Threshold].setValue > wt[UC_Threshold].min && wt[ALR_OnOff].setValue != 2 && *OSRegister[OS_OC_STATUS].addr < 1)
			{

				if(protectBuf[PTT_UC].Duration >= wt[UC_Duration].setValue / 5 - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
				{
					OSRegister[OS_UC_FAULT].value= ERR;
				}
				else
				{
					protectBuf[PTT_UC].Duration++;
				}
			}
			else{
				protectBuf[PTT_UC].Duration = 0;
				OSRegister[OS_UC_FAULT].value= noERR;
			}
/*1phase, 3pahse */
			if((unBalanceRate > wt[UNB_Threshold].setValue * 100
					||(protectBuf[PTT_I_UB].Duration > 0 && unBalanceRate > (wt[UNB_Threshold].setValue * 100) - sfilter))
					&& wt[UNB_Threshold].setValue > wt[UNB_Threshold].min  && *OSRegister[OS_PHASES_Nbr].addr >= 1)
			{

				if(protectBuf[PTT_I_UB].Duration >= (wt[UNB_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
				{
					OSRegister[OS_IUB_FAULT].value = ERR;
				}
				else
				{
					protectBuf[PTT_I_UB].Duration++;
				}
			}
			else {
				protectBuf[PTT_I_UB].Duration = 0;
				OSRegister[OS_IUB_FAULT].value= noERR;
			}

			if((minCurrent < wt[THRES_Threshold].setValue
					||(protectBuf[PTT_I_PL].Duration > 0 && minCurrent < wt[THRES_Threshold].setValue + sfilter))
					&& wt[PL_OnOff].setValue > wt[PL_OnOff].min  && *OSRegister[OS_PHASES_Nbr].addr >= 1)
			{
				if(protectBuf[PTT_I_PL].Duration >= (wt[PL_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
				{
					OSRegister[OS_IPL_FAULT].value= ERR;
					for(uint8_t i = 0; i<3; i ++)
					{
						if(minCurrent >= cur[i])
						{
							*OSRegister[OS_STATUS_PLI].addr = i + 1;
							break;
						}
					}
				}
				else
				{
					protectBuf[PTT_I_PL].Duration++;
				}
			}
			else{
				OSRegister[OS_IPL_FAULT].value= noERR;
				protectBuf[PTT_I_PL].Duration = 0;
				*OSRegister[OS_STATUS_PLI].addr = 0;
			}


		}
	}



}

void VoltageCheck(void)
{
	int16_t vol[3] = {0};
	int16_t rmsBuf[3][6] = {0};
	uint8_t cntNum = 0;

	int16_t maxVoltage = vol[0];
	int16_t minVoltage = vol[0];
	int16_t average = 0;
	int16_t unBalanceRate = 0;


	for(uint8_t i = 0; i < 3 ; i ++)
	{
		for(uint8_t j = 0 ; j < 6 ; j ++)
		{
				//rmsBuf[i][j] =*((int32_t*)(&OSRegister[OS_L12_NUM0_LSB + (cntNum *(sizeof(Main_Register) * 2))].value));
				rmsBuf[i][j]  = *OSRegister[OS_L12_NUM0 + cntNum].addr;
				cntNum ++;
		}
	}
	vol[0] = (int16_t)((rmsBuf[0][0] + rmsBuf[0][1] + rmsBuf[0][2])/ 3);
	vol[1] = (int16_t)((rmsBuf[1][0] + rmsBuf[1][1] + rmsBuf[1][2])/ 3);
	vol[2] = (int16_t)((rmsBuf[2][0] + rmsBuf[2][1] + rmsBuf[2][2])/ 3);
	minVoltage = vol[0];
	maxVoltage = vol[0];
	if(*OSRegister[OS_PHASES_Nbr].addr == 0 )
	{
		minVoltage = vol[2];
		maxVoltage = vol[2];
	}
	else
	{
		for(uint8_t i = 0 ; i < 2 ; i++)
		{
			if(maxVoltage < vol[i + 1])
			{
				maxVoltage =  vol[i + 1];
			}
			if(minVoltage > vol[i + 1])
			{
				minVoltage =  vol[i + 1];
			}
		}
	}

	average = (vol[0] + vol[1] + vol[2]) / 3;

	if(average != 0 && *OSRegister[OS_PHASES_Nbr].addr > 0)
	{
		unBalanceRate = (((float)maxVoltage - (float)minVoltage) / (float)average * 100) * 100;
	}

	OSRegister[OS_Voltage_AVG].value = average;
	OSRegister[OS_Voltage_MAX].value = maxVoltage;
	OSRegister[OS_Voltage_MIN].value = minVoltage;
	wt[V_L12].setValue = vol[0];
	wt[V_L23].setValue = vol[1];
	wt[V_L31].setValue = vol[2];
	wt[LOAD_V].setValue = ((float)maxVoltage / (wt[V_Rated].setValue) ) * 10000;
	wt[V_un].setValue = unBalanceRate;

	if(maxVoltage >= 30)
	{
		if(((maxVoltage  > wt[OV_Threshold].setValue)
				||(protectBuf[PTT_OV].Duration > 0 && maxVoltage > wt[OV_Threshold].setValue - 5))
				&& wt[OV_Threshold].setValue > wt[OV_Threshold].min && wt[ALR_OnOff].setValue != 3)
		{
			if(protectBuf[PTT_OV].Duration >= (wt[OV_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
			{
				OSRegister[OS_OV_FAULT].value = ERR;
			}
			else
			{
				protectBuf[PTT_OV].Duration++;
			}

		}
		else{
			protectBuf[PTT_OV].Duration = 0;
			OSRegister[OS_OV_FAULT].value= noERR;
		}

		if(((minVoltage  < (wt[UV_Threshold].setValue))
				||(protectBuf[PTT_UV].Duration > 0 && wt[UV_Threshold].setValue + 5))
				&& wt[UV_Threshold].setValue > wt[UV_Threshold].min && wt[ALR_OnOff].setValue != 4)
		{
			if(protectBuf[PTT_UV].Duration >= wt[UV_Duration].setValue / 5 - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
			{
				OSRegister[OS_UV_FAULT].value = ERR;
			}
			else
			{
				protectBuf[PTT_UV].Duration++;
			}

		}
		else{
			protectBuf[PTT_UV].Duration = 0;
			OSRegister[OS_UV_FAULT].value = noERR;
		}

		if((minVoltage  < (wt[VPL_Threshold].setValue)
				||(protectBuf[PTT_V_PL].Duration > 0 && minVoltage <  (wt[VPL_Threshold].setValue ) + 5))
				&& wt[VPL_Threshold].setValue > wt[VPL_Threshold].min && *OSRegister[OS_PHASES_Nbr].addr >= 1)
		{
			if(protectBuf[PTT_V_PL].Duration >= (wt[VPL_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)

			{
				OSRegister[OS_VPL_FAULT].value = ERR;
				for(uint8_t i = 0; i<3; i ++)
				{
					if(minVoltage >= vol[i])
					{
						*OSRegister[OS_STATUS_PLV].addr = i + 1;
						break;
					}
				}
			}
			else
			{
				protectBuf[PTT_V_PL].Duration++;
			}

		}
		else{
			protectBuf[PTT_V_PL].Duration = 0;
			*OSRegister[OS_STATUS_PLV].addr = 0;
			OSRegister[OS_VPL_FAULT].value = noERR;
		}


		if((unBalanceRate  >  wt[VUNB_Threshold].setValue * 100
				||(protectBuf[PTT_V_UB].Duration > 0 && unBalanceRate >  (wt[VUNB_Threshold].setValue *100) - 5))
				&& wt[VUNB_Threshold].setValue > wt[VUNB_Threshold].min && *OSRegister[OS_PHASES_Nbr].addr >= 1)
		{
			if(protectBuf[PTT_V_UB].Duration >= (wt[VUNB_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
			{
				OSRegister[OS_VUB_FAULT].value = ERR;
			}
			else
			{
				protectBuf[PTT_V_UB].Duration++;
			}

		}
		else{
			protectBuf[PTT_V_UB].Duration = 0;
			OSRegister[OS_VUB_FAULT].value = noERR;
		}

		if( *OSRegister[OS_Freq].addr  > *OSRegister[OS_OF_FREQ].addr && wt[OF_Frequency].setValue > wt[OF_Frequency].min &&*OSRegister[OS_Freq].addr > 0  && *OSRegister[OS_Freq].addr < 121 )
		{
			if(protectBuf[PTT_OVF].Duration > (*OSRegister[OS_OF_Duration].addr * 20)|| *OSRegister[OS_YD_OnOff].addr == 1)
			{
				OSRegister[OS_OVF_FAULT].value = ERR;
			}
			else
			{
				protectBuf[PTT_OVF].Duration++;
			}
		}
		else
		{
			protectBuf[PTT_OVF].Duration = 0;
			OSRegister[OS_OVF_FAULT].value = noERR;
		}
	}
}

void powerCheck(void)
{
	int16_t pwr[4] = {0};
	int16_t rmsBuf[3][6] = {0};
	uint8_t cntNum = 0;
	for(uint8_t i = 0; i < 3 ; i ++)
	{
		for(uint8_t j = 0 ; j < 6 ; j ++)
		{
                //rmsBuf[i][j] =*((int32_t*)(&OSRegister[OS_P0_NUM0_LSB + (cntNum * (sizeof(Main_Register)* 2))].value ));
				rmsBuf[i][j]  = *OSRegister[OS_Active_NUM0 + cntNum].addr;
				cntNum ++;
		}
	}
	pwr[0] = (int16_t)((rmsBuf[0][0] + rmsBuf[0][1] + rmsBuf[0][2] )/ 3);
	pwr[1] = (int16_t)((rmsBuf[1][0] + rmsBuf[1][1] + rmsBuf[1][2])/ 3);
	pwr[2] = (int16_t)((rmsBuf[2][0] + rmsBuf[2][1] + rmsBuf[2][2])/ 3);

	wt[P_Active].setValue = pwr[0];
	wt[P_Appearance].setValue = pwr[1];
	wt[PF].setValue = pwr[2];
	int32_t loadPwr = ((float)pwr[0] / (wt[P_Rated].setValue ) )  * 10000;

	if(loadPwr >= 30000)
	{
		wt[LOAD_P].setValue = 30000;
	}
	else
	{
		wt[LOAD_P].setValue = loadPwr;
	}

	if(OSRegister[OS_MOTOR_STATUS].value == Running )
	{
		if(pwr[PTT_PWR]  * 100 > (wt[P_Rated].setValue * (float)wt[OP_Threshold].setValue)
				&& wt[OP_Threshold].setValue > wt[OP_Threshold].min)
		{
			if(protectBuf[PTT_OP].Duration >= (wt[OP_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
			{
				OSRegister[OS_OP_FAULT].value = ERR;
			}
			else
			{
				protectBuf[PTT_OP].Duration++;
			}

		}
		else{
			protectBuf[PTT_OP].Duration = 0;
			OSRegister[OS_OP_FAULT].value = noERR;
		}

		if(pwr[PTT_PWR] * 100 < (wt[P_Rated].setValue * (float)wt[UP_Threshold].setValue)
				&& wt[UP_Threshold].setValue > wt[UP_Threshold].min)
		{
			if(protectBuf[PTT_UP].Duration >= (wt[UP_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
			{
				OSRegister[OS_UP_FAULT].value = ERR;
			}
			else
			{
				protectBuf[PTT_UP].Duration++;
			}

		}
		else{
			protectBuf[PTT_UP].Duration = 0;
			OSRegister[OS_UP_FAULT].value = noERR;
		}

		if(pwr[PTT_PF]  > ( wt[HPF_Threshold].setValue)
				&& wt[HPF_Threshold].setValue > wt[HPF_Threshold].min)
		{
			if(protectBuf[PTT_OPF].Duration >= (wt[HPF_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
			{
				OSRegister[OS_OPF_FAULT].value = ERR;
			}
			else
			{
				protectBuf[PTT_OPF].Duration++;
			}

		}
		else{
			protectBuf[PTT_OPF].Duration = 0;
			OSRegister[OS_OPF_FAULT].value = noERR;
		}

		if(pwr[PTT_PF]  < ((float)wt[LPF_Threshold].setValue)
				&& wt[LPF_Threshold].setValue > wt[LPF_Threshold].min)
		{
			if(protectBuf[PTT_UPF].Duration >= (wt[LPF_Duration].setValue / 5) - 1 || *OSRegister[OS_YD_OnOff].addr == 1)
			{
				OSRegister[OS_UPF_FAULT].value = ERR;
			}
			else
			{
				protectBuf[PTT_UPF].Duration++;
			}

		}
		else{
			protectBuf[PTT_UPF].Duration = 0;
			OSRegister[OS_UPF_FAULT].value = noERR;
		}
	}
}

void AlertCheck(void)
{

	switch(*OSRegister[OS_ALR_STATUS].addr)
	{
	case ART_OFF:
		OSRegister[OS_RLY_ARM].value = noERR;
		break;
	case ART_OC:
		if(OSRegister[OS_MOTOR_STATUS].value == Running && (*OSRegister[OS_Current_MAX].addr > ((*OSRegister[OS_OC_Threshold].addr) * (float)wt[ALR_OverCurrent].setValue / 100)))
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else
		{
			OSRegister[OS_RLY_ARM].value = noERR;
		}

		break;
	case ART_UC:
		if(OSRegister[OS_MOTOR_STATUS].value == Running && *OSRegister[OS_Current_MIN].addr < wt[UC_Threshold].setValue
								&& wt[UC_Threshold].setValue > wt[UC_Threshold].min)
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else
		{
			OSRegister[OS_RLY_ARM].value = noERR;
		}

		break;
	case ART_OV:
		if(OSRegister[OS_MOTOR_STATUS].value == Running && (*OSRegister[OS_Voltage_MAX].addr  > (((float)wt[OV_Threshold].setValue / 100)))
														&& wt[OV_Threshold].setValue > wt[OV_Threshold].min)
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else
		{
			OSRegister[OS_RLY_ARM].value = noERR;
		}

		break;
	case ART_UV:

		if(OSRegister[OS_MOTOR_STATUS].value == Running && *OSRegister[OS_Voltage_MIN].addr  < (((float)wt[UV_Threshold].setValue / 100))
														&& wt[UV_Threshold].setValue > wt[UV_Threshold].min)
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else
		{
			OSRegister[OS_RLY_ARM].value = noERR;
		}
		break;
	case ART_TEMP:
		if((*OSRegister[OS_ADC_TEMP].addr > wt[ALR_TempOver].setValue) || *OSRegister[OS_ADC_TEMP].addr < wt[ALR_TempUnder].setValue)
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else if((*OSRegister[OS_ADC_TEMP].addr < wt[ALR_TempOver].setValue - 50) && *OSRegister[OS_ADC_TEMP].addr > wt[ALR_TempUnder].setValue + 50)
		{
			OSRegister[OS_RLY_ARM].value = noERR;
		}
		break;
	case ART_HUMID:
		if((*OSRegister[OS_ADC_HUMI].addr > wt[ALR_HumidOver].setValue) || *OSRegister[OS_ADC_HUMI].addr < wt[ALR_HumidUnder].setValue)
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else if((*OSRegister[OS_ADC_HUMI].addr < wt[ALR_HumidOver].setValue - 50) && *OSRegister[OS_ADC_HUMI].addr > wt[ALR_HumidUnder].setValue + 50)
		{
			OSRegister[OS_RLY_ARM].value = noERR;
		}
		break;
	case ART_PT100:
		if((*OSRegister[OS_PT_TEMP].addr > wt[ALR_PT100Over].setValue) || *OSRegister[OS_PT_TEMP].addr < wt[ALR_PT100Under].setValue)
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else if((*OSRegister[OS_PT_TEMP].addr < wt[ALR_PT100Over].setValue - 50) && *OSRegister[OS_PT_TEMP].addr > wt[ALR_PT100Under].setValue + 50)
		{
			OSRegister[OS_RLY_ARM].value = noERR;
		}
		break;
	case ART_420A:
		if((*OSRegister[OS_AI0].addr > wt[ALR_CurrentLoop0Over].setValue))
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else if((*OSRegister[OS_AI0].addr < wt[ALR_CurrentLoop0Over].setValue - 50))
		{
			OSRegister[OS_RLY_ARM].value = noERR;
		}
		break;
	case ART_420B:
		if((*OSRegister[OS_AI1].addr > wt[ALR_CurrentLoop1Over].setValue))
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else if((*OSRegister[OS_AI1].addr < wt[ALR_CurrentLoop1Over].setValue - 50))
		{
			OSRegister[OS_RLY_ARM].value = noERR;
		}
		break;
	case ART_HARMONIC:
		switch(*OSRegister[OS_ALR_HarmonicTarget].addr)
		{
		case 0:
			if(*OSRegister[OS_Harmonic_I0 + (*OSRegister[OS_ALR_HarmonicOder].addr)].addr >= *OSRegister[OS_ALR_HarmonicPercent].addr)
			{
				OSRegister[OS_RLY_ARM].value = ERR;
			}
			else
			{
				OSRegister[OS_RLY_ARM].value = noERR;
			}
			break;
		case 1:
			if(*OSRegister[OS_Harmonic_V0 + *OSRegister[OS_ALR_HarmonicOder].addr].addr >= *OSRegister[OS_ALR_HarmonicPercent].addr)
			{
				OSRegister[OS_RLY_ARM].value = ERR;
			}
			else
			{
				OSRegister[OS_RLY_ARM].value = noERR;
			}
			break;
		case 2:
			if(*OSRegister[OS_Harmonic_Z0 + *OSRegister[OS_ALR_HarmonicOder].addr].addr >= *OSRegister[OS_ALR_HarmonicPercent].addr)
			{
				OSRegister[OS_RLY_ARM].value = ERR;
			}
			else
			{
				OSRegister[OS_RLY_ARM].value = noERR;
			}
			break;
		}
		break;
	case ART_MOTOR_LIFE:
		if(*OSRegister[OS_MTR_LIFE_Days].addr > wt[ALR_MotorDays].setValue)
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else if(*OSRegister[OS_MTR_CNT_Starts].addr > wt[ALR_MotorCountOfRun].setValue)
		{
			OSRegister[OS_RLY_ARM].value = ERR;
		}
		else
		{
			OSRegister[OS_RLY_ARM].value = noERR;
		}
		break;
	default:
		//OSRegister[OS_RLY_ARM].value = noERR;
		break;

	}
}

void inversionCurve(int16_t Threshold, int16_t class , int16_t rms)
{
	float prePercent = 0;
	static float inversioncnt = 0 , curLoadPercent = 0;
	static float Equation;
	static float inversionTimes;
	static uint32_t  ctcCount = 216000; // count Thermal Cpa.
	float tempBufs;

	if(rms > Threshold) //overload Check
	{
		if( invFlag == 0 )
		{
			if(*OSRegister[OS_OC_STATUS].addr == 2) //Thermal Cpa check
			{
				ctcCount = (float)ctcCount/1200;
				prePercent = 7.8/ (ctcCount + 7.5) - 0.04;
				if(prePercent < 0) prePercent = 0;
				ctcCount = 0;
				loadPercent = 0 ;
			}
			else
			{
				loadPercent = 0;
			}
			OSRegister[OS_MOTOR_STATUS].value = Overloading;
			invFlag = 1;
		}

		inversionTimes = (float)rms/ Threshold;

		Equation = (float)(87.4 * class) / (inversionTimes * inversionTimes -1) * 20;

		inversioncnt = Equation * loadPercent ;

		inversioncnt ++;


		loadPercent = prePercent + ((float)inversioncnt / Equation );
		curLoadPercent = loadPercent;
		if(loadPercent >= 0.99)
		{
			OSRegister[OS_OC_FAULT].value= ERR;
		}

	}
	else
	{
		if(*OSRegister[OS_OC_STATUS].addr == 2)//Thermal Cpa check
		{
			if(invFlag == 1)
			{
				tempBufs = (7.8 / (curLoadPercent) + 0.04) - 7.5;

				ctcCount = tempBufs * 1200;
				invFlag = 0;
				inversioncnt = 0;
			}


			if(*OSRegister[OS_MOTOR_STATUS].addr == Stopped)
			{
				if(ctcCount < 216000)
				{
					ctcCount ++;
				}
				else
				{
					ctcCount = 216000;
				}
			}
			else
			{
				if(ctcCount < 30000)
				{
					ctcCount ++;
				}
				else
				{
					ctcCount = 30000;
				}
			}

		}
		else
		{
			invFlag = 0;
			inversioncnt = 0;
		}

	}
}
