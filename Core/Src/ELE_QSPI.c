#include "main.h"
#include "ELE_QSPI.h"


extern uint8_t CmdCplt, RxCplt, TxCplt, StatusMatch, TimeOut;

extern QSPI_HandleTypeDef hqspi;

QSPI_CommandTypeDef sCommand;


static void QSPI_WriteEnable(QSPI_HandleTypeDef *QSPIHandle);
static void QSPI_AutoPollingMemReady(QSPI_HandleTypeDef *QSPIHandle);
//static void QSPI_DummyCyclesCfg(QSPI_HandleTypeDef *QSPIHandle);


int16_t notflashBuf[2046] = {
		76,
		77,
		78,
		79,
		80,
		81,
		82,
		83,
		84,
		85,
		86,
		87,
		88,
		89,
		90,
		91,
		92,
		93,
		94,
		95,
		96,
		97,
		98,
		99,
		100,
		101,
		102,
		103,
		104,
		105,
		106,
		107,
		108,
		109,
		110,
		111,
		112,
		113,
		114,
		115,
		116,
		117,
		118,
		119,
		120,
		121,
		122,
		123,
		124,
		125,
		126,
		127,
		128,
		129,
		130,
		131,
		132,
		133,
		134,
		135,
		136,
		137,
		138,
		139,
		140,
		141,
		142,
		143,
		144,
		145,
		146,
		147,
		148,
		149,
		150,
		151,
		152,
		153,
		154,
		155,
		156,
		157,
		158,
		159,
		160,
		161,
		162,
		163,
		164,
		165,
		166,
		167,
		168,
		169,
		170,
		171,
		172,
		173,
		174,
		175,
		176,
		177,
		178,
		179,
		180,
		181,
		182,
		183,
		184,
		185,
		186,
		187,
		188,
		189,
		190,
		191,
		192,
		193,
		194,
		195,
		196,
		197,
		198,
		199,
		200,
		201,
		202,
		203,
		204,
		205,
		206,
		207,
		208,
		209,
		210,
		211,
		212,
		213,
		214,
		215,
		216,
		217,
		218,
		219,
		220,
		221,
		222,
		223,
		224,
		225,
		226,
		227,
		228,
		229,
		230,
		231,
		232,
		233,
		234,
		235,
		236,
		237,
		238,
		239,
		240,
		241,
		242,
		243,
		244,
		245,
		246,
		247,
		248,
		249,
		250,
		251,
		252,
		253,
		254,
		255,
		256,
		257,
		258,
		259,
		260,
		261,
		262,
		263,
		264,
		265,
		266,
		267,
		268,
		269,
		270,
		271,
		272,
		273,
		274,
		275,
		276,
		277,
		278,
		279,
		280,
		281,
		282,
		283,
		284,
		285,
		286,
		287,
		288,
		289,
		290,
		291,
		292,
		293,
		294,
		295,
		296,
		297,
		298,
		299,
		300,
		301,
		302,
		303,
		304,
		305,
		306,
		307,
		308,
		309,
		310,
		311,
		312,
		313,
		314,
		315,
		316,
		317,
		318,
		319,
		320,
		321,
		322,
		323,
		324,
		325,
		326,
		327,
		328,
		329,
		330,
		331,
		332,
		333,
		334,
		335,
		336,
		337,
		338,
		339,
		340,
		341,
		342,
		343,
		344,
		345,
		346,
		347,
		348,
		349,
		350,
		351,
		352,
		353,
		354,
		355,
		356,
		357,
		358,
		359,
		360,
		361,
		362,
		363,
		364,
		365,
		366,
		367,
		368,
		369,
		370,
		371,
		372,
		373,
		374,
		375,
		376,
		377,
		378,
		379,
		380,
		381,
		447,
		448,
		449,
		450,
		451,
		452,
		453,
		454,
		455,
		456,
		457,
		459,
		460,
		461,
		462,
		463,
		464,
		465,
		466,
		467,
		468,
		469,
		470,
		471,
		472,
		473,
		474,
		475,
		476,
		477,
		478,
		479,
		480,
		481,
		482,
		483,
		484,
		485,
		486,
		487,
		488,
		489,
		490,
		491,
		492,
		493,
		494,
		495,
		496,
		497,
		498,
		499,
		500,
		501,
		502,
		507,
		508,
		702,
		706,
		714,
		715,
		716,
		717,
		718,
		771,
		772,
		773,
		774,
		775,
		776,
		777,
		778,
		779,
		780,
		781,
		782,
		783,
		784,
		785,
		786,
		787,
		788,
		789,
		790,
		791,
		792,
		793,
		794,
		795,
		796,
		1107,
		1108,
		1109,
		1110,
		1111,
		1112,
		1113,
		1114,
		1115,
		1116,
		1117,
		1118,
		1119,
		1120,
		1121,
		1122,
		1123,
		1124,
		1125,
		1126,
		1299,
		1300,
		1301,
		1302,
		1303,
		1304,
		1305,
		1306,
		1307,
		1308,
		1309,
		1310,
		1311,
		1312,
		1313,
		1314,
		1318,
		1319,
		1320,
		1321,
		1326,
		1327,
		1328,
		1329,
		1330,
		1331,
		1332,
		1333,
		1334,
		1335,
		1336,
		1337,
		1338,
		1339,
		1340,
		1341,
		1342,
		1343,
		1344,
		1345,
		1346,
		1347,
		1348,
		1349,
		1350,
		1351,
		1352,
		1353,
		1354,
		1355,
		1356,
		1357,
		1358,
		1359,
		1360,
		1361,
		1362,
		1363,
		1364,
		1365,
		1366,
		1367,
		1368,
		1369,
		1370,
		1371,
		1372,
		1373,
		1374,
		1375,
		1376,
		1377,
		1378,
		1379,
		1380,
		1381,
		1382,
		1383,
		1384,
		1385,
		1386,
		1387,
		1388,
		1389,
		1390,
		1391,
		1392,
		1393,
		1394,
		1395,
		1396,
		1397,
		1398,
		1399,
		1400,
		1401,
		1402,
		1403,
		1404,
		1405,
		1406,
		1407,
		1408,
		1409,
		1410,
		1912,
		1913,
		1914,
		1915,
		1916,
		1917,
		1918,
		1925,
		1926,
		1927,
		1928,
		2045,
		2046,
		2047,
		-1,






};
void ELE_QSPI_Init()
{
	  sCommand.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
	  sCommand.AddressSize       = QSPI_ADDRESS_24_BITS;
	  sCommand.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
	  sCommand.DdrMode           = QSPI_DDR_MODE_DISABLE;
	  sCommand.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
	  sCommand.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

}

void ELE_QSPI_Erase(uint16_t address)
{
	 QSPI_WriteEnable(&hqspi);

	 sCommand.Instruction = SUBSECTOR_ERASE_CMD;
	 sCommand.AddressMode = QSPI_ADDRESS_1_LINE;
	 sCommand.Address     = address;
	 sCommand.DataMode    = QSPI_DATA_NONE;
	 sCommand.DummyCycles = 0;

	 if (HAL_QSPI_Command_IT(&hqspi, &sCommand) != HAL_OK)
	 {
	   Error_Handler();
	 }


	 ELE_AutoPollingMem();
}

void ELE_AutoPollingMem(void)
{
	 if(CmdCplt != 0)
	 {
	   CmdCplt = 0;
	   StatusMatch = 0;

	   /* Configure automatic polling mode to wait for end of erase ------- */
	   QSPI_AutoPollingMemReady(&hqspi);
	 }
}

void ELE_QSPI_Write(uint32_t address , uint8_t *aTxBuf, uint32_t Size)
{

	// ELE_QSPI_Erase(address);
//	 if(StatusMatch != 0)
	 {
//	   StatusMatch = 0;
//	   TxCplt = 0;
	   /* Enable write operations ----------------------------------------- */
	   QSPI_WriteEnable(&hqspi);

	   /* Writing Sequence ------------------------------------------------ */
	   sCommand.Instruction = QUAD_IN_FAST_PROG_CMD;
	   sCommand.AddressMode = QSPI_ADDRESS_1_LINE;
	   sCommand.DataMode    = QSPI_DATA_4_LINES;
	   sCommand.Address     = address;
	   sCommand.NbData      = Size;

	   if (HAL_QSPI_Command(&hqspi, &sCommand, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	   {
		 Error_Handler();
	   }

	   if (HAL_QSPI_Transmit_IT(&hqspi, aTxBuf) != HAL_OK)
	   {
		 Error_Handler();
	   }

	   QSPI_AutoPollingMemReady(&hqspi);
	 }
}

void ELE_QSPI_Read(uint32_t address, uint8_t *aRxBuf , uint32_t Size)
{
//	 if(StatusMatch != 0)
//	 {

	   StatusMatch = 0;
	   RxCplt = 0;
	   //QSPI_DummyCyclesCfg(&hqspi);
	   sCommand.AddressMode = QSPI_ADDRESS_1_LINE;
	   sCommand.DataMode    = QSPI_DATA_4_LINES;
	   sCommand.Address     = address;
	   sCommand.NbData      = Size;
	   sCommand.Instruction = QUAD_OUT_FAST_READ_CMD;
	   sCommand.DummyCycles = DUMMY_CLOCK_CYCLES_READ;

	   if (HAL_QSPI_Command(&hqspi, &sCommand, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
	   {
		 Error_Handler();
	   }

	   if (HAL_QSPI_Receive(&hqspi, aRxBuf , 10000) != HAL_OK)
	   {
		 Error_Handler();
	   }
	// }

}


//
static void QSPI_WriteEnable(QSPI_HandleTypeDef *QSPIHandle)
{
  QSPI_CommandTypeDef     sCommand;
  QSPI_AutoPollingTypeDef sConfig;

  /* Enable write operations ------------------------------------------ */
  sCommand.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  sCommand.Instruction       = WRITE_ENABLE_CMD;
  sCommand.AddressMode       = QSPI_ADDRESS_NONE;
  sCommand.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  sCommand.DataMode          = QSPI_DATA_NONE;
  sCommand.DummyCycles       = 0;
  sCommand.DdrMode           = QSPI_DDR_MODE_DISABLE;
  sCommand.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  sCommand.SIOOMode          = QSPI_SIOO_INST_EVERY_CMD;

  if (HAL_QSPI_Command(&hqspi, &sCommand, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }

  /* Configure automatic polling mode to wait for write enabling ---- */
  sConfig.Match           = 0x02;
  sConfig.Mask            = 0x02;
  sConfig.MatchMode       = QSPI_MATCH_MODE_AND;
  sConfig.StatusBytesSize = 1;
  sConfig.Interval        = 0x10;
  sConfig.AutomaticStop   = QSPI_AUTOMATIC_STOP_ENABLE;

  sCommand.Instruction    = READ_STATUS_REG_CMD;
  sCommand.DataMode       = QSPI_DATA_1_LINE;

  if (HAL_QSPI_AutoPolling(&hqspi, &sCommand, &sConfig, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  This function reads the SR of the memory and awaits the EOP.
  * @param  hqspi: QSPI handle
  * @retval None
  */
static void QSPI_AutoPollingMemReady(QSPI_HandleTypeDef *QSPIHandle)
{
  QSPI_CommandTypeDef     sCommand;
  QSPI_AutoPollingTypeDef sConfig;

  /* Configure automatic polling mode to wait for memory ready ------ */
  sCommand.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  sCommand.Instruction       = READ_STATUS_REG_CMD;
  sCommand.AddressMode       = QSPI_ADDRESS_NONE;
  sCommand.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  sCommand.DataMode          = QSPI_DATA_1_LINE;
  sCommand.DummyCycles       = 0;
  sCommand.DdrMode           = QSPI_DDR_MODE_DISABLE;
  sCommand.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  sCommand.SIOOMode         = QSPI_SIOO_INST_EVERY_CMD;

  sConfig.Match           = 0x00;
  sConfig.Mask            = 0x01;
  sConfig.MatchMode       = QSPI_MATCH_MODE_AND;
  sConfig.StatusBytesSize = 1;
  sConfig.Interval        = 0x10;
  sConfig.AutomaticStop   = QSPI_AUTOMATIC_STOP_ENABLE;

  if (HAL_QSPI_AutoPolling_IT(&hqspi, &sCommand, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief  This function configures the dummy cycles on memory side.
  * @param  hqspi: QSPI handle
  * @retval None
  */
//static void QSPI_DummyCyclesCfg(QSPI_HandleTypeDef *QSPIHandle)
//{
//  QSPI_CommandTypeDef sCommand;
//  uint8_t reg;
//
//  /* Read Volatile Configuration register --------------------------- */
//  sCommand.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
//  sCommand.Instruction       = READ_VOL_CFG_REG_CMD;
//  sCommand.AddressMode       = QSPI_ADDRESS_NONE;
//  sCommand.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
//  sCommand.DataMode          = QSPI_DATA_1_LINE;
//  sCommand.DummyCycles       = 0;
//  sCommand.DdrMode           = QSPI_DDR_MODE_DISABLE;
//  sCommand.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
//  sCommand.SIOOMode         = QSPI_SIOO_INST_EVERY_CMD;
//  sCommand.NbData            = 1;
//
//  if (HAL_QSPI_Command(&hqspi, &sCommand, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
//  {
//    Error_Handler();
//  }
//
//  if (HAL_QSPI_Receive(&hqspi, &reg, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
//  {
//    Error_Handler();
//  }
//
//  /* Enable write operations ---------------------------------------- */
//  QSPI_WriteEnable(&hqspi);
//
//  /* Write Volatile Configuration register (with new dummy cycles) -- */
//  sCommand.Instruction = WRITE_VOL_CFG_REG_CMD;
//  MODIFY_REG(reg, 0xF0, (DUMMY_CLOCK_CYCLES_READ_QUAD << POSITION_VAL(0xF0)));
//
//  if (HAL_QSPI_Command(&hqspi, &sCommand, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
//  {
//    Error_Handler();
//  }
//
//  if (HAL_QSPI_Transmit(&hqspi, &reg, HAL_QPSI_TIMEOUT_DEFAULT_VALUE) != HAL_OK)
//  {
//    Error_Handler();
//  }
//}
