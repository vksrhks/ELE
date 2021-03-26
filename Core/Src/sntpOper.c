///**
// * @file
// * SNTP client module
// *
// */
//
///*
// * Redistribution and use in source and binary forms, with or without modification,
// * are permitted provided that the following conditions are met:
// *
// * 1. Redistributions of source code must retain the above copyright notice,
// *    this list of conditions and the following disclaimer.
// * 2. Redistributions in binary form must reproduce the above copyright notice,
// *    this list of conditions and the following disclaimer in the documentation
// *    and/or other materials provided with the distribution.
// * 3. The name of the author may not be used to endorse or promote products
// *    derived from this software without specific prior written permission.
// *
// * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR IMPLIED
// * WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
// * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT
// * SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
// * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT
// * OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
// * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING
// * IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
// * OF SUCH DAMAGE.
// *
// * This file is part of the lwIP TCP/IP stack.
// *
// */
//
//#include "lwip/sys.h"
//#include "lwip/sockets.h"
//
//#include <string.h>
//#include <time.h>
//#include "Display.h"
//#include "inet.h"
//#include "sntp.h"
////#include "stm32f7xx_hal.h"
///** This is an example of a "SNTP" client (with socket API).
// *
// * For a list of some public NTP servers, see this link :
// * http://support.ntp.org/bin/view/Servers/NTPPoolServers
// *
// */
//
///**
// * SNTP_DEBUG: Enable debugging for SNTP.
// */
//#ifndef SNTP_DEBUG
//#define SNTP_DEBUG                  LWIP_DBG_ON
//#endif
//
///** SNTP server port */
//#ifndef SNTP_PORT
//#define SNTP_PORT                   123
//#endif
//
///** SNTP server address as IPv4 address in "u32_t" format */
//#ifndef SNTP_SERVER_ADDRESS
//#define SNTP_SERVER_ADDRESS         inet_addr("203.248.240.103") /* pool.ntp.org */
//#endif
//
///** SNTP receive timeout - in milliseconds */
//#ifndef SNTP_RECV_TIMEOUT
//#define SNTP_RECV_TIMEOUT           3000
//#endif
//
///** SNTP update delay - in milliseconds */
//#ifndef SNTP_UPDATE_DELAY
//#define SNTP_UPDATE_DELAY           600000
//#endif
//
///** SNTP macro to change system time and/or the update the RTC clock */
//#ifndef SNTP_SYSTEM_TIME
//#define SNTP_SYSTEM_TIME(t)
//#endif
//
///* SNTP protocol defines */
//#define SNTP_MAX_DATA_LEN           48
//#define SNTP_RCV_TIME_OFS           32
//#define SNTP_LI_NO_WARNING          0x00
//#define SNTP_VERSION               (4/* NTP Version 4*/<<3)
//#define SNTP_MODE_CLIENT            0x03
//#define SNTP_MODE_SERVER            0x04
//#define SNTP_MODE_BROADCAST         0x05
//#define SNTP_MODE_MASK              0x07
//
///* number of seconds between 1900 and 1970 */
//#define DIFF_SEC_1900_1970         (2208988800)
//
//extern RTC_HandleTypeDef hrtc;
//extern RTC_TimeTypeDef sTime;
//extern RTC_DateTypeDef sDate;
//extern uint8_t B2D(uint8_t byte);
//extern uint8_t D2B(uint8_t byte);
//extern WC_TypeDef wt[];
//extern uint8_t sntpFlag;
//extern Main_Register OSRegister[2048];
///**
// * SNTP processing
// */
//
//
//static void sntp_process( time_t t)
//{
//
//
//	//t = t + (wt[TIME_OnOff].setValue * 3600);
//
//	uint32_t sntpDate , sntpYear, sntpDays;
//	uint32_t sntpTime;
//
//	int16_t leapDay[3];
//
//
//	uint8_t MonthDay[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
//
//	sntpDate = t / 86400; // t/ 24 *60 * 60
//	sntpTime = t % 86400; //  t % (24 * 60 * 60)
//
//	sTime.Hours = D2B(sntpTime/(3600));
//	sTime.Minutes = D2B((sntpTime % 3600) / 60);
//	sTime.Seconds = D2B((sntpTime % 3600) % 60);
//
//	sntpYear = sntpDate / 365 ;
//	sDate.Year = D2B(sntpYear - 100);
//
//	leapDay[0] = (sntpYear  - 2)/ 4;
//	leapDay[1] = - (sntpYear / 100);
//	leapDay[2] = (sntpYear + 300) / 400;
//
//	if((((sntpYear + 1900) % 4 == 0) && ((sntpYear + 1900) % 100 != 0)) || ((sntpYear + 1900) % 400 == 0))
//	{
//		MonthDay[1] = 29;
//	}
//
//
//	sntpDays = (sntpDate % 365) - (leapDay[0] + leapDay[1] + leapDay[2]);
//
//
//	for(uint8_t i = 0 ; i < 13 ; i ++)
//	{
//		if(sntpDays < MonthDay[i])
//		{
//			sDate.Month = D2B(i  + 1);
//			sDate.Date = D2B(sntpDays + 1);
//			break;
//		}
//		else
//		{
//			sntpDays = sntpDays - MonthDay[i];
//		}
//	}
//
//	HAL_RTC_SetTime(&hrtc, &sTime, FORMAT_BCD);
//	HAL_RTC_SetDate(&hrtc, &sDate, FORMAT_BCD);
//
//}
//
///**
// * SNTP request
// */
//void sntp_requestOper()
//{
//	//ip_addr_t addr;
////	u32_t              sntp_server_address;
////	char temp[16];
////	sntp_setoperatingmode(SNTP_OPMODE_POLL);
////	//sprintf(temp,"%03d.%03d.%03d.%03d",*OSRegister[OS_SNTP_IP1].addr,*OSRegister[OS_SNTP_IP2].addr,*OSRegister[OS_SNTP_IP3].addr,*OSRegister[OS_SNTP_IP4].addr);
////	sprintf(temp,"%03d.%03d.%03d.%03d",203,248,240,103);
////	sntp_server_address = inet_addr(temp);
////	sntp_setserver(0, &sntp_server_address);
////	sntp_init();
//
//
////	int                sock;
////	struct sockaddr_in local;
////	struct sockaddr_in to;
////	int                tolen;
////	int                size;
////	int                timeout;
////	u8_t               sntp_request [SNTP_MAX_DATA_LEN];
////	u8_t               sntp_response[SNTP_MAX_DATA_LEN];
////	u32_t              sntp_server_address;
////	u32_t              timestamp;
////	time_t             t;
////	char temp[16];
////	/* initialize SNTP server address */
////	sprintf(temp,"%03d.%03d.%03d.%03d",*OSRegister[OS_SNTP_IP1].addr,*OSRegister[OS_SNTP_IP2].addr,*OSRegister[OS_SNTP_IP3].addr,*OSRegister[OS_SNTP_IP4].addr);
////
////	sntp_server_address = inet_addr(temp);
////
////
////	/* if we got a valid SNTP server address... */
////	if (sntp_server_address!=0)
////	{
////		/* create new socket */
////		sock = socket( AF_INET, SOCK_DGRAM, 0);
////		if (sock>=0)
////		{
////			/* prepare local address */
////			memset(&local, 0, sizeof(local));
////			local.sin_family      = AF_INET;
////			local.sin_port        = htons(INADDR_ANY);
////			local.sin_addr.s_addr = htonl(INADDR_ANY);
////
////			/* bind to local address */
////			if (bind( sock, (struct sockaddr *)&local, sizeof(local))==0)
////			{
////				/* set recv timeout */
////				timeout = SNTP_RECV_TIMEOUT;
////				setsockopt( sock, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));
////
////				/* prepare SNTP request */
////				memset( sntp_request, 0, sizeof(sntp_request));
////				sntp_request[0] = SNTP_LI_NO_WARNING | SNTP_VERSION | SNTP_MODE_CLIENT;
////
////				/* prepare SNTP server address */
////				memset(&to, 0, sizeof(to));
////				to.sin_family      = AF_INET;
////				to.sin_port        = htons(SNTP_PORT);
////				to.sin_addr.s_addr = sntp_server_address;
////
////				/* send SNTP request to server */
////				if (sendto( sock, sntp_request, sizeof(sntp_request), 0, (struct sockaddr *)&to, sizeof(to))>=0)
////				{
////					/* receiveo SNTP server response */
////					tolen = sizeof(to);
////					size  = recvfrom( sock, sntp_response, sizeof(sntp_response), 0, (struct sockaddr *)&to, (socklen_t *)&tolen);
////
////					/* if the response size is good */
////					if (size == SNTP_MAX_DATA_LEN)
////					{
////						/* if this is a SNTP response... */
////						if (((sntp_response[0] & SNTP_MODE_MASK) == SNTP_MODE_SERVER) || ((sntp_response[0] & SNTP_MODE_MASK) == SNTP_MODE_BROADCAST))
////						{
////							/* extract GMT time from response */
////							SMEMCPY( &timestamp, (sntp_response+SNTP_RCV_TIME_OFS), sizeof(timestamp));
////							t = (ntohl(timestamp)); //- DIFF_SEC_1900_1970);
////
////							/* do time processing */
////							sntp_process(t);
////
////						}
////						else
////						{
////							LWIP_DEBUGF( SNTP_DEBUG, ("sntp_request: not response frame code\n"));
////						}
////					}
////					else
////					{
////						LWIP_DEBUGF( SNTP_DEBUG, ("sntp_request: not recvfrom==%i\n", errno));
////					}
////				}
////				else
////				{
////					LWIP_DEBUGF( SNTP_DEBUG, ("sntp_request: not sendto==%i\n", errno));
////				}
////			}
////			/* close the socket */
////
////			closesocket(sock);
////		}
////	}
////	sntpFlag =0;
//}
//
///**
// * SNTP thread
// */
////static void sntp_thread(void *arg)
////{
////	LWIP_UNUSED_ARG(arg);
////
////	if(sntpFlag == 0 && wt[TIME_OnOff].setValue > -12)
////	{
////		sntpFlag = 1;
////		sntp_request();
////	}
////}
////
////void sntp_init(void)
////{
////	//sntp_process(3800273230);
////	//sntp_request();
//// //  sys_thread_new("sntp_thread", sntp_thread, NULL, 512, -2);
////}
