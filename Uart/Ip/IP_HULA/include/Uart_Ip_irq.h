/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: Uart_Ip_irq.h
 *
 * Description: Implementation of Uart_Ip_irq IP Level layer
 *              
 * AutoSAR Version:         4.4.0
 *
 * Compiler: GCC IAR
 *
 * Revision:
 *              Version         Date                Change History
 *              0.9.0          07/04/2024           Initial version
 *
 **********************************************************************************************************************/

#ifndef UART_IP_IRQ_H
#define UART_IP_IRQ_H

#ifdef __cplusplus
 "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES 
 **********************************************************************************************************************/

#include "Uart_Ip_Types.h"


/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                 FILE VERSION CHECK
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                       LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                      EXTERN
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                  LOCAL CONSTANTS
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                  LOCAL VARIABLES
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                 GLOBAL VARIABLES
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                             LOCAL FUNCTION PROTOTYPES
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                  LOCAL FUNCTION
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                  GLOBAL FUNCTION
 **********************************************************************************************************************/

#define START_CODE
#include "MemMap.h"


#if (UART_IP_ENABLE_INTERRUPT == STD_ON)

/**
*@brief  Interrupt of Uart_EventTxComplete_cbk.
*/
#if (UART_EVENTTXCOMPLETE_CBK_ENABLE == STD_ON)
void Uart_EventTxComplete_cbk( Uart_Ip_ConfigType *para_UartConfig_ptr);
#endif

/**
*@brief  Interrupt of Uart_EventRxComplete_cbk.
*/
#if (UART_EVENTRXCOMPLETE_CBK_ENABLE == STD_ON)
void Uart_EventRxComplete_cbk( Uart_Ip_ConfigType *para_UartConfig_ptr);
#endif

/**
*@brief  Interrupt of Uart_EventIdle_cbk.
*/
#if (UART_EVENTIDLE_CBK_ENABLE == STD_ON)
void Uart_EventIdle_cbk( Uart_Ip_ConfigType *para_UartConfig_ptr);
#endif

/**
*@brief  Interrupt of Uart_EventCTS_cbk.
*/
#if (UART_EVENTCTS_CBK_ENABLE == STD_ON)
void Uart_EventCTS_cbk( Uart_Ip_ConfigType *para_UartConfig_ptr);
#endif

/**
*@brief  Interrupt of Uart_EventParityError_cbk.
*/
#if (UART_EVENTPARITYERROR_CBK_ENABLE == STD_ON)
void Uart_EventParityError_cbk( Uart_Ip_ConfigType *para_UartConfig_ptr);
#endif

/**
*@brief  Interrupt of Uart_EventFramingError_cbk.
*/
#if (UART_EVENTFRAMINGERROR_CBK_ENABLE == STD_ON)
void Uart_EventFramingError_cbk( Uart_Ip_ConfigType *para_UartConfig_ptr);
#endif

/**
*@brief  Interrupt of Uart_EventNoiseDetectError_cbk.
*/
#if (UART_EVENTNOISEDETECTERROR_CBK_ENABLE == STD_ON)
void Uart_EventNoiseDetectError_cbk( Uart_Ip_ConfigType *para_UartConfig_ptr);
#endif

/**
*@brief  Interrupt of Uart_EventOverrunError_cbk.
*/
#if (UART_EVENTOVERRUNERROR_CBK_ENABLE == STD_ON)
void Uart_EventOverrunError_cbk( Uart_Ip_ConfigType *para_UartConfig_ptr);
#endif

#endif

#define STOP_CODE
#include "MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* UART_IP_IRQ_H */

/*--------------------------------------------------- EOF ------------------------------------------------------------*/
