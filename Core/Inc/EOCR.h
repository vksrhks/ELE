/*
 * EOCR.h
 *
 *  Created on: Mar 12, 2020
 *      Author: 017JSH
 */

#ifndef INC_EOCR_H_
#define INC_EOCR_H_
#include "main.h"

typedef enum
{
	LOGIC_END = 0,
	LOGIC_AND,
	LOGIC_OR,
	LOGIC_NOR,
	LOGIC_NAND,
	LOGIC_Timer,

}LogicCode;
typedef enum
{
	INPUT_IO0 = 0,
	INPUT_IO1,
	INPUT_RESULT0,
	INPUT_RESULT1,
	INPUT_RESULT2,
	INPUT_RESULT3,
	INPUT_RESULT4,
	INPUT_RESULT5,
	INPUT_RESULT6,
	INPUT_RESULT7,
	INPUT_RESULT8,
	INPUT_RESULT9,
	INPUT_RESULT10,
	INPUT_RESULT11,
	INPUT_RESULT12,
	INPUT_RESULT13,
	INPUT_RESULT14,
	INPUT_RESULT15,
	INPUT_RESULT16,
	INPUT_RESULT17,
	INPUT_RESULT18,
	INPUT_RESULT19

}InputCode;

typedef enum
{
	ART_OFF =0,
	ART_OC = 1,
	ART_UC,
	ART_OV,
	ART_UV,
	ART_TEMP,
	ART_HUMID,
	ART_PT100,
	ART_420A,
	ART_420B,
	ART_HARMONIC,
	ART_MOTOR_LIFE

} AlertCode;

typedef enum
{
	noERR = 0,
	ERR= 1
} errCode;
typedef enum
{

	PTT_OC = 1,
	PTT_UC,
	PTT_SC,
	PTT_I_PL,
	PTT_I_UB,
	PTT_STALL,
	PTT_JAM,
	PTT_EF,
	PTT_OV,
	PTT_UV,
	PTT_V_PL,
	PTT_V_UB,
	PTT_OVF,
	PTT_OP,
	PTT_UP,
	PTT_OPF,
	PTT_UPF,
	PTT_RevI,
	PTT_RevV,

	PTT_PWR = 0,
	PTT_VA = 1,
	PTT_PF = 2

} eocrFunction;
typedef enum
{
	Stopped = 0,
	Starting = 1,
	Running = 2,
	Overloading = 3,
	Relay_Tripped = 4,
	Relay_idle = 5

} eocrStatus;

typedef struct _EOCR_PROTECT
{
	uint16_t Threshold;
	uint16_t Duration;
	uint16_t cnt;
} protect_buffer;
typedef struct _EOCR_STRUCT
{
	float curRms[3];
	float volRms[3];
	uint8_t curErrBuf[6];
	uint8_t volErrBuf[6];
	eocrStatus status;

} eocr_ADCTypeDef;

void VoltageCheck(void);
void CurrentCheck(void);
void powerCheck(void);
void EFCheck(void);
void motorON(void);
void motorOFF(void);
void ReverseCheck(void);
void AlertCheck(void);
void inversionCurve(int16_t Threshold, int16_t class , int16_t rms);
#endif /* INC_EOCR_H_ */
