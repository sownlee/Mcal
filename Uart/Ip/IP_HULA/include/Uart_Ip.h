/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: Uart_Ip.h
 *
 * Description: Implementation of Uart_Ip IP Level layer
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

#ifndef UART_IP_H
#define UART_IP_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES 
 **********************************************************************************************************************/

#include "Uart_Hw.h"
#include "Uart_Ip_Cfg.h"
#include "SchM_Uart.h"
#include "Os.h"

#include "Uart_Ip_irq.h"

#if (UART_IP_ENABLE_DEM_REPORT_ERROR_STATUS == STD_ON)
#include "Dem.h"
#endif /* (UART_IP_ENABLE_DEM_REPORT_ERROR_STATUS == STD_ON) */

#if (UART_IP_ENABLE_DMA == STD_ON)
#include "CDD_Mcl.h"
#endif /* (UART_IP_ENABLE_DMA == STD_ON) */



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

#define START_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"
/**
 * @brief   Export IPC configurations.
 */
UART_IP_CONFIG_EXT
#define STOP_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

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

/**
 *  @brief          Initializes the Uart Driver module.
 *
 *  @details
 *                  Service ID:        N/A
 *                  SRS ID:            UART_IP_XXXXX
 *                  Design ID:         Uart_Ipc_Init_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            const Uart_Dma_Ip_ConfigType *  
 *  @param[in]      para_UartIpConfig_ptr         Pointer to configuration structure.
 *
 *  @return         void     
 *  @retval         None    
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Uart_Ip_Init
(
    Uart_Ip_ConfigType *para_UartIpConfig_ptr
);

/**
 *  @brief          This function sets config for Uart.
 *
 *  @details
 *                  Service ID:        N/A
 *                  SRS ID:            UART_IP_XXXXX
 *                  Design ID:         Uart_Ip_SetUartConfig_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            const Uart_Ip_EachConfigType *  
 *  @param[in]      para_UartConfig_ptr         Pointer to configuration structure.
 *
 *  @return         void     
 *  @retval         None    
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Uart_Ip_SetUartConfig
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr
);

/**
 *  @brief          This function to Async Send.
 *
 *  @details
 *                  Service ID:        N/A
 *                  SRS ID:            UART_IP_XXXXX
 *                  Design ID:         Uart_Ip_AsyncSend_Activity
 *                  Sync/Async:        Asynchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            const Uart_Ip_EachConfigType *  
 *  @param[in]      para_UartConfig_ptr              Pointer to configuration structure.
 *  @arg            uint8 *
 *  @param[in]      para_Buffer_ptr                  Pointer to Buffer.
 *  @arg            uint32
 *  @param[in]      para_BufferSize_u32              Size of Bufer.
 *
 *  @return         void     
 *  @retval         None    
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType Uart_Ip_AsyncSend
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);

/**
 *  @brief          This function to Async Receive.
 *
 *  @details
 *                  Service ID:        N/A
 *                  SRS ID:            UART_IP_XXXXX
 *                  Design ID:         Uart_Ip_AsyncReceive_Activity
 *                  Sync/Async:        Asynchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            const Uart_Ip_EachConfigType *  
 *  @param[in]      para_UartConfig_ptr              Pointer to configuration structure.
 *  @arg            uint8 *
 *  @param[in]      para_Buffer_ptr                  Pointer to Buffer.
 *  @arg            uint32
 *  @param[in]      para_BufferSize_u32              Size of Bufer.
 *
 *  @return         void     
 *  @retval         None    
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType Uart_Ip_AsyncReceive
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);


/**
 *  @brief          This function to Sync Send.
 *
 *  @details
 *                  Service ID:        N/A
 *                  SRS ID:            UART_IP_XXXXX
 *                  Design ID:         Uart_Ip_SyncSend_Activity
 *                  Sync/Async:        Asynchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            const Uart_Ip_EachConfigType *  
 *  @param[in]      para_UartConfig_ptr              Pointer to configuration structure.
 *  @arg            uint8 *
 *  @param[in]      para_Buffer_ptr                  Pointer to Buffer.
 *  @arg            uint32
 *  @param[in]      para_BufferSize_u32              Size of Bufer.
 *
 *  @return         void     
 *  @retval         None    
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType Uart_Ip_SyncSend
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);


/**
 *  @brief          This function to Sync Receive.
 *
 *  @details
 *                  Service ID:        N/A
 *                  SRS ID:            UART_IP_XXXXX
 *                  Design ID:         Uart_Ip_SyncReceive_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            const Uart_Ip_EachConfigType *  
 *  @param[in]      para_UartConfig_ptr              Pointer to configuration structure.
 *  @arg            uint8 *
 *  @param[in]      para_Buffer_ptr                  Pointer to Buffer.
 *  @arg            uint32
 *  @param[in]      para_BufferSize_u32              Size of Bufer.
 *
 *  @return         void     
 *  @retval         None    
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType Uart_Ip_SyncReceive
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);

/**
 *  @brief          This function to Change Baudrate.
 *
 *  @details
 *                  Service ID:        N/A
 *                  SRS ID:            UART_IP_XXXXX
 *                  Design ID:         Uart_Ip_ChangeBaudrate_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            const Uart_Ip_EachConfigType *  
 *  @param[in]      para_UartConfig_ptr              Pointer to configuration structure.
 *  @arg            Uart_Ip_BaudrateType
 *  @param[in]      para_Baudrate_e                  New baudrate.
 *
 *  @return         void     
 *  @retval         None    
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType Uart_Ip_ChangeBaudrate
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    Uart_Ip_BaudrateType para_Baudrate_e
);

/**
 *  @brief          This function to Abort.
 *
 *  @details
 *                  Service ID:        N/A
 *                  SRS ID:            UART_IP_XXXXX
 *                  Design ID:         Uart_Ip_Abort_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            const Uart_Ip_EachConfigType *  
 *  @param[in]      para_UartConfig_ptr              Pointer to configuration structure.
 *
 *  @return         void     
 *  @retval         None    
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType Uart_Ip_Abort
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr
);

/**
 *  @brief          This function to DeInit.
 *
 *  @details
 *                  Service ID:        N/A
 *                  SRS ID:            UART_IP_XXXXX
 *                  Design ID:         Uart_Ip_DeInit_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            const Uart_Ip_EachConfigType *  
 *  @param[in]      para_UartConfig_ptr              Pointer to configuration structure.
 *
 *  @return         void     
 *  @retval         None    
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType Uart_Ip_DeInit
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr
);

/**
 *  @brief          This function is call in ISR handle.
 *
 *  @details
 *                  Service ID:        N/A
 *                  SRS ID:            UART_IP_XXXXX
 *                  Design ID:         Uart_Ip_InterruptISRHandling_Activity
 *                  Sync/Async:        Asynchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Uart_ConfigSetNumberType
 *  @param[in]      para_ConfigNumber_u32            Config setting ID from config structure to be set.
 *
 *  @return         void     
 *  @retval         None    
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
void Uart_Ip_InterruptISRHandling
(
    const Uart_Ip_ConfigSetNumberType para_ConfigNumber_u32
);

#define STOP_CODE
#include "MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* UART_IP_H */

/*--------------------------------------------------- EOF ------------------------------------------------------------*/
