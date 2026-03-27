/*
 * ELE_analog.h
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

#ifndef INC_ELE_ANALOG_H_
#define INC_ELE_ANALOG_H_


//#include "main.h"
#include <stdbool.h>
#include "stm32f7xx_hal.h"
#include "math.h"
#include "arm_math.h"
#include "arm_const_structs.h"
#include "stdlib.h"
#include "cLCD.h"
#include "Display.h"


/* 
Defines 
*/

//ADS131M08//
//****************************************************************************
//
// Select the device variant to use...
//
//****************************************************************************

//#define ADS_3LINE_SPI
#define ADS_CHANNEL_COUNT (8)   // ADS131M04 -> 4 Channels

#if ((ADS_CHANNEL_COUNT < 1) || (ADS_CHANNEL_COUNT > 8))
    #error Invalid channel count configured in 'ads131m0x.h'.
#endif



//****************************************************************************
//
// Select the desired MODE register settings...
// NOTE: These settings will be enforced and not modifiable during runtime!
//
//****************************************************************************

/* Pick one (and only one) mode to use... */
//    #define ADS_WORD_LENGTH_16BIT_TRUNCATED
    #define ADS_WORD_LENGTH_24BIT
//    #define ADS_WORD_LENGTH_32BIT_SIGN_EXTEND
//    #define ADS_WORD_LENGTH_32BIT_ZERO_PADDED

/* Enable this define statement to use the DRDY pulse format... */
//    #define ADS_DRDY_FMT_PULSE

/* Enable this define statement to use CRC on DIN... */
    //#define ADS_ENABLE_CRC_IN

/* Select CRC type */
    #define ADS_CRC_CCITT
//    #define ADS_CRC_ANSI

/* Disable assertions when not in the CCS "Debug" configuration */
#ifndef _DEBUG
    #define NDEBUG
#endif


//
// Validation
//

// Throw an error if no WORD_LENGTH mode was selected above
#if !defined ADS_WORD_LENGTH_16BIT_TRUNCATED &&  \
    !defined ADS_WORD_LENGTH_24BIT && \
    !defined ADS_WORD_LENGTH_32BIT_SIGN_EXTEND && \
    !defined ADS_WORD_LENGTH_32BIT_ZERO_PADDED
#error Must define at least one WORD_LENGTH mode
#endif

// Throw an error if none or both CRC types are selected
#if !defined ADS_CRC_CCITT && !defined ADS_CRC_ANSI
#error Must define at least one CRC type
#endif
#if defined ADS_CRC_CCITT && defined ADS_CRC_ANSI
#error Must define only one CRC type
#endif



//****************************************************************************
//
// Constants
//
//****************************************************************************

#define ADS_NUM_REGISTERS                           ((uint8_t) 64)



//****************************************************************************
//
// SPI command opcodes
//
//****************************************************************************

#define ADS_OPCODE_NULL                             ((uint16_t) 0x0000)
#define ADS_OPCODE_RESET                            ((uint16_t) 0x0011)
#define ADS_OPCODE_RREG                             ((uint16_t) 0xA000)
#define ADS_OPCODE_WREG                             ((uint16_t) 0x6000)
#define ADS_OPCODE_STANDBY                          ((uint16_t) 0x0022)
#define ADS_OPCODE_WAKEUP                           ((uint16_t) 0x0033)
#define ADS_OPCODE_LOCK                             ((uint16_t) 0x0555)
#define ADS_OPCODE_UNLOCK                           ((uint16_t) 0x0655)
#define ADS_REPONSE_WREG							 ((uint16_t) 0x4000)



//****************************************************************************
//
// Register definitions
//
//****************************************************************************

/* NOTE: Whenever possible, macro names (defined below) were derived from
 * datasheet defined names; however, updates to documentation may cause
 * mismatches between names defined here in example code from those shown
 * in the device datasheet.
 */


/* Register 0x00 (ID) definition - READ ONLY
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                    RESERVED[3:0]                  |                    CHANCNT[3:0]                   |                                               REVID[7:0]                                              |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* ID register address & default value */
    #define ADS_ID_ADDRESS                                                      ((uint8_t)  0x00)
    #define ADS_ID_DEFAULT                                                      ((uint16_t) 0x2000 | (ADS_CHANNEL_COUNT << 8))  // NOTE: May change with future device revisions!

    /* RESERVED field mask */
    #define ADS_ID_RESERVED_MASK                                                ((uint16_t) 0xF000)

    /* CHANCNT field mask & values */
    #define ADS_ID_CHANCNT_MASK                                                 ((uint16_t) 0x0F00)
    #define ADS_ID_CHANCNT_4CH                                                  ((uint16_t) 0x0004 << 8)
    #define ADS_ID_CHANCNT_6CH                                                  ((uint16_t) 0x0006 << 8)
    #define ADS_ID_CHANCNT_8CH                                                  ((uint16_t) 0x0008 << 8)

    /* REVID field mask & values */
    #define ADS_ID_REVID_MASK                                                   ((uint16_t) 0x00FF)
    #define ADS_ID_REVID_REVA                                                   ((uint16_t) 0x0000 << 0)    // DEFAULT



/* Register 0x01 (STATUS) definition - READ ONLY
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |    LOCK    |  F_RESYNC  |   REG_MAP  |   CRC_ERR  |  CRC_TYPE  |    RESET   |       WLENGTH[1:0]      |    DRDY7   |    DRDY6   |    DRDY5   |    DRDY4   |    DRDY3   |    DRDY2   |    DRDY1   |    DRDY0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 *  NOTE 1: Bits 0 through 7 are hardware controlled. Reading these values multiple times may return different results.
 *  NOTE 2: Bits 0 through 4 are RESERVED on the ADS131M04. These bits will always read 0.
 */

    /* STATUS register address & default value */
    #define ADS_STATUS_ADDRESS                                                  ((uint8_t)  0x01)
    #define ADS_STATUS_DEFAULT                                                  ((uint16_t) 0x0500)

    /* LOCK field mask & values */
    #define ADS_STATUS_LOCK_MASK                                                ((uint16_t) 0x8000)
    #define ADS_STATUS_LOCK_UNLOCKED                                            ((uint16_t) 0x0000 << 15)   // DEFAULT
    #define ADS_STATUS_LOCK_LOCKED                                              ((uint16_t) 0x0001 << 15)

    /* F_RESYNC field mask & values */
    #define ADS_STATUS_F_RESYNC_MASK                                            ((uint16_t) 0x4000)
    #define ADS_STATUS_F_RESYNC_NO_FAULT                                        ((uint16_t) 0x0000 << 14)   // DEFAULT
    #define ADS_STATUS_F_RESYNC_FAULT                                           ((uint16_t) 0x0001 << 14)

    /* REG_MAP field mask & values */
    #define ADS_STATUS_REG_MAP_MASK                                             ((uint16_t) 0x2000)
    #define ADS_STATUS_REG_MAP_NO_CHANGE_CRC                                    ((uint16_t) 0x0000 << 13)   // DEFAULT
    #define ADS_STATUS_REG_MAP_CHANGED_CRC                                      ((uint16_t) 0x0001 << 13)

    /* CRC_ERR field mask & values */
    #define ADS_STATUS_CRC_ERR_MASK                                             ((uint16_t) 0x1000)
    #define ADS_STATUS_CRC_ERR_NO_CRC_ERROR                                     ((uint16_t) 0x0000 << 12)   // DEFAULT
    #define ADS_STATUS_CRC_ERR_INPUT_CRC_ERROR                                  ((uint16_t) 0x0001 << 12)

    /* CRC_TYPE field mask & values */
    #define ADS_STATUS_CRC_TYPE_MASK                                            ((uint16_t) 0x0800)
    #define ADS_STATUS_CRC_TYPE_16BIT_CCITT                                     ((uint16_t) 0x0000 << 11)   // DEFAULT
    #define ADS_STATUS_CRC_TYPE_16BIT_ANSI                                      ((uint16_t) 0x0001 << 11)

    /* RESET field mask & values */
    #define ADS_STATUS_RESET_MASK                                               ((uint16_t) 0x0400)
    #define ADS_STATUS_RESET_NO_RESET                                           ((uint16_t) 0x0000 << 10)
    #define ADS_STATUS_RESET_RESET_OCCURRED                                     ((uint16_t) 0x0001 << 10)   // DEFAULT

    /* WLENGTH field mask & values */
    #define ADS_STATUS_WLENGTH_MASK                                             ((uint16_t) 0x0300)
    #define ADS_STATUS_WLENGTH_16BIT                                            ((uint16_t) 0x0000 << 8)
    #define ADS_STATUS_WLENGTH_24BIT                                            ((uint16_t) 0x0001 << 8)    // DEFAULT
    #define ADS_STATUS_WLENGTH_32BIT_LSB_ZEROES                                 ((uint16_t) 0x0002 << 8)
    #define ADS_STATUS_WLENGTH_32BIT_MSB_SIGN_EXT                               ((uint16_t) 0x0003 << 8)

#if (ADS_CHANNEL_COUNT > 7)

    /* DRDY7 field mask & values */
    #define ADS_STATUS_DRDY7_MASK                                               ((uint16_t) 0x0080)
    #define ADS_STATUS_DRDY7_NO_NEW_DATA                                        ((uint16_t) 0x0000 << 7)
    #define ADS_STATUS_DRDY7_NEW_DATA                                           ((uint16_t) 0x0001 << 7)

#endif
#if (ADS_CHANNEL_COUNT > 6)

    /* DRDY6 field mask & values */
    #define ADS_STATUS_DRDY6_MASK                                               ((uint16_t) 0x0040)
    #define ADS_STATUS_DRDY6_NO_NEW_DATA                                        ((uint16_t) 0x0000 << 6)
    #define ADS_STATUS_DRDY6_NEW_DATA                                           ((uint16_t) 0x0001 << 6)

#endif
#if (ADS_CHANNEL_COUNT > 5)

    /* DRDY5 field mask & values */
    #define ADS_STATUS_DRDY5_MASK                                               ((uint16_t) 0x0020)
    #define ADS_STATUS_DRDY5_NO_NEW_DATA                                        ((uint16_t) 0x0000 << 5)
    #define ADS_STATUS_DRDY5_NEW_DATA                                           ((uint16_t) 0x0001 << 5)

#endif
#if (ADS_CHANNEL_COUNT > 4)

    /* DRDY4 field mask & values */
    #define ADS_STATUS_DRDY4_MASK                                               ((uint16_t) 0x0010)
    #define ADS_STATUS_DRDY4_NO_NEW_DATA                                        ((uint16_t) 0x0000 << 4)
    #define ADS_STATUS_DRDY4_NEW_DATA                                           ((uint16_t) 0x0001 << 4)

#endif
#if (ADS_CHANNEL_COUNT > 3)

    /* DRDY3 field mask & values */
    #define ADS_STATUS_DRDY3_MASK                                               ((uint16_t) 0x0008)
    #define ADS_STATUS_DRDY3_NO_NEW_DATA                                        ((uint16_t) 0x0000 << 3)
    #define ADS_STATUS_DRDY3_NEW_DATA                                           ((uint16_t) 0x0001 << 3)

#endif
#if (ADS_CHANNEL_COUNT > 2)

    /* DRDY2 field mask & values */
    #define ADS_STATUS_DRDY2_MASK                                               ((uint16_t) 0x0004)
    #define ADS_STATUS_DRDY2_NO_NEW_DATA                                        ((uint16_t) 0x0000 << 2)
    #define ADS_STATUS_DRDY2_NEW_DATA                                           ((uint16_t) 0x0001 << 2)

#endif
#if (ADS_CHANNEL_COUNT > 1)

    /* DRDY1 field mask & values */
    #define ADS_STATUS_DRDY1_MASK                                               ((uint16_t) 0x0002)
    #define ADS_STATUS_DRDY1_NO_NEW_DATA                                        ((uint16_t) 0x0000 << 1)
    #define ADS_STATUS_DRDY1_NEW_DATA                                           ((uint16_t) 0x0001 << 1)

#endif

    /* DRDY0 field mask & values */
    #define ADS_STATUS_DRDY0_MASK                                               ((uint16_t) 0x0001)
    #define ADS_STATUS_DRDY0_NO_NEW_DATA                                        ((uint16_t) 0x0000 << 0)
    #define ADS_STATUS_DRDY0_NEW_DATA                                           ((uint16_t) 0x0001 << 0)



/* Register 0x02 (MODE) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |      RESERVED0[1:0]     | REG_CRC_EN |  RX_CRC_EN |  CRC_TYPE  |    RESET   |       WLENGTH[1:0]      |             RESERVED1[2:0]           |   TIMEOUT  |       DRDY_SEL[1:0]     |  DRDY_HiZ  |  DRDY_FMT  |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* MODE register address & default value */
    #define ADS_MODE_ADDRESS                                                    ((uint8_t)  0x02)
    #define ADS_MODE_DEFAULT                                                    ((uint16_t) 0x0510)

    /* RESERVED0 field mask */
    #define ADS_MODE_RESERVED0_MASK                                             ((uint16_t) 0xC000)

    /* REG_CRC_EN field mask & values */
    #define ADS_MODE_REG_CRC_EN_MASK                                            ((uint16_t) 0x2000)
    #define ADS_MODE_REG_CRC_EN_DISABLED                                        ((uint16_t) 0x0000 << 13)   // DEFAULT
    #define ADS_MODE_REG_CRC_EN_ENABLED                                         ((uint16_t) 0x0001 << 13)

    /* RX_CRC_EN field mask & values */
    #define ADS_MODE_RX_CRC_EN_MASK                                             ((uint16_t) 0x1000)
    #define ADS_MODE_RX_CRC_EN_DISABLED                                         ((uint16_t) 0x0000 << 12)   // DEFAULT
    #define ADS_MODE_RX_CRC_EN_ENABLED                                          ((uint16_t) 0x0001 << 12)

    /* CRC_TYPE field mask & values */
    #define ADS_MODE_CRC_TYPE_MASK                                              ((uint16_t) 0x0800)
    #define ADS_MODE_CRC_TYPE_16BIT_CCITT                                       ((uint16_t) 0x0000 << 11)   // DEFAULT
    #define ADS_MODE_CRC_TYPE_16BIT_ANSI                                        ((uint16_t) 0x0001 << 11)

    /* RESET field mask & values */
    #define ADS_MODE_RESET_MASK                                                 ((uint16_t) 0x0400)
    #define ADS_MODE_RESET_NO_RESET                                             ((uint16_t) 0x0000 << 10)
    #define ADS_MODE_RESET_RESET_OCCURRED                                       ((uint16_t) 0x0001 << 10)   // DEFAULT

    /* WLENGTH field mask & values */
    #define ADS_MODE_WLENGTH_MASK                                               ((uint16_t) 0x0300)
    #define ADS_MODE_WLENGTH_16BIT                                              ((uint16_t) 0x0000 << 8)
    #define ADS_MODE_WLENGTH_24BIT                                              ((uint16_t) 0x0001 << 8)
    #define ADS_MODE_WLENGTH_32BIT_LSB_ZEROES                                   ((uint16_t) 0x0002 << 8)
    #define ADS_MODE_WLENGTH_32BIT_MSB_SIGN_EXT                                 ((uint16_t) 0x0003 << 8)

    /* RESERVED1 field mask */
    #define ADS_MODE_RESERVED1_MASK                                             ((uint16_t) 0x00E0)

    /* TIMEOUT field mask & values */
    #define ADS_MODE_TIMEOUT_MASK                                               ((uint16_t) 0x0010)
    #define ADS_MODE_TIMEOUT_DISABLED                                           ((uint16_t) 0x0000 << 4)
    #define ADS_MODE_TIMEOUT_ENABLED                                            ((uint16_t) 0x0001 << 4)    // DEFAULT

    /* DRDY_SEL field mask & values */
    #define ADS_MODE_DRDY_SEL_MASK                                              ((uint16_t) 0x000C)
    #define ADS_MODE_DRDY_SEL_MOST_LAGGING                                      ((uint16_t) 0x0000 << 2)    // DEFAULT
    #define ADS_MODE_DRDY_SEL_LOGIC_OR                                          ((uint16_t) 0x0001 << 2)
    #define ADS_MODE_DRDY_SEL_MOST_LEADING                                      ((uint16_t) 0x0002 << 2)    // Alternative value: ((uint16_t) 0x0003 << 2)

    /* DRDY_HiZ field mask & values */
    #define ADS_MODE_DRDY_HiZ_MASK                                              ((uint16_t) 0x0002)
    #define ADS_MODE_DRDY_HiZ_LOGIC_HIGH                                        ((uint16_t) 0x0000 << 1)    // DEFAULT
    #define ADS_MODE_DRDY_HiZ_HIGH_IMPEDANCE                                    ((uint16_t) 0x0001 << 1)

    /* DRDY_FMT field mask & values */
    #define ADS_MODE_DRDY_FMT_MASK                                              ((uint16_t) 0x0001)
    #define ADS_MODE_DRDY_FMT_LOGIC_LOW                                         ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_MODE_DRDY_FMT_NEG_PULSE_FIXED_WIDTH                             ((uint16_t) 0x0001 << 0)



/* Register 0x03 (CLOCK) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   CH7_EN   |   CH6_EN   |   CH5_EN   |   CH4_EN   |   CH3_EN   |   CH2_EN   |   CH1_EN   |   CH0_EN   |             RESERVED[2:0]            |               OSR[2:0]               |         PWR[1:0]        |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 *  NOTE 1: Bits 12 through 15 are RESERVED on the ADS131M04.
 */

    /* CLOCK register address & default value */
    #define ADS_CLOCK_ADDRESS                                                   ((uint8_t)  0x03)

    #if (ADS_CHANNEL_COUNT == 8)
    #define ADS_CLOCK_DEFAULT                                                   ((uint16_t) 0xFF0E)
    #endif
    #if (ADS_CHANNEL_COUNT == 7)
    #define ADS_CLOCK_DEFAULT                                                   ((uint16_t) 0x7F0E)
    #endif
    #if (ADS_CHANNEL_COUNT == 6)
    #define ADS_CLOCK_DEFAULT                                                   ((uint16_t) 0x3F0E)
    #endif
    #if (ADS_CHANNEL_COUNT == 5)
    #define ADS_CLOCK_DEFAULT                                                   ((uint16_t) 0x1F0E)
    #endif
    #if (ADS_CHANNEL_COUNT == 4)
    #define ADS_CLOCK_DEFAULT                                                   ((uint16_t) 0x0F0E)
    #endif
    #if (ADS_CHANNEL_COUNT == 3)
    #define ADS_CLOCK_DEFAULT                                                   ((uint16_t) 0x070E)
    #endif
    #if (ADS_CHANNEL_COUNT == 2)
    #define ADS_CLOCK_DEFAULT                                                   ((uint16_t) 0x030E)
    #endif
    #if (ADS_CHANNEL_COUNT == 1)
    #define ADS_CLOCK_DEFAULT                                                   ((uint16_t) 0x010E)
    #endif

#if (ADS_CHANNEL_COUNT > 7)

    /* CH7_EN field mask & values */
    #define ADS_CLOCK_CH7_EN_MASK                                               ((uint16_t) 0x8000)
    #define ADS_CLOCK_CH7_EN_DISABLED                                           ((uint16_t) 0x0000 << 15)
    #define ADS_CLOCK_CH7_EN_ENABLED                                            ((uint16_t) 0x0001 << 15)

#endif
#if (ADS_CHANNEL_COUNT > 6)

    /* CH6_EN field mask & values */
    #define ADS_CLOCK_CH6_EN_MASK                                               ((uint16_t) 0x4000)
    #define ADS_CLOCK_CH6_EN_DISABLED                                           ((uint16_t) 0x0000 << 14)
    #define ADS_CLOCK_CH6_EN_ENABLED                                            ((uint16_t) 0x0001 << 14)

#endif
#if (ADS_CHANNEL_COUNT > 5)

    /* CH5_EN field mask & values */
    #define ADS_CLOCK_CH5_EN_MASK                                               ((uint16_t) 0x2000)
    #define ADS_CLOCK_CH5_EN_DISABLED                                           ((uint16_t) 0x0000 << 13)
    #define ADS_CLOCK_CH5_EN_ENABLED                                            ((uint16_t) 0x0001 << 13)

#endif
#if (ADS_CHANNEL_COUNT > 4)

    /* CH4_EN field mask & values */
    #define ADS_CLOCK_CH4_EN_MASK                                               ((uint16_t) 0x1000)
    #define ADS_CLOCK_CH4_EN_DISABLED                                           ((uint16_t) 0x0000 << 12)
    #define ADS_CLOCK_CH4_EN_ENABLED                                            ((uint16_t) 0x0001 << 12)

#endif
#if (ADS_CHANNEL_COUNT > 3)

    /* CH3_EN field mask & values */
    #define ADS_CLOCK_CH3_EN_MASK                                               ((uint16_t) 0x0800)
    #define ADS_CLOCK_CH3_EN_DISABLED                                           ((uint16_t) 0x0000 << 11)
    #define ADS_CLOCK_CH3_EN_ENABLED                                            ((uint16_t) 0x0001 << 11)

#endif
#if (ADS_CHANNEL_COUNT > 2)

    /* CH2_EN field mask & values */
    #define ADS_CLOCK_CH2_EN_MASK                                               ((uint16_t) 0x0400)
    #define ADS_CLOCK_CH2_EN_DISABLED                                           ((uint16_t) 0x0000 << 10)
    #define ADS_CLOCK_CH2_EN_ENABLED                                            ((uint16_t) 0x0001 << 10)

#endif
#if (ADS_CHANNEL_COUNT > 1)

    /* CH1_EN field mask & values */
    #define ADS_CLOCK_CH1_EN_MASK                                               ((uint16_t) 0x0200)
    #define ADS_CLOCK_CH1_EN_DISABLED                                           ((uint16_t) 0x0000 << 9)
    #define ADS_CLOCK_CH1_EN_ENABLED                                            ((uint16_t) 0x0001 << 9)

#endif

    /* CH0_EN field mask & values */
    #define ADS_CLOCK_CH0_EN_MASK                                               ((uint16_t) 0x0100)
    #define ADS_CLOCK_CH0_EN_DISABLED                                           ((uint16_t) 0x0000 << 8)
    #define ADS_CLOCK_CH0_EN_ENABLED                                            ((uint16_t) 0x0001 << 8)    // DEFAULT

    /* RESERVED1 field mask */
    #define ADS_CLOCK_RESERVED_MASK                                             ((uint16_t) 0x00E0)

    /* OSR field mask & values */
    #define ADS_CLOCK_OSR_MASK                                                  ((uint16_t) 0x001C)
    #define ADS_CLOCK_OSR_128                                                   ((uint16_t) 0x0000 << 2)
    #define ADS_CLOCK_OSR_256                                                   ((uint16_t) 0x0001 << 2)
    #define ADS_CLOCK_OSR_512                                                   ((uint16_t) 0x0002 << 2)
    #define ADS_CLOCK_OSR_1024                                                  ((uint16_t) 0x0003 << 2)    // DEFAULT
    #define ADS_CLOCK_OSR_2048                                                  ((uint16_t) 0x0004 << 2)
    #define ADS_CLOCK_OSR_4096                                                  ((uint16_t) 0x0005 << 2)
    #define ADS_CLOCK_OSR_8192                                                  ((uint16_t) 0x0006 << 2)
    #define ADS_CLOCK_OSR_16384                                                 ((uint16_t) 0x0007 << 2)

    /* PWR field mask & values */
    #define ADS_CLOCK_PWR_MASK                                                  ((uint16_t) 0x0003)
    #define ADS_CLOCK_PWR_VLP                                                   ((uint16_t) 0x0000 << 0)
    #define ADS_CLOCK_PWR_LP                                                    ((uint16_t) 0x0001 << 0)
    #define ADS_CLOCK_PWR_HR                                                    ((uint16_t) 0x0002 << 0)     // DEFAULT, Alternative value: ((uint16_t) 0x0003 << 2)



/* Register 0x04 (GAIN1) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |  RESERVED0 |             PGAGAIN3[2:0]            |  RESERVED1 |             PGAGAIN2[2:0]            |  RESERVED2 |             PGAGAIN1[2:0]            |  RESERVED3 |             PGAGAIN0[2:0]            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* GAIN1 register address & default value */
    #define ADS_GAIN1_ADDRESS                                                   ((uint8_t)  0x04)
    #define ADS_GAIN1_DEFAULT                                                   ((uint16_t) 0x0000)

    /* RESERVED0 field mask & values */
    #define ADS_GAIN1_RESERVED0_MASK                                            ((uint16_t) 0x8000)

    /* PGAGAIN3 field mask & values */
    #define ADS_GAIN1_PGAGAIN3_MASK                                             ((uint16_t) 0x7000)
    #define ADS_GAIN1_PGAGAIN3_1                                                ((uint16_t) 0x0000 << 12)    // DEFAULT
    #define ADS_GAIN1_PGAGAIN3_2                                                ((uint16_t) 0x0001 << 12)
    #define ADS_GAIN1_PGAGAIN3_4                                                ((uint16_t) 0x0002 << 12)
    #define ADS_GAIN1_PGAGAIN3_8                                                ((uint16_t) 0x0003 << 12)
    #define ADS_GAIN1_PGAGAIN3_16                                               ((uint16_t) 0x0004 << 12)
    #define ADS_GAIN1_PGAGAIN3_32                                               ((uint16_t) 0x0005 << 12)
    #define ADS_GAIN1_PGAGAIN3_64                                               ((uint16_t) 0x0006 << 12)
    #define ADS_GAIN1_PGAGAIN3_128                                              ((uint16_t) 0x0007 << 12)

    /* RESERVED1 field mask & values */
    #define ADS_GAIN1_RESERVED1_MASK                                            ((uint16_t) 0x0800)

    /* PGAGAIN2 field mask & values */
    #define ADS_GAIN1_PGAGAIN2_MASK                                             ((uint16_t) 0x0700)
    #define ADS_GAIN1_PGAGAIN2_1                                                ((uint16_t) 0x0000 << 8)    // DEFAULT
    #define ADS_GAIN1_PGAGAIN2_2                                                ((uint16_t) 0x0001 << 8)
    #define ADS_GAIN1_PGAGAIN2_4                                                ((uint16_t) 0x0002 << 8)
    #define ADS_GAIN1_PGAGAIN2_8                                                ((uint16_t) 0x0003 << 8)
    #define ADS_GAIN1_PGAGAIN2_16                                               ((uint16_t) 0x0004 << 8)
    #define ADS_GAIN1_PGAGAIN2_32                                               ((uint16_t) 0x0005 << 8)
    #define ADS_GAIN1_PGAGAIN2_64                                               ((uint16_t) 0x0006 << 8)
    #define ADS_GAIN1_PGAGAIN2_128                                              ((uint16_t) 0x0007 << 8)

    /* RESERVED2 field mask & values */
    #define ADS_GAIN1_RESERVED2_MASK                                            ((uint16_t) 0x0080)

    /* PGAGAIN1 field mask & values */
    #define ADS_GAIN1_PGAGAIN1_MASK                                             ((uint16_t) 0x0070)
    #define ADS_GAIN1_PGAGAIN1_1                                                ((uint16_t) 0x0000 << 4)    // DEFAULT
    #define ADS_GAIN1_PGAGAIN1_2                                                ((uint16_t) 0x0001 << 4)
    #define ADS_GAIN1_PGAGAIN1_4                                                ((uint16_t) 0x0002 << 4)
    #define ADS_GAIN1_PGAGAIN1_8                                                ((uint16_t) 0x0003 << 4)
    #define ADS_GAIN1_PGAGAIN1_16                                               ((uint16_t) 0x0004 << 4)
    #define ADS_GAIN1_PGAGAIN1_32                                               ((uint16_t) 0x0005 << 4)
    #define ADS_GAIN1_PGAGAIN1_64                                               ((uint16_t) 0x0006 << 4)
    #define ADS_GAIN1_PGAGAIN1_128                                              ((uint16_t) 0x0007 << 4)

    /* RESERVED3 field mask & values */
    #define ADS_GAIN1_RESERVED3_MASK                                            ((uint16_t) 0x0008)

    /* PGAGAIN0 field mask & values */
    #define ADS_GAIN1_PGAGAIN0_MASK                                             ((uint16_t) 0x0007)
    #define ADS_GAIN1_PGAGAIN0_1                                                ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_GAIN1_PGAGAIN0_2                                                ((uint16_t) 0x0001 << 0)
    #define ADS_GAIN1_PGAGAIN0_4                                                ((uint16_t) 0x0002 << 0)
    #define ADS_GAIN1_PGAGAIN0_8                                                ((uint16_t) 0x0003 << 0)
    #define ADS_GAIN1_PGAGAIN0_16                                               ((uint16_t) 0x0004 << 0)
    #define ADS_GAIN1_PGAGAIN0_32                                               ((uint16_t) 0x0005 << 0)
    #define ADS_GAIN1_PGAGAIN0_64                                               ((uint16_t) 0x0006 << 0)
    #define ADS_GAIN1_PGAGAIN0_128                                              ((uint16_t) 0x0007 << 0)





/* Register 0x05 (GAIN2) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |  RESERVED0 |             PGAGAIN7[2:0]            |  RESERVED1 |             PGAGAIN6[2:0]            |  RESERVED2 |             PGAGAIN5[2:0]            |  RESERVED3 |             PGAGAIN4[2:0]            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * NOTE 1: This register is RESERVED on the ADS131M04. Only write 0x0000 to this register.
 */

    /* GAIN2 register address & default value */
    #define ADS_GAIN2_ADDRESS                                                   ((uint8_t)  0x05)
    #define ADS_GAIN2_DEFAULT                                                   ((uint16_t) 0x0000)

#if (ADS_CHANNEL_COUNT > 4)

    /* RESERVED0 field mask & values */
    #define ADS_GAIN2_RESERVED0_MASK                                            ((uint16_t) 0x8000)

    /* PGAGAIN7 field mask & values */
    #define ADS_GAIN2_PGAGAIN7_MASK                                             ((uint16_t) 0x7000)
    #define ADS_GAIN2_PGAGAIN7_1                                                ((uint16_t) 0x0000 << 12)   // DEFAULT
    #define ADS_GAIN2_PGAGAIN7_2                                                ((uint16_t) 0x0001 << 12)
    #define ADS_GAIN2_PGAGAIN7_4                                                ((uint16_t) 0x0002 << 12)
    #define ADS_GAIN2_PGAGAIN7_8                                                ((uint16_t) 0x0003 << 12)
    #define ADS_GAIN2_PGAGAIN7_16                                               ((uint16_t) 0x0004 << 12)
    #define ADS_GAIN2_PGAGAIN7_32                                               ((uint16_t) 0x0005 << 12)
    #define ADS_GAIN2_PGAGAIN7_64                                               ((uint16_t) 0x0006 << 12)
    #define ADS_GAIN2_PGAGAIN7_128                                              ((uint16_t) 0x0007 << 12)

    /* RESERVED1 field mask & values */
    #define ADS_GAIN2_RESERVED1_MASK                                            ((uint16_t) 0x0800)

    /* PGAGAIN6 field mask & values */
    #define ADS_GAIN2_PGAGAIN6_MASK                                             ((uint16_t) 0x0700)
    #define ADS_GAIN2_PGAGAIN6_1                                                ((uint16_t) 0x0000 << 8)    // DEFAULT
    #define ADS_GAIN2_PGAGAIN6_2                                                ((uint16_t) 0x0001 << 8)
    #define ADS_GAIN2_PGAGAIN6_4                                                ((uint16_t) 0x0002 << 8)
    #define ADS_GAIN2_PGAGAIN6_8                                                ((uint16_t) 0x0003 << 8)
    #define ADS_GAIN2_PGAGAIN6_16                                               ((uint16_t) 0x0004 << 8)
    #define ADS_GAIN2_PGAGAIN6_32                                               ((uint16_t) 0x0005 << 8)
    #define ADS_GAIN2_PGAGAIN6_64                                               ((uint16_t) 0x0006 << 8)
    #define ADS_GAIN2_PGAGAIN6_128                                              ((uint16_t) 0x0007 << 8)

    /* RESERVED2 field mask & values */
    #define ADS_GAIN2_RESERVED2_MASK                                            ((uint16_t) 0x0080)

    /* PGAGAIN5 field mask & values */
    #define ADS_GAIN2_PGAGAIN5_MASK                                             ((uint16_t) 0x0070)
    #define ADS_GAIN2_PGAGAIN5_1                                                ((uint16_t) 0x0000 << 4)    // DEFAULT
    #define ADS_GAIN2_PGAGAIN5_2                                                ((uint16_t) 0x0001 << 4)
    #define ADS_GAIN2_PGAGAIN5_4                                                ((uint16_t) 0x0002 << 4)
    #define ADS_GAIN2_PGAGAIN5_8                                                ((uint16_t) 0x0003 << 4)
    #define ADS_GAIN2_PGAGAIN5_16                                               ((uint16_t) 0x0004 << 4)
    #define ADS_GAIN2_PGAGAIN5_32                                               ((uint16_t) 0x0005 << 4)
    #define ADS_GAIN2_PGAGAIN5_64                                               ((uint16_t) 0x0006 << 4)
    #define ADS_GAIN2_PGAGAIN5_128                                              ((uint16_t) 0x0007 << 4)

    /* RESERVED3 field mask & values */
    #define ADS_GAIN2_RESERVED3_MASK                                            ((uint16_t) 0x0008)

    /* PGAGAIN4 field mask & values */
    #define ADS_GAIN2_PGAGAIN4_MASK                                             ((uint16_t) 0x0007)
    #define ADS_GAIN2_PGAGAIN4_1                                                ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_GAIN2_PGAGAIN4_2                                                ((uint16_t) 0x0001 << 0)
    #define ADS_GAIN2_PGAGAIN4_4                                                ((uint16_t) 0x0002 << 0)
    #define ADS_GAIN2_PGAGAIN4_8                                                ((uint16_t) 0x0003 << 0)
    #define ADS_GAIN2_PGAGAIN4_16                                               ((uint16_t) 0x0004 << 0)
    #define ADS_GAIN2_PGAGAIN4_32                                               ((uint16_t) 0x0005 << 0)
    #define ADS_GAIN2_PGAGAIN4_64                                               ((uint16_t) 0x0006 << 0)
    #define ADS_GAIN2_PGAGAIN4_128                                              ((uint16_t) 0x0007 << 0)

#endif



/* Register 0x06 (CFG) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |            RESERVED0[2:0]            |                    GC_DLY[3:0]                    |    GC_EN   |  CD_ALLCH  |              CD_NUM[2:0]             |              CD_LEN[2:0]             |    CD_EN   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CFG register address & default value */
    #define ADS_CFG_ADDRESS                                                     ((uint8_t)  0x06)
    #define ADS_CFG_DEFAULT                                                     ((uint16_t) 0x0600)

    /* RESERVED0 field mask & values */
    #define ADS_CFG_RESERVED0_MASK                                              ((uint16_t) 0xE000)

    /* GC_DLY field mask & values */
    #define ADS_CFG_GC_DLY_MASK                                                 ((uint16_t) 0x1E00)
    #define ADS_CFG_GC_DLY_2                                                    ((uint16_t) 0x0000 << 9)
    #define ADS_CFG_GC_DLY_4                                                    ((uint16_t) 0x0001 << 9)
    #define ADS_CFG_GC_DLY_8                                                    ((uint16_t) 0x0002 << 9)
    #define ADS_CFG_GC_DLY_16                                                   ((uint16_t) 0x0003 << 9)    // DEFAULT
    #define ADS_CFG_GC_DLY_32                                                   ((uint16_t) 0x0004 << 9)
    #define ADS_CFG_GC_DLY_64                                                   ((uint16_t) 0x0005 << 9)
    #define ADS_CFG_GC_DLY_128                                                  ((uint16_t) 0x0006 << 9)
    #define ADS_CFG_GC_DLY_256                                                  ((uint16_t) 0x0007 << 9)
    #define ADS_CFG_GC_DLY_512                                                  ((uint16_t) 0x0008 << 9)
    #define ADS_CFG_GC_DLY_1024                                                 ((uint16_t) 0x0009 << 9)
    #define ADS_CFG_GC_DLY_2048                                                 ((uint16_t) 0x000A << 9)
    #define ADS_CFG_GC_DLY_4096                                                 ((uint16_t) 0x000B << 9)
    #define ADS_CFG_GC_DLY_8192                                                 ((uint16_t) 0x000C << 9)
    #define ADS_CFG_GC_DLY_16484                                                ((uint16_t) 0x000D << 9)
    #define ADS_CFG_GC_DLY_32768                                                ((uint16_t) 0x000E << 9)
    #define ADS_CFG_GC_DLY_65536                                                ((uint16_t) 0x000F << 9)

    /* GC_EN field mask & values */
    #define ADS_CFG_GC_EN_MASK                                                  ((uint16_t) 0x0100)
    #define ADS_CFG_GC_EN_DISABLED                                              ((uint16_t) 0x0000 << 8)    // DEFAULT
    #define ADS_CFG_GC_EN_ENABLED                                               ((uint16_t) 0x0001 << 8)

    /* CD_ALLCH field mask & values */
    #define ADS_CFG_CD_ALLCH_MASK                                               ((uint16_t) 0x0080)
    #define ADS_CFG_CD_ALLCH_ANY_CHANNEL                                        ((uint16_t) 0x0000 << 7)    // DEFAULT
    #define ADS_CFG_CD_ALLCH_ALL_CHANNELS                                       ((uint16_t) 0x0001 << 7)

    /* CD_NUM field mask & values */
    #define ADS_CFG_CD_NUM_MASK                                                 ((uint16_t) 0x0070)
    #define ADS_CFG_CD_NUM_1                                                    ((uint16_t) 0x0000 << 4)    // DEFAULT
    #define ADS_CFG_CD_NUM_2                                                    ((uint16_t) 0x0001 << 4)
    #define ADS_CFG_CD_NUM_4                                                    ((uint16_t) 0x0002 << 4)
    #define ADS_CFG_CD_NUM_8                                                    ((uint16_t) 0x0003 << 4)
    #define ADS_CFG_CD_NUM_16                                                   ((uint16_t) 0x0004 << 4)
    #define ADS_CFG_CD_NUM_32                                                   ((uint16_t) 0x0005 << 4)
    #define ADS_CFG_CD_NUM_64                                                   ((uint16_t) 0x0006 << 4)
    #define ADS_CFG_CD_NUM_128                                                  ((uint16_t) 0x0007 << 4)

    /* CD_LEN field mask & values */
    #define ADS_CFG_CD_LEN_MASK                                                 ((uint16_t) 0x000E)
    #define ADS_CFG_CD_LEN_128                                                  ((uint16_t) 0x0000 << 1)    // DEFAULT
    #define ADS_CFG_CD_LEN_256                                                  ((uint16_t) 0x0001 << 1)
    #define ADS_CFG_CD_LEN_512                                                  ((uint16_t) 0x0002 << 1)
    #define ADS_CFG_CD_LEN_768                                                  ((uint16_t) 0x0003 << 1)
    #define ADS_CFG_CD_LEN_1280                                                 ((uint16_t) 0x0004 << 1)
    #define ADS_CFG_CD_LEN_1792                                                 ((uint16_t) 0x0005 << 1)
    #define ADS_CFG_CD_LEN_2560                                                 ((uint16_t) 0x0006 << 1)
    #define ADS_CFG_CD_LEN_3584                                                 ((uint16_t) 0x0007 << 1)

    /* CD_EN field mask & values */
    #define ADS_CFG_CD_EN_MASK                                                  ((uint16_t) 0x0001)
    #define ADS_CFG_CD_EN_DISABLED                                              ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_CFG_CD_EN_ENABLED                                               ((uint16_t) 0x0001 << 0)



/* Register 0x07 (THRSHLD_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                CD_TH_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* THRSHLD_MSB register address & default value */
    #define ADS_THRSHLD_MSB_ADDRESS                                             ((uint8_t)  0x07)
    #define ADS_THRSHLD_MSB_DEFAULT                                             ((uint16_t) 0x0000)

    /* CD_TH_MSB field mask & values */
    #define ADS_THRSHLD_MSB_CD_TH_MSB_MASK                                      ((uint16_t) 0xFFFF)



/* Register 0x08 (THRSHLD_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             CD_TH_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* THRSHLD_LSB register address & default value */
    #define ADS_THRSHLD_LSB_ADDRESS                                             ((uint8_t)  0x08)
    #define ADS_THRSHLD_LSB_DEFAULT                                             ((uint16_t) 0x0000)

    /* CD_TH_LSB field mask & values */
    #define ADS_THRSHLD_LSB_CD_TH_LSB_MASK                                      ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_THRSHLD_LSB_RESERVED0_MASK                                      ((uint16_t) 0x00F0)

	/* DCBOLCK field mask & values */
	#define ADS_THRSHLD_LSB_DCBLOCK_MASK										((uint16_t) 0x000F)
	#define ADS_THRSHLD_LSB_DCBLOCK_DIS											((uint16_t) 0x0000)
	#define ADS_THRSHLD_LSB_DCBLOCK_181											((uint16_t) 0x0001)
	#define ADS_THRSHLD_LSB_DCBLOCK_84P8										((uint16_t) 0x0002)
	#define ADS_THRSHLD_LSB_DCBLOCK_41P8										((uint16_t) 0x0003)
	#define ADS_THRSHLD_LSB_DCBLOCK_20P2										((uint16_t) 0x0004)
	#define ADS_THRSHLD_LSB_DCBLOCK_10											((uint16_t) 0x0005)
	#define ADS_THRSHLD_LSB_DCBLOCK_4P99										((uint16_t) 0x0006)
	#define ADS_THRSHLD_LSB_DCBLOCK_2P49										((uint16_t) 0x0007)
	#define ADS_THRSHLD_LSB_DCBLOCK_1P24										((uint16_t) 0x0008)
	#define ADS_THRSHLD_LSB_DCBLOCK_622m										((uint16_t) 0x0009)
	#define ADS_THRSHLD_LSB_DCBLOCK_311m										((uint16_t) 0x000A)
	#define ADS_THRSHLD_LSB_DCBLOCK_155m										((uint16_t) 0x000B)
	#define ADS_THRSHLD_LSB_DCBLOCK_77m7										((uint16_t) 0x000C)
	#define ADS_THRSHLD_LSB_DCBLOCK_38m9										((uint16_t) 0x000D)
	#define ADS_THRSHLD_LSB_DCBLOCK_19m4										((uint16_t) 0x000E)
	#define ADS_THRSHLD_LSB_DCBLOCK_9m7											((uint16_t) 0x000F)





/* Register 0x09 (CH0_CFG) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                           PHASE0[9:0]                                                           |                   RESERVED0[3:0]                  |        MUX0[1:0]        |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH0_CFG register address & default value */
    #define ADS_CH0_CFG_ADDRESS                                                 ((uint8_t)  0x09)
    #define ADS_CH0_CFG_DEFAULT                                                 ((uint16_t) 0x0000)

    /* PHASE0 field mask & values */
    #define ADS_CH0_CFG_PHASE0_MASK                                             ((uint16_t) 0xFFC0)

    /* RESERVED0 field mask & values */
    #define ADS_CH0_CFG_RESERVED0_MASK                                          ((uint16_t) 0x003C)

    /* MUX0 field mask & values */
    #define ADS_CH0_CFG_MUX0_MASK                                               ((uint16_t) 0x0003)
    #define ADS_CH0_CFG_MUX0_AIN0P_AIN0N                                        ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_CH0_CFG_MUX0_ADC_INPUT_SHORT                                    ((uint16_t) 0x0001 << 0)
    #define ADS_CH0_CFG_MUX0_DC_DIAGNOSTIC                                      ((uint16_t) 0x0002 << 0)
    #define ADS_CH0_CFG_MUX0_AC_DIAGNOSTIC                                      ((uint16_t) 0x0003 << 0)



/* Register 0x0A (CH0_OCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                OCAL0_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH0_OCAL_MSB register address & default value */
    #define ADS_CH0_OCAL_MSB_ADDRESS                                            ((uint8_t)  0x0A)
    #define ADS_CH0_OCAL_MSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL0_MSB field mask & values */
    #define ADS_CH0_OCAL_MSB_OCAL0_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x0B (CH0_OCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             OCAL0_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH0_OCAL_LSB register address & default value */
    #define ADS_CH0_OCAL_LSB_ADDRESS                                            ((uint8_t)  0x0B)
    #define ADS_CH0_OCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL0_LSB field mask & values */
    #define ADS_CH0_OCAL_LSB_OCAL0_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH0_OCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



/* Register 0x0C (CH0_GCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                GCAL0_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH0_GCAL_MSB register address & default value */
    #define ADS_CH0_GCAL_MSB_ADDRESS                                            ((uint8_t)  0x0C)
    #define ADS_CH0_GCAL_MSB_DEFAULT                                            ((uint16_t) 0x8000)

    /* GCAL0_MSB field mask & values */
    #define ADS_CH0_GCAL_MSB_GCAL0_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x0D (CH0_GCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             GCAL0_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH0_GCAL_LSB register address & default value */
    #define ADS_CH0_GCAL_LSB_ADDRESS                                            ((uint8_t)  0x0D)
    #define ADS_CH0_GCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* GCAL0_LSB field mask & values */
    #define ADS_CH0_GCAL_LSB_GCAL0_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH0_GCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



#if (ADS_CHANNEL_COUNT > 1)

/* Register 0x0E (CH1_CFG) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                           PHASE1[9:0]                                                           |                   RESERVED0[3:0]                  |        MUX1[1:0]        |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH1_CFG register address & default value */
    #define ADS_CH1_CFG_ADDRESS                                                 ((uint8_t)  0x0E)
    #define ADS_CH1_CFG_DEFAULT                                                 ((uint16_t) 0x0000)

    /* PHASE1 field mask & values */
    #define ADS_CH1_CFG_PHASE1_MASK                                             ((uint16_t) 0xFFC0)

    /* RESERVED0 field mask & values */
    #define ADS_CH1_CFG_RESERVED0_MASK                                          ((uint16_t) 0x003C)

    /* MUX1 field mask & values */
    #define ADS_CH1_CFG_MUX1_MASK                                               ((uint16_t) 0x0003)
    #define ADS_CH1_CFG_MUX1_AIN1P_AIN1N                                        ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_CH1_CFG_MUX1_ADC_INPUT_SHORT                                    ((uint16_t) 0x0001 << 0)
    #define ADS_CH1_CFG_MUX1_DC_DIAGNOSTIC                                      ((uint16_t) 0x0002 << 0)
    #define ADS_CH1_CFG_MUX1_AC_DIAGNOSTIC                                      ((uint16_t) 0x0003 << 0)



/* Register 0x0F (CH1_OCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                OCAL1_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH1_OCAL_MSB register address & default value */
    #define ADS_CH1_OCAL_MSB_ADDRESS                                            ((uint8_t)  0x0F)
    #define ADS_CH1_OCAL_MSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL1_MSB field mask & values */
    #define ADS_CH1_OCAL_MSB_OCAL1_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x10 (CH1_OCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             OCAL1_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH1_OCAL_LSB register address & default value */
    #define ADS_CH1_OCAL_LSB_ADDRESS                                            ((uint8_t)  0x10)
    #define ADS_CH1_OCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL1_LSB field mask & values */
    #define ADS_CH1_OCAL_LSB_OCAL1_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH1_OCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



/* Register 0x11 (CH1_GCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                GCAL1_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH1_GCAL_MSB register address & default value */
    #define ADS_CH1_GCAL_MSB_ADDRESS                                            ((uint8_t)  0x11)
    #define ADS_CH1_GCAL_MSB_DEFAULT                                            ((uint16_t) 0x8000)

    /* GCAL1_MSB field mask & values */
    #define ADS_CH1_GCAL_MSB_GCAL1_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x12 (CH1_GCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             GCAL1_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH1_GCAL_LSB register address & default value */
    #define ADS_CH1_GCAL_LSB_ADDRESS                                            ((uint8_t)  0x12)
    #define ADS_CH1_GCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* GCAL1_LSB field mask & values */
    #define ADS_CH1_GCAL_LSB_GCAL1_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH1_GCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



#endif
#if (ADS_CHANNEL_COUNT > 2)

/* Register 0x13 (CH2_CFG) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                           PHASE2[9:0]                                                           |                   RESERVED0[3:0]                  |        MUX2[1:0]        |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH2_CFG register address & default value */
    #define ADS_CH2_CFG_ADDRESS                                                 ((uint8_t)  0x13)
    #define ADS_CH2_CFG_DEFAULT                                                 ((uint16_t) 0x0000)

    /* PHASE2 field mask & values */
    #define ADS_CH2_CFG_PHASE2_MASK                                             ((uint16_t) 0xFFC0)

    /* RESERVED0 field mask & values */
    #define ADS_CH2_CFG_RESERVED0_MASK                                          ((uint16_t) 0x003C)

    /* MUX2 field mask & values */
    #define ADS_CH2_CFG_MUX2_MASK                                               ((uint16_t) 0x0003)
    #define ADS_CH2_CFG_MUX2_AIN2P_AIN2N                                        ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_CH2_CFG_MUX2_ADC_INPUT_SHORT                                    ((uint16_t) 0x0001 << 0)
    #define ADS_CH2_CFG_MUX2_DC_DIAGNOSTIC                                      ((uint16_t) 0x0002 << 0)
    #define ADS_CH2_CFG_MUX2_AC_DIAGNOSTIC                                      ((uint16_t) 0x0003 << 0)



/* Register 0x14 (CH2_OCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                OCAL2_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH2_OCAL_MSB register address & default value */
    #define ADS_CH2_OCAL_MSB_ADDRESS                                            ((uint8_t)  0x14)
    #define ADS_CH2_OCAL_MSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL2_MSB field mask & values */
    #define ADS_CH2_OCAL_MSB_OCAL2_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x15 (CH2_OCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             OCAL2_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH2_OCAL_LSB register address & default value */
    #define ADS_CH2_OCAL_LSB_ADDRESS                                            ((uint8_t)  0x15)
    #define ADS_CH2_OCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL2_LSB field mask & values */
    #define ADS_CH2_OCAL_LSB_OCAL2_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH2_OCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



/* Register 0x16 (CH2_GCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                GCAL2_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH2_GCAL_MSB register address & default value */
    #define ADS_CH2_GCAL_MSB_ADDRESS                                            ((uint8_t)  0x16)
    #define ADS_CH2_GCAL_MSB_DEFAULT                                            ((uint16_t) 0x8000)

    /* GCAL2_MSB field mask & values */
    #define ADS_CH2_GCAL_MSB_GCAL2_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x17 (CH2_GCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             GCAL2_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH2_GCAL_LSB register address & default value */
    #define ADS_CH2_GCAL_LSB_ADDRESS                                            ((uint8_t)  0x17)
    #define ADS_CH2_GCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* GCAL2_LSB field mask & values */
    #define ADS_CH2_GCAL_LSB_GCAL2_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH2_GCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



#endif
#if (ADS_CHANNEL_COUNT > 3)

/* Register 0x18 (CH3_CFG) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                           PHASE3[9:0]                                                           |                   RESERVED0[3:0]                  |        MUX3[1:0]        |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH3_CFG register address & default value */
    #define ADS_CH3_CFG_ADDRESS                                                 ((uint8_t)  0x18)
    #define ADS_CH3_CFG_DEFAULT                                                 ((uint16_t) 0x0000)

    /* PHASE3 field mask & values */
    #define ADS_CH3_CFG_PHASE3_MASK                                             ((uint16_t) 0xFFC0)

    /* RESERVED0 field mask & values */
    #define ADS_CH3_CFG_RESERVED0_MASK                                          ((uint16_t) 0x003C)

    /* MUX3 field mask & values */
    #define ADS_CH3_CFG_MUX3_MASK                                               ((uint16_t) 0x0003)
    #define ADS_CH3_CFG_MUX3_AIN3P_AIN3N                                        ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_CH3_CFG_MUX3_ADC_INPUT_SHORT                                    ((uint16_t) 0x0001 << 0)
    #define ADS_CH3_CFG_MUX3_DC_DIAGNOSTIC                                      ((uint16_t) 0x0002 << 0)
    #define ADS_CH3_CFG_MUX3_AC_DIAGNOSTIC                                      ((uint16_t) 0x0003 << 0)



/* Register 0x19 (CH3_OCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                OCAL3_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH3_OCAL_MSB register address & default value */
    #define ADS_CH3_OCAL_MSB_ADDRESS                                            ((uint8_t)  0x19)
    #define ADS_CH3_OCAL_MSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL3_MSB field mask & values */
    #define ADS_CH3_OCAL_MSB_OCAL3_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x1A (CH3_OCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             OCAL3_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH3_OCAL_LSB register address & default value */
    #define ADS_CH3_OCAL_LSB_ADDRESS                                            ((uint8_t)  0x1A)
    #define ADS_CH3_OCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL3_LSB field mask & values */
    #define ADS_CH3_OCAL_LSB_OCAL3_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH3_OCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



/* Register 0x1B (CH3_GCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                GCAL3_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH3_GCAL_MSB register address & default value */
    #define ADS_CH3_GCAL_MSB_ADDRESS                                            ((uint8_t)  0x1B)
    #define ADS_CH3_GCAL_MSB_DEFAULT                                            ((uint16_t) 0x8000)

    /* GCAL3_MSB field mask & values */
    #define ADS_CH3_GCAL_MSB_GCAL3_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x1C (CH3_GCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             GCAL3_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH3_GCAL_LSB register address & default value */
    #define ADS_CH3_GCAL_LSB_ADDRESS                                            ((uint8_t)  0x1C)
    #define ADS_CH3_GCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* GCAL3_LSB field mask & values */
    #define ADS_CH3_GCAL_LSB_GCAL3_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH3_GCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



#endif
#if (ADS_CHANNEL_COUNT > 4)

/* Register 0x1D (CH4_CFG) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                           PHASE4[9:0]                                                           |                   RESERVED0[3:0]                  |        MUX4[1:0]        |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH4_CFG register address & default value */
    #define ADS_CH4_CFG_ADDRESS                                                 ((uint8_t)  0x1D)
    #define ADS_CH4_CFG_DEFAULT                                                 ((uint16_t) 0x0000)

    /* PHASE4 field mask & values */
    #define ADS_CH4_CFG_PHASE4_MASK                                             ((uint16_t) 0xFFC0)

    /* RESERVED0 field mask & values */
    #define ADS_CH4_CFG_RESERVED0_MASK                                          ((uint16_t) 0x003C)

    /* MUX4 field mask & values */
    #define ADS_CH4_CFG_MUX4_MASK                                               ((uint16_t) 0x0003)
    #define ADS_CH4_CFG_MUX4_AIN4P_AIN4N                                        ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_CH4_CFG_MUX4_ADC_INPUT_SHORT                                    ((uint16_t) 0x0001 << 0)
    #define ADS_CH4_CFG_MUX4_DC_DIAGNOSTIC                                      ((uint16_t) 0x0002 << 0)
    #define ADS_CH4_CFG_MUX4_AC_DIAGNOSTIC                                      ((uint16_t) 0x0003 << 0)



/* Register 0x1E (CH4_OCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                OCAL4_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH4_OCAL_MSB register address & default value */
    #define ADS_CH4_OCAL_MSB_ADDRESS                                            ((uint8_t)  0x1E)
    #define ADS_CH4_OCAL_MSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL4_MSB field mask & values */
    #define ADS_CH4_OCAL_MSB_OCAL4_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x1F (CH4_OCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             OCAL4_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH4_OCAL_LSB register address & default value */
    #define ADS_CH4_OCAL_LSB_ADDRESS                                            ((uint8_t)  0x1F)
    #define ADS_CH4_OCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL4_LSB field mask & values */
    #define ADS_CH4_OCAL_LSB_OCAL4_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH4_OCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



/* Register 0x20 (CH4_GCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                GCAL4_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH4_GCAL_MSB register address & default value */
    #define ADS_CH4_GCAL_MSB_ADDRESS                                            ((uint8_t)  0x20)
    #define ADS_CH4_GCAL_MSB_DEFAULT                                            ((uint16_t) 0x8000)

    /* GCAL4_MSB field mask & values */
    #define ADS_CH4_GCAL_MSB_GCAL4_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x21 (CH4_GCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             GCAL4_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH4_GCAL_LSB register address & default value */
    #define ADS_CH4_GCAL_LSB_ADDRESS                                            ((uint8_t)  0x21)
    #define ADS_CH4_GCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* GCAL4_LSB field mask & values */
    #define ADS_CH4_GCAL_LSB_GCAL4_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH4_GCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



#endif
#if (ADS_CHANNEL_COUNT > 5)

/* Register 0x22 (CH5_CFG) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                           PHASE5[9:0]                                                           |                   RESERVED0[3:0]                  |        MUX5[1:0]        |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH5_CFG register address & default value */
    #define ADS_CH5_CFG_ADDRESS                                                 ((uint8_t)  0x22)
    #define ADS_CH5_CFG_DEFAULT                                                 ((uint16_t) 0x0000)

    /* PHASE5 field mask & values */
    #define ADS_CH5_CFG_PHASE5_MASK                                             ((uint16_t) 0xFFC0)

    /* RESERVED0 field mask & values */
    #define ADS_CH5_CFG_RESERVED0_MASK                                          ((uint16_t) 0x003C)

    /* MUX5 field mask & values */
    #define ADS_CH5_CFG_MUX5_MASK                                               ((uint16_t) 0x0003)
    #define ADS_CH5_CFG_MUX5_AIN5P_AIN5N                                        ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_CH5_CFG_MUX5_ADC_INPUT_SHORT                                    ((uint16_t) 0x0001 << 0)
    #define ADS_CH5_CFG_MUX5_DC_DIAGNOSTIC                                      ((uint16_t) 0x0002 << 0)
    #define ADS_CH5_CFG_MUX5_AC_DIAGNOSTIC                                      ((uint16_t) 0x0003 << 0)



/* Register 0x23 (CH5_OCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                OCAL5_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH5_OCAL_MSB register address & default value */
    #define ADS_CH5_OCAL_MSB_ADDRESS                                            ((uint8_t)  0x23)
    #define ADS_CH5_OCAL_MSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL5_MSB field mask & values */
    #define ADS_CH5_OCAL_MSB_OCAL5_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x24 (CH5_OCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             OCAL5_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH5_OCAL_LSB register address & default value */
    #define ADS_CH5_OCAL_LSB_ADDRESS                                            ((uint8_t)  0x24)
    #define ADS_CH5_OCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL5_LSB field mask & values */
    #define ADS_CH5_OCAL_LSB_OCAL5_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH5_OCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



/* Register 0x25 (CH5_GCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                GCAL5_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH5_GCAL_MSB register address & default value */
    #define ADS_CH5_GCAL_MSB_ADDRESS                                            ((uint8_t)  0x25)
    #define ADS_CH5_GCAL_MSB_DEFAULT                                            ((uint16_t) 0x8000)

    /* GCAL5_MSB field mask & values */
    #define ADS_CH5_GCAL_MSB_GCAL5_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x26 (CH5_GCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             GCAL5_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH5_GCAL_LSB register address & default value */
    #define ADS_CH5_GCAL_LSB_ADDRESS                                            ((uint8_t)  0x26)
    #define ADS_CH5_GCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* GCAL5_LSB field mask & values */
    #define ADS_CH5_GCAL_LSB_GCAL5_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH5_GCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



#endif
#if (ADS_CHANNEL_COUNT > 6)

/* Register 0x27 (CH6_CFG) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                           PHASE6[9:0]                                                           |                   RESERVED0[3:0]                  |        MUX6[1:0]        |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH6_CFG register address & default value */
    #define ADS_CH6_CFG_ADDRESS                                                 ((uint8_t)  0x27)
    #define ADS_CH6_CFG_DEFAULT                                                 ((uint16_t) 0x0000)

    /* PHASE6 field mask & values */
    #define ADS_CH6_CFG_PHASE6_MASK                                             ((uint16_t) 0xFFC0)

    /* RESERVED0 field mask & values */
    #define ADS_CH6_CFG_RESERVED0_MASK                                          ((uint16_t) 0x003C)

    /* MUX6 field mask & values */
    #define ADS_CH6_CFG_MUX6_MASK                                               ((uint16_t) 0x0003)
    #define ADS_CH6_CFG_MUX6_AIN6P_AIN6N                                        ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_CH6_CFG_MUX6_ADC_INPUT_SHORT                                    ((uint16_t) 0x0001 << 0)
    #define ADS_CH6_CFG_MUX6_DC_DIAGNOSTIC                                      ((uint16_t) 0x0002 << 0)
    #define ADS_CH6_CFG_MUX6_AC_DIAGNOSTIC                                      ((uint16_t) 0x0003 << 0)



/* Register 0x28 (CH6_OCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                OCAL6_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH6_OCAL_MSB register address & default value */
    #define ADS_CH6_OCAL_MSB_ADDRESS                                            ((uint8_t)  0x28)
    #define ADS_CH6_OCAL_MSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL6_MSB field mask & values */
    #define ADS_CH6_OCAL_MSB_OCAL6_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x29 (CH6_OCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             OCAL6_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH6_OCAL_LSB register address & default value */
    #define ADS_CH6_OCAL_LSB_ADDRESS                                            ((uint8_t)  0x29)
    #define ADS_CH6_OCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL6_LSB field mask & values */
    #define ADS_CH6_OCAL_LSB_OCAL6_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH6_OCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



/* Register 0x2A (CH6_GCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                GCAL6_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH6_GCAL_MSB register address & default value */
    #define ADS_CH6_GCAL_MSB_ADDRESS                                            ((uint8_t)  0x2A)
    #define ADS_CH6_GCAL_MSB_DEFAULT                                            ((uint16_t) 0x8000)

    /* GCAL6_MSB field mask & values */
    #define ADS_CH6_GCAL_MSB_GCAL6_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x2B (CH6_GCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             GCAL6_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH6_GCAL_LSB register address & default value */
    #define ADS_CH6_GCAL_LSB_ADDRESS                                            ((uint8_t)  0x2B)
    #define ADS_CH6_GCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* GCAL6_LSB field mask & values */
    #define ADS_CH6_GCAL_LSB_GCAL6_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH6_GCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



#endif
#if (ADS_CHANNEL_COUNT > 7)

/* Register 0x2C (CH7_CFG) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                           PHASE7[9:0]                                                           |                   RESERVED0[3:0]                  |        MUX7[1:0]        |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH7_CFG register address & default value */
    #define ADS_CH7_CFG_ADDRESS                                                 ((uint8_t)  0x2C)
    #define ADS_CH7_CFG_DEFAULT                                                 ((uint16_t) 0x0000)

    /* PHASE7 field mask & values */
    #define ADS_CH7_CFG_PHASE7_MASK                                             ((uint16_t) 0xFFC0)

    /* RESERVED0 field mask & values */
    #define ADS_CH7_CFG_RESERVED0_MASK                                          ((uint16_t) 0x003C)

    /* MUX7 field mask & values */
    #define ADS_CH7_CFG_MUX7_MASK                                               ((uint16_t) 0x0003)
    #define ADS_CH7_CFG_MUX7_AIN7P_AIN7N                                        ((uint16_t) 0x0000 << 0)    // DEFAULT
    #define ADS_CH7_CFG_MUX7_ADC_INPUT_SHORT                                    ((uint16_t) 0x0001 << 0)
    #define ADS_CH7_CFG_MUX7_DC_DIAGNOSTIC                                      ((uint16_t) 0x0002 << 0)
    #define ADS_CH7_CFG_MUX7_AC_DIAGNOSTIC                                      ((uint16_t) 0x0003 << 0)



/* Register 0x2D (CH7_OCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                OCAL7_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH7_OCAL_MSB register address & default value */
    #define ADS_CH7_OCAL_MSB_ADDRESS                                            ((uint8_t)  0x2D)
    #define ADS_CH7_OCAL_MSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL7_MSB field mask & values */
    #define ADS_CH7_OCAL_MSB_OCAL7_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x2E (CH7_OCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             OCAL7_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH7_OCAL_LSB register address & default value */
    #define ADS_CH7_OCAL_LSB_ADDRESS                                            ((uint8_t)  0x2E)
    #define ADS_CH7_OCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* OCAL7_LSB field mask & values */
    #define ADS_CH7_OCAL_LSB_OCAL7_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH7_OCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)



/* Register 0x2F (CH7_GCAL_MSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                GCAL7_MSB[15:0]                                                                                                |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH7_GCAL_MSB register address & default value */
    #define ADS_CH7_GCAL_MSB_ADDRESS                                            ((uint8_t)  0x2F)
    #define ADS_CH7_GCAL_MSB_DEFAULT                                            ((uint16_t) 0x8000)

    /* GCAL7_MSB field mask & values */
    #define ADS_CH7_GCAL_MSB_GCAL7_MSB_MASK                                     ((uint16_t) 0xFFFF)



/* Register 0x30 (CH7_GCAL_LSB) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                             GCAL7_LSB[7:0]                                            |                                             RESERVED0[7:0]                                            |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* CH7_GCAL_LSB register address & default value */
    #define ADS_CH7_GCAL_LSB_ADDRESS                                            ((uint8_t)  0x30)
    #define ADS_CH7_GCAL_LSB_DEFAULT                                            ((uint16_t) 0x0000)

    /* GCAL7_LSB field mask & values */
    #define ADS_CH7_GCAL_LSB_GCAL7_LSB_MASK                                     ((uint16_t) 0xFF00)

    /* RESERVED0 field mask & values */
    #define ADS_CH7_GCAL_LSB_RESERVED0_MASK                                     ((uint16_t) 0x00FF)


#endif

/* Register 0x3E (REGMAP_CRC) definition
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |   Bit 15   |   Bit 14   |   Bit 13   |   Bit 12   |   Bit 11   |   Bit 10   |    Bit 9   |    Bit 8   |    Bit 7   |    Bit 6   |    Bit 5   |    Bit 4   |    Bit 3   |    Bit 2   |    Bit 1   |    Bit 0   |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * |                                                                                                 REG_CRC[15:0]                                                                                                 |
 * -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

    /* REGMAP_CRC register address & default value */
    #define ADS_REGMAP_CRC_ADDRESS                                              ((uint8_t)  0x3E)
    #define ADS_REGMAP_CRC_DEFAULT                                              ((uint16_t) 0x0000)

    /* REG_CRC field mask & values */
    #define ADS_REGMAP_CRC_REG_CRC_MASK                                         ((uint16_t) 0xFFFF)




//****************************************************************************
//
// Register macros
//
//****************************************************************************

/** Returns Number of Channels */
#define CHANCNT             ((uint8_t) ((ADS_getRegisterValue(ADS_ID_ADDRESS) & ADS_ID_CHANCNT_MASK) >> 8))

/** Revision ID bits */
#define REVISION_ID         ((uint8_t) ((ADS_getRegisterValue(ADS_ID_ADDRESS) & ADS_ID_REVID_MASK) >> 0))

/** Returns true if SPI interface is locked */
#define SPI_LOCKED          ((bool) (ADS_getRegisterValue(ADS_STATUS_ADDRESS) & ADS_STATUS_LOCK_LOCKED))

/** Returns SPI Communication Word Format*/
#define WLENGTH             ((uint8_t) ((ADS_getRegisterValue(ADS_MODE_ADDRESS) & ADS_STATUS_WLENGTH_MASK) >> 8))

/** Returns true if Register Map CRC byte enable bit is set */
#define REGMAP_CRC_ENABLED  ((bool) (ADS_getRegisterValue(ADS_MODE_ADDRESS) & ADS_MODE_REG_CRC_EN_ENABLED))

/** Returns true if SPI CRC byte enable bit is set */
#define SPI_CRC_ENABLED     ((bool) (ADS_getRegisterValue(ADS_MODE_ADDRESS) & ADS_MODE_RX_CRC_EN_ENABLED))

/** Returns false for CCITT and true for ANSI CRC type */
#define SPI_CRC_TYPE        ((bool) (ADS_getRegisterValue(ADS_MODE_ADDRESS) & ADS_MODE_CRC_TYPE_MASK))

/** Data rate register field setting */
#define OSR_INDEX           ((uint8_t) ((ADS_getRegisterValue(ADS_CLOCK_ADDRESS) & ADS_CLOCK_OSR_MASK) >> 2))

/** Data rate register field setting */
#define POWER_MODE          ((uint8_t) ((ADS_getRegisterValue(ADS_CLOCK_ADDRESS) & ADS_CLOCK_PWR_MASK) >> 0))


////////////////////////////////////////////////////////////////////////////////////////////////////////////////


extern WC_TypeDef 					wt[];
extern SPI_HandleTypeDef 			hspi2; //declared from main.c
extern TIM_HandleTypeDef 			htim8;//declared from main.c

#define ADS_TIM_INSTANCE			((TIM_TypeDef *) TIM8_BASE)
//#define ADS_TIM_PWM_CHANNEL			TIM_CHANNEL_4

#define ADS_SAMPLE_NBR				(uint8_t)128
#define ADS_HALF_SAMPLE				(ADS_SAMPLE_NBR / 2)
#define ADS_QUARTER_SAMPLE          (ADS_SAMPLE_NBR / 4)
#define ADS_HALF_QUARTER_SAMPLE     (ADS_SAMPLE_NBR / 8)

#define ADS_MOVING_AVG_NBR          3
#define ADS_HS_MOVING_AVG_NBR		2

#define ADS_GAIN_1					0
#define ADS_GAIN_2					1
#define ADS_GAIN_4					2
#define ADS_GAIN_8					3
#define ADS_GAIN_16					4

#define CAL_SLOPE_SCALE			    10000

#if OS_VERSION >= 1
#define CAL_SLOPE_TOL     			0.1F
#else
#define CAL_SLOPE_TOL     			0.2F
#endif

#define ADS_BIT_CONV				(1.2F / 0x007FFFFF)

#define ADS_I_Constant_A            (ADS_BIT_CONV * 2000.0F / (3.32F * 2))
#define ADS_V_Constant_A            (ADS_BIT_CONV * (2010.0F + 2400000.0F) / 2210)
#define ADS_inZ_Constant_A          (ADS_BIT_CONV * 400.0F / (16.9F * 2))
#define ADS_exZ_Constant_A          (ADS_BIT_CONV / (5.62F * 2))

#define ADS_GCAL_UNIT				(1.19F/10000000)
#define ADS_GCAL_1					((float)0x800000)
#define ADS_GCAL_UNDER_1			((float)((8388608 - 1) * ADS_GCAL_UNIT))
#define ADS_GCAL_UNDER_2			((float)(2 - ADS_GCAL_UNIT))
#define ADS_GCAL_SCALE				(float)(10000)
#define ADS_P_SHIFT_UNIT			((float)360/128/256)
#define ADS_P_SHIFT_SCALE			((float)10)

extern TIM_HandleTypeDef 			htim2;//declared from main.c


#if OS_VERSION >= 1
#define CL_IN_Constant_A    		(4095.0F * 1.21 / 4095 * 100 / 49.9 / 149 * 1000 * 100) //mA Not x100
#else
#define CL_IN_Constant_A    		(4095.0F * 1.21 / 4095 * 100 / 54.9 / 149 * 1000 * 100) //mA Not x100
#endif
#define CL_OUT_Constant_A           (4095.0F / 2.5 * 62 * (1000 + 8250 + 20000) / 20000 / 1000 / 100) //mA Not x100

//#define PT100_A			       	 	15.2293562F //6.79551434F
//#define PT100_B			        	142.768399F //155.632486F
//#define PT100_C			        	-107.992589F//-112.285102F

extern ADC_HandleTypeDef 			hadc1;//declared from main.c
extern ADC_HandleTypeDef 			hadc2;//declared from main.c
extern DAC_HandleTypeDef 			hdac;//declared from main.c

//Logic In

//HDC2010
extern I2C_HandleTypeDef			 hi2c1; // spi handler declared from main.c

#define HDC_ADDR					((uint8_t)0x40)
#define HDC_REG_TEMP_L				((uint8_t)0x00)
#define HDC_REG_TEMP_H				((uint8_t)0x01)
#define HDC_REG_HUMID_L				((uint8_t)0x02)
#define HDC_REG_HUMID_H				((uint8_t)0x03)
#define HDC_REG_DRDY				((uint8_t)0x04)
#define HDC_REG_RESET_CR			((uint8_t)0x0e)
#define HDC_REG_MODE_CR				((uint8_t)0x0f)

#define I_DETECT_MASK               0x01
#define V_DETECT_MASK               0x02


//ADS131M08//
typedef enum
{
	L12 = 7,
	L23 = 6,
	L31 = 5,
	R  = 3, 
	S  = 2,
	T  = 1,
	inZ = 0,
	exZ = 4,
} ADS_ChEnum;

typedef enum
{
	P12,
	P23,
	P31,
} ADS_PwrEnum;

typedef enum
{
	aI,
	aV,
    aZ,
} ADS_IVZEnum;

typedef struct
{
    float Const;
    float Ratio;
	int32_t Raw;
//    float PrvRaw;
    uint8_t Gain;
    uint8_t GainIndex;
    int16_t GainThr;

    int16_t Unit;
    int16_t CutOffMin;
    int16_t CutOffMax;

    int16_t PtoP[2];    //Modbus, updated every 0.5T
    int32_t Max;
    uint8_t MaxIndex;   //int8_t
    int32_t Min; 		
    uint8_t MinIndex;   //int8_t

	float SqSum;
	int16_t RMS[6];     //Modbus, updated every 1T
    int16_t HalfRMS[2]; //Modbus, updated every 0.5T

    int16_t Slope;      //Modbus
    int16_t Incpt;      //Modbus
    int16_t FactorySlope;   //Modbus
    int16_t FactoryIncpt;   //Modbus
    // int16_t OCal;
    // int16_t GGal;
    int16_t Phase;      //Modbus
    int16_t FactoryPhase;   //Modbus


} ADS_ChTypeDef;


typedef struct
{

	float ActSum[3][3];

    float DSqSum[3];
    int16_t DRMS[3];
    int16_t DSlope[3];
    int16_t DIncpt[3];
    int16_t DFactorySlope[3];
    int16_t DFactoryIncpt[3];

    int16_t Apparent[6];  //Modbus, updated every 1T
	int16_t Active[6];  //Modbus, updated every 1T
    int16_t Pf[6];    //Modbus, updated every 1T

    int16_t KVA;
    int16_t KWh;
    // float Wh; //wattSS += appP * 1 / 3600; updated every 1s

} ADS_PowerTypeDef;

typedef struct
{
    uint8_t Ch;
	float Raw[128];
	int16_t Res[64]; // modbus, 1s task

//    uint8_t flgSampling;
} ADS_HarmonicsTypeDef;

typedef struct
{
    uint8_t Ch;
    uint8_t Odd;
	float Raw[2][256];
	int16_t Frequency; // modbus, 1s task
} ADS_FundamentalFreqTypeDef;

typedef struct
{
    int16_t Slope;
    int16_t Incpt;

    int16_t FactorySlope;
    int16_t FactoryIncpt;

    int16_t Value;
} ANA_ADC_TypeDef;

typedef enum
{
	DATA,
	REF,
} ANA_ADC_RefEnum;

typedef enum
{    
    CL_AI0,
    CL_AI1,
	PT100_TEMP, // Modbus, updated every 1s

    CL_AO,

	HDC_TEMP,      // Modbus, updated every 1s
	HDC_HUMID,   // Modbus, updated every 1s

    LOGIC_X0,
    LOGIC_X1,
} ANA_ADC_Enum;

void ANA_INIT(void);

HAL_StatusTypeDef ADS_SendCommand(uint16_t opcode, uint16_t *response, uint8_t byteLength);
HAL_StatusTypeDef ADS_ReadSingleRegister(uint8_t addrMask, uint16_t *data, char byteLength);
HAL_StatusTypeDef ADS_WriteSingleRegister(uint8_t addrMask, uint16_t data, uint8_t byteLength);

void ADS_MCLK_Update(void);
void ANA_ADS_INIT(void);
void ANA_ADS_Stop();
void ANA_ADS_Restart();
void ANA_ADS_Restart2();
HAL_StatusTypeDef ANA_ADS_SPI_DMA_Start();
HAL_StatusTypeDef ANA_ADS_Update();

void ANA_ADS_Ratio_Update(void);
void ADS_Constant_Update(void);
void ADS_CalculateRMS_UpdateGain_FindPtoP(); // 1T, 16.6ms * 6
void ADS_CalculateHalfRMS_UpdateGain(); // 0.5T, 16.6ms
void ADS_Calculate_Power(); // 1T, 16.6ms * 6

void ADS_PhaseDir_Update(void);

void ANA_DSP(void);
void ADS_HA_Ch_Update(void);
void ADS_HA_Update(void);
void ADS_FF_Update(void);
HAL_StatusTypeDef ADS_Harmonic_Analysis(ADS_HarmonicsTypeDef *H);
HAL_StatusTypeDef ADS_Find_FundamentalFreq(ADS_FundamentalFreqTypeDef *F);

void Assert_RMS(int16_t *value, int16_t min, int16_t max);
void Assert_REAL(int16_t* value, int16_t min, int16_t max);
void Assert_ADS(float* value, float cutOff);


void ANA_ADC_INIT(void);
void ANA_ADC_Stop();
void ANA_ADC_Update();

void PT100_UpdateEvery20ms(); // 20ms, 1s modbus
void CL_UpdateEvery20ms(); // 20ms, 0.1s modbus
void LogicIn_UpdateEvery20ms(); // 20ms, 0.1s
void HDC_UpdateEvery1s(); // 1s

void Assert_Slope(int16_t* value);

//LogicIn

//HDC2010

HAL_StatusTypeDef HDC_WriteReg(uint8_t addr, uint8_t data);
HAL_StatusTypeDef HDC_ReadReg(uint8_t addr, uint8_t* data);
HAL_StatusTypeDef HDC_Read_Data(uint8_t slvAddr, uint8_t regAddr, int length);
//HAL_StatusTypeDef HDC_SOFTRESET();
HAL_StatusTypeDef HDC_INIT();
HAL_StatusTypeDef HDC_GetData();

#endif /* INC_ELE_ANALOG_H_ */
