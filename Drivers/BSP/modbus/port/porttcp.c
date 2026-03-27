/*
* FreeModbus Libary: lwIP Port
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
* File: $Id: porttcp.c,v 1.2 2006/09/04 14:39:20 wolti Exp $
*/

/* ----------------------- System includes ----------------------------------*/
#include <stdio.h>
#include <string.h>

#include "port.h"

/* ----------------------- lwIP includes ------------------------------------*/
#include "lwip/api.h"
#include "lwip/tcp.h"

/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"

/* ----------------------- MBAP Header --------------------------------------*/
#define MB_TCP_UID          6
#define MB_TCP_LEN          4
#define MB_TCP_FUNC         7

/* ----------------------- Defines  -----------------------------------------*/
#define MB_TCP_DEFAULT_PORT 502 /* TCP listening port. */
#define MB_TCP_BUF_SIZE     ( 256 + 7 ) /* Must hold a complete Modbus TCP frame. */

/* ----------------------- Prototypes ---------------------------------------*/
void vMBPortEventClose( void );
void vMBPortLog( eMBPortLogLevel eLevel, const CHAR * szModule, const CHAR * szFmt, ... );
static err_t prvxMBTCPPollCallback(void *arg, struct tcp_pcb *pcb);

/* ----------------------- Static variables ---------------------------------*/
#define MB_TCP_CLIENTS 5
static uint32_t clientLastActivity[MB_TCP_CLIENTS] = {0};
static struct tcp_pcb *pxPCBListen;
static struct tcp_pcb *pxPCBClientToSend;
static struct tcp_pcb *pxPCBClient[MB_TCP_CLIENTS];

static UCHAR    aucTCPBuf[MB_TCP_CLIENTS][MB_TCP_BUF_SIZE];
static USHORT   usTCPBufPos[MB_TCP_CLIENTS];
static USHORT   usTCPBufReceived[MB_TCP_CLIENTS];   

/* ----------------------- Static functions ---------------------------------*/
static err_t    prvxMBTCPPortAccept( void *pvArg, struct tcp_pcb *pxPCB, err_t xErr );
static err_t    prvxMBTCPPortReceive( void *pvArg, struct tcp_pcb *pxPCB, struct pbuf *p, err_t xErr );
static void     prvvMBTCPPortError( void *pvArg, err_t xErr );
extern uint8_t modbusRunFlag;
extern uint8_t modbusDisconnectFlag;

extern uint8_t modbusWatchDog;
extern void DISP_Restart(void);
extern uint8_t pcbindex;
extern void modbuTcpOn(void);
uint8_t acceptFlag = 0;
uint8_t mbClinetNum = 0;
/* ----------------------- Begin implementation -----------------------------*/
BOOL
xMBTCPPortInit( USHORT usTCPPort )
{
  struct tcp_pcb *pxPCBListenNew, *pxPCBListenOld;
  BOOL            bOkay = FALSE;
  USHORT          usPort;
  if( usTCPPort == 0 )
  {
    usPort = MB_TCP_DEFAULT_PORT;
  }
  else
  {
    usPort = ( USHORT ) usTCPPort;
  }
  
  if( (pxPCBListenNew = pxPCBListenOld = tcp_new(  ) ) == NULL )
  {      
    /* Can't create TCP socket. */
    bOkay = FALSE;
  }
  else if( tcp_bind( pxPCBListenNew, IP_ADDR_ANY, ( u16_t ) usPort ) != ERR_OK )
  {      
    /* Bind failed - Maybe illegal port value or in use. */
    ( void )tcp_close( pxPCBListenNew );
   // ( void )tcp_close( pxPCBListenOld );
    bOkay = FALSE;
    //tcp_abandon(pxPCBListenNew);
  //  modbuTcpOn();
  }
  else if( ( pxPCBListenNew = tcp_listen( pxPCBListenNew ) ) == NULL )
  {      
    ( void )tcp_close( pxPCBListenOld );
    bOkay = FALSE;
  }
  else
  {     
    /* Register callback function for new clients. */
    tcp_accept( pxPCBListenNew, prvxMBTCPPortAccept );
 //   tcp_accept( pxPCBListenNew2, prvxMBTCPPortAccept );
    /* Everything okay. Set global variable. */
    pxPCBListen = pxPCBListenNew;     
 //   pxPCBListen = pxPCBListenNew2;
  }
  
  bOkay = TRUE;
  return bOkay;
}

void
prvvMBPortReleaseClient( struct tcp_pcb *pxPCB )
{
  if( pxPCB != NULL )
  {
	if(pcbindex > 0)
	pcbindex--;
    if( tcp_close( pxPCB ) != ERR_OK )
    {
      tcp_abort( pxPCB );
    }
    
    for(int i = 0; i < MB_TCP_CLIENTS; i++)
    {
      if( pxPCB == pxPCBClient[i])
      {
        pxPCBClient[i] = NULL;
      }      
    }    
    
    if( pxPCB == pxPCBListen )
    {
      pxPCBListen = NULL;
    }
    
   // memp_free(MEMP_TCP_PCB, pxPCB);

  }
}

void
vMBTCPPortClose(  )
{
  /* Shutdown any open client sockets. */
  for(int i = 0; i < MB_TCP_CLIENTS; i++)
  {
    prvvMBPortReleaseClient( pxPCBClient[i] );
//    if( tcp_close( pxPCBClient[i] ) != ERR_OK )
//    {
//      tcp_abort( pxPCBClient[i] );
//    }
    pxPCBClient[i] = NULL;
    //pxPCBListen = NULL;
    usTCPBufPos[i] = 0;
    usTCPBufReceived[i] = 0;
  }  
  
  /* Shutdown or listening socket. */
  prvvMBPortReleaseClient( pxPCBListen );
  
  /* Release resources for the event queue. */
 // vMBPortEventClose();
}

void
vMBTCPPortDisable( void )
{
  for(int i = 0; i < MB_TCP_CLIENTS; i++)
  {
    prvvMBPortReleaseClient( pxPCBClient[i] );
  }
}

err_t
prvxMBTCPPortAccept( void *pvArg, struct tcp_pcb *pxPCB, err_t xErr )
{
  err_t error;
  acceptFlag = 1;
  if( xErr != ERR_OK )
  {
	  acceptFlag = 0;
    return xErr;
  }

  /* Find first pxPCBClient whose value is null */

//  if(pcbindex >= 5)
//  {
//	  DISP_Restart();
//  }
  for(int i = 0; i < MB_TCP_CLIENTS; i++)
  {

	if( pxPCBClient[i] == NULL )
	{

	  /* Register the client. */
	  prvvMBPortReleaseClient( pxPCBClient[i] );
	  pxPCBClient[i] = pxPCB;

	  /* Set up the receive function prvxMBTCPPortReceive( ) to be called when data
	  * arrives.
	  */
	  tcp_recv( pxPCB, prvxMBTCPPortReceive );

	  /* Register error handler. */
	  tcp_err( pxPCB, prvvMBTCPPortError );
      tcp_poll( pxPCB, prvxMBTCPPollCallback, 10 );

	  /* Set callback argument later used in the error handler. */
	  tcp_arg( pxPCB, pxPCB );

	  /* Reset the buffers and state variables. */
	  usTCPBufPos[i] = 0;
	  usTCPBufReceived[i] = 0;

	  if(pcbindex < 5)
 	  pcbindex ++;

	  error = ERR_OK;
	  acceptFlag = 0;

	  return error;
	}
  }
  acceptFlag = 0;
  return ERR_CONN;
}

/* Called in case of an unrecoverable error. In any case we drop the client
* connection. */
void
prvvMBTCPPortError( void *pvArg, err_t xErr )
{
  struct tcp_pcb *pxPCB = pvArg;
  
  if( pxPCB != NULL )
  {
    prvvMBPortReleaseClient( pxPCB );
  }
}

//err_t
//prvxMBTCPPortReceive( void *pvArg, struct tcp_pcb *pxPCB, struct pbuf *p, err_t xErr )
//{
//  USHORT usLength;
//  USHORT usIndex;
//
//  err_t error = xErr;
//  modbusWatchDog = 0;
////  if( modbusRunFlag != 0)
////  {
////	pbuf_free( p );
////    return error;
////  }
//  if( error != ERR_OK)
//  {
//	 // pbuf_free( p );
//    return error;
//  }
//
//  /* If pbuf is NULL then remote end has closed connection. */
//  if( p == NULL )
//  {
//    prvvMBPortReleaseClient( pxPCB );
//    return ERR_OK;
//  }
//
//  /* Acknowledge that we have received the data bytes. */
//  tcp_recved( pxPCB, p->len );
//  /* Find an index of PCB */
//  for(int i=0; i < MB_TCP_CLIENTS; i++)
//  {
//      if(pxPCBClient[i] == pxPCB) {
//          clientLastActivity[i] = sys_now();
//          usIndex = i;
//          break;
//      }
//  }
//
//  /* Check for internal buffer overflow. In case of an error drop the client.*/
//  if( ( usTCPBufPos[usIndex] + p->len ) >= MB_TCP_BUF_SIZE )
//  {
//    prvvMBPortReleaseClient( pxPCB );
//    error = ERR_OK;
//  }
//  else
//  {
//    memcpy( &aucTCPBuf[usIndex][usTCPBufPos[usIndex]], p->payload, p->len );
//    usTCPBufPos[usIndex] += p->len;
//
//    /* If we have received the MBAP header we can analyze it and calculate
//    * the number of bytes left to complete the current request. If complete
//    * notify the protocol stack.
//    */
//    if( usTCPBufPos[usIndex] >= MB_TCP_FUNC )
//    {
//      /* Length is a byte count of Modbus PDU (function code + data) and the
//      * unit identifier. */
//      usLength = aucTCPBuf[usIndex][MB_TCP_LEN] << 8U;
//      usLength |= aucTCPBuf[usIndex][MB_TCP_LEN + 1];
//
//      /* Is the frame already complete. */
//      if( usTCPBufPos[usIndex] < ( MB_TCP_UID + usLength ) )
//      {
//      }
//      else if( usTCPBufPos[usIndex] == ( MB_TCP_UID + usLength ) )
//      {
//        /* Set message received flag */
//        usTCPBufReceived[usIndex] = 1;
//        /* Set pointer for response */
//        pxPCBClientToSend = pxPCBClient[usIndex];
//        ( void )xMBPortEventPost( EV_FRAME_RECEIVED );
//      }
//      else
//      {
//        /* This should not happen. We can't deal with such a client and
//        * drop the connection for security reasons.
//        */
//
//       // prvvMBPortReleaseClient( pxPCB );
//
//        /*   Ŷ    پ           ߻  Ȯ  ,  ̷       ׳  Packet   Drop  ϵ         */
//        usTCPBufPos[usIndex] = 0;
//      }
//    }
//  }
//  pbuf_free( p );
//  return error;
//}
err_t
prvxMBTCPPortReceive( void *pvArg, struct tcp_pcb *pxPCB, struct pbuf *p, err_t xErr )
{
  USHORT usLength;
  USHORT usIndex;

  err_t error = xErr;
  modbusWatchDog = 0;

  /* Propagate any receive error immediately. */
  if( error != ERR_OK )
  {
    return error;
  }

  /* Remote closed the connection. */
  if( p == NULL )
  {
    prvvMBPortReleaseClient( pxPCB );
    return ERR_OK;
  }

  /* Total length across the pbuf chain. */
  u16_t tot = p->tot_len;

  if( tot == 0 )
  {
    pbuf_free( p );
    return ERR_OK;
  }

  /* Locate client index and refresh last-activity. */
  int found = -1;
  for( int i = 0; i < MB_TCP_CLIENTS; i++ )
  {
    if( pxPCBClient[i] == pxPCB )
    {
      clientLastActivity[i] = sys_now();
      found = i;
      break;
    }
  }
  if( found < 0 )
  {
    pbuf_free( p );
    return ERR_OK;
  }
  usIndex = (USHORT)found;

  /* Prevent internal buffer overflow for this client. */
  if( ( usTCPBufPos[usIndex] + tot ) > MB_TCP_BUF_SIZE )
  {
    /* We did NOT consume the bytes -> do NOT call tcp_recved() */
    prvvMBPortReleaseClient( pxPCB );
    pbuf_free( p );
    return ERR_OK;
  }

  /* Copy the entire pbuf chain into our linear buffer. */
  pbuf_copy_partial( p, &aucTCPBuf[usIndex][usTCPBufPos[usIndex]], tot, 0 );
  usTCPBufPos[usIndex] += tot;

  /* NOW report exactly what we consumed. */
  tcp_recved( pxPCB, tot );

  /* --- MBAP length inspection to decide if at least one full ADU exists --- */
  if( usTCPBufPos[usIndex] >= MB_TCP_FUNC )
  {
    /* MBAP Length = UnitID + PDU(Function+Data) */
    usLength  = (USHORT)aucTCPBuf[usIndex][MB_TCP_LEN] << 8U;
    usLength |= (USHORT)aucTCPBuf[usIndex][MB_TCP_LEN + 1];

    USHORT frame = (USHORT)( MB_TCP_UID + usLength );

    if( usTCPBufPos[usIndex] < frame )
    {
      /* Not complete yet: wait for more bytes. */
    }
    else
    {
      /* >= frame:
         - == frame : exactly one full ADU present
         -  > frame : first ADU complete AND there is leftover (next ADU start)
         In BOTH cases, signal "frame received" to upper stack.
         The actual slicing (moving leftover forward) is handled in xMBTCPPortGetRequest().
      */
      usTCPBufReceived[usIndex] = 1;
      pxPCBClientToSend = pxPCBClient[usIndex];
      (void)xMBPortEventPost( EV_FRAME_RECEIVED );
    }
  }

  pbuf_free( p );
  return error;
}

//BOOL
//xMBTCPPortGetRequest( UCHAR ** ppucMBTCPFrame, USHORT * usTCPLength )
//{
//  for(int i = 0; i < MB_TCP_CLIENTS; i++)
//  {
//    if(usTCPBufReceived[i] == 1)
//    {
//      *ppucMBTCPFrame = &aucTCPBuf[i][0];
//      *usTCPLength = usTCPBufPos[i];
//
//      /* Reset the buffer. */
//      usTCPBufPos[i] = 0;
//      usTCPBufReceived[i] = 0;
//
//      return TRUE;
//    }
//  }
//
//  return FALSE;
//}

BOOL
xMBTCPPortGetRequest( UCHAR ** ppucMBTCPFrame, USHORT * usTCPLength )
{
  for( int i = 0; i < MB_TCP_CLIENTS; i++ )
  {
    if( usTCPBufReceived[i] == 1 )
    {
      /* We must verify that at least one full ADU is present at buf[0..pos). */
      if( usTCPBufPos[i] < MB_TCP_FUNC )
      {
        /* Not enough for MBAP/func inspection; keep waiting. */
        usTCPBufReceived[i] = 0;
        return FALSE;
      }

      /* Parse MBAP Length = UnitID + PDU(Function+Data). */
      USHORT usLength  = (USHORT)aucTCPBuf[i][MB_TCP_LEN] << 8U;
      usLength        |= (USHORT)aucTCPBuf[i][MB_TCP_LEN + 1];
      USHORT frame     = (USHORT)( MB_TCP_UID + usLength );

      /* Defensive checks. */
      if( usLength == 0 || frame > MB_TCP_BUF_SIZE )
      {
        /* Malformed; reset this client buffer. */
        usTCPBufPos[i]      = 0;
        usTCPBufReceived[i] = 0;
        return FALSE;
      }

      if( usTCPBufPos[i] < frame )
      {
        /* Not complete; wait for more data. */
        usTCPBufReceived[i] = 0;
        return FALSE;
      }

      /* --- At least one full ADU is available at the front of the buffer. --- */
      *ppucMBTCPFrame = &aucTCPBuf[i][0];
      *usTCPLength    = frame;

      /* Slice: move leftover (if any) to the front for the next call. */
      USHORT remain = (USHORT)( usTCPBufPos[i] - frame );
      if( remain > 0 )
      {
        memmove( &aucTCPBuf[i][0], &aucTCPBuf[i][frame], remain );
      }
      usTCPBufPos[i] = remain;

      /* If after slicing, another complete ADU is already present, keep the flag set
         so the upper layer can call GetRequest() again immediately. Otherwise clear it. */
      if( remain >= MB_TCP_FUNC )
      {
        USHORT nLen  = (USHORT)aucTCPBuf[i][MB_TCP_LEN] << 8U;
        nLen        |= (USHORT)aucTCPBuf[i][MB_TCP_LEN + 1];
        USHORT nFrm  = (USHORT)( MB_TCP_UID + nLen );
        usTCPBufReceived[i] = ( remain >= nFrm ) ? 1 : 0;
      }
      else
      {
        usTCPBufReceived[i] = 0;
      }

      return TRUE;
    }
  }
  return FALSE;
}

BOOL
xMBTCPPortSendResponse( const UCHAR * pucMBTCPFrame, USHORT usTCPLength )
{
  BOOL bFrameSent = FALSE;
  
  if( pxPCBClientToSend )
  {
    /* Make sure we can send the packet. */
    assert( tcp_sndbuf( pxPCBClientToSend ) >= usTCPLength );
    
    if( tcp_write( pxPCBClientToSend, pucMBTCPFrame, ( u16_t ) usTCPLength, TCP_WRITE_FLAG_COPY ) == ERR_OK )
    {
      /* Make sure data gets sent immediately. */
      ( void )tcp_output( pxPCBClientToSend );
      bFrameSent = TRUE;
    }
    else
    {
      /* Drop the connection in case of an write error. */
      prvvMBPortReleaseClient( pxPCBClientToSend );
    }
  }
  
  pxPCBClientToSend = NULL;  
  return bFrameSent;
}


static err_t prvxMBTCPPollCallback(void *arg, struct tcp_pcb *pcb) {
    uint32_t now = sys_now();
    for (int i = 0; i < MB_TCP_CLIENTS; ++i) {
        if (pxPCBClient[i] == pcb) {
            if ((now - clientLastActivity[i]) > 30000) { // 30초 무응답
                prvvMBPortReleaseClient(pcb);
                return ERR_ABRT;
            }
        }
    }
    return ERR_OK;
}
