/*
 * FreeModbus Libary: BARE Port
 * Copyright (C) 2006 Christian Walter <wolti@sil.at>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * File: $Id: portevent.c,v 1.1 2006/08/22 21:35:13 wolti Exp $
 */

/* ----------------------- Modbus includes ----------------------------------*/
//#include "mb.h"
//#include "mbport.h"
//
///* ----------------------- Variables ----------------------------------------*/
//static eMBEventType eQueuedEvent;
//static BOOL     xEventInQueue;
//
///* ----------------------- Start implementation -----------------------------*/
//BOOL
//xMBPortEventInit( void )
//{
//    xEventInQueue = FALSE;
//    return TRUE;
//}
//
//BOOL
//xMBPortEventPost( eMBEventType eEvent )
//{
//    xEventInQueue = TRUE;
//    eQueuedEvent = eEvent;
//    return TRUE;
//
//}
//
//BOOL
//xMBPortEventGet( eMBEventType * eEvent )
//{
//    BOOL            xEventHappened = FALSE;
//
//    if( xEventInQueue )
//    {
//        *eEvent = eQueuedEvent;
//        xEventInQueue = FALSE;
//        xEventHappened = TRUE;
//    }
//    return xEventHappened;
//}
#include "port.h"
#include "mb.h"
#include "mbport.h"

/* ===== 설정: 큐 크기 ===== */
#ifndef MB_EVENT_QSIZE
#define MB_EVENT_QSIZE 128
#endif

#if (MB_EVENT_QSIZE < 2)
#error "MB_EVENT_QSIZE must be >= 2"
#endif

/* ===== 내부 상태 ===== */
static volatile eMBEventType xEventQueue[MB_EVENT_QSIZE];
static volatile USHORT usHead = 0;   /* dequeue 위치 */
static volatile USHORT usTail = 0;   /* enqueue 다음 위치 */
static volatile USHORT usCount = 0;  /* 현재 저장 개수 */

/* 진단용: 큐 풀 상태에서 드롭된 이벤트 수 */
static volatile ULONG  ulEventDropCount = 0;
#undef ENTER_CRITICAL_SECTION
#undef EXIT_CRITICAL_SECTION
#define ENTER_CRITICAL_SECTION() ( __disable_irq() )
#define EXIT_CRITICAL_SECTION()  ( __enable_irq() )
/* ===== API 구현 ===== */

/* 큐 초기화 */
BOOL xMBPortEventInit(void)
{
    ENTER_CRITICAL_SECTION();
    usHead = usTail = usCount = 0;
    ulEventDropCount = 0;
    EXIT_CRITICAL_SECTION();
    return TRUE;
}

/* 이벤트 포스트(큐에 넣기)
 * - 성공 TRUE, 큐 풀(포화)이면 최신 이벤트 드롭하고 FALSE
 */
BOOL xMBPortEventPost(eMBEventType eEvent)
{
    BOOL bOK = TRUE;

    ENTER_CRITICAL_SECTION();

    if (usCount < MB_EVENT_QSIZE)
    {
        xEventQueue[usTail] = eEvent;
        usTail = (USHORT)((usTail + 1) % MB_EVENT_QSIZE);
        usCount++;
    }
    else
    {
        /* 큐 가득: 덮어쓰기 금지, 드롭 기록 */
        ulEventDropCount++;
        bOK = FALSE;
    }

    EXIT_CRITICAL_SECTION();
    return bOK;
}

/* 이벤트 가져오기(큐에서 빼기)
 * - 이벤트가 있으면 *peEvent로 넘기고 TRUE, 없으면 FALSE
 */
BOOL xMBPortEventGet(eMBEventType *peEvent)
{
    BOOL bHave = FALSE;

    ENTER_CRITICAL_SECTION();

    if (usCount > 0)
    {
        *peEvent = xEventQueue[usHead];
        usHead = (USHORT)((usHead + 1) % MB_EVENT_QSIZE);
        usCount--;
        bHave = TRUE;
    }
    else
    {
        bHave = FALSE;
    }

    EXIT_CRITICAL_SECTION();
    return bHave;
}

/* (선택) 현재 큐 길이 조회 */
USHORT uxMBPortEventQueuedCount(void)
{
    USHORT n;
    ENTER_CRITICAL_SECTION();
    n = usCount;
    EXIT_CRITICAL_SECTION();
    return n;
}

ULONG ulMBPortEventDropCount(void)
{
    ULONG n;
    ENTER_CRITICAL_SECTION();
    n = ulEventDropCount;
    EXIT_CRITICAL_SECTION();
    return n;
}
