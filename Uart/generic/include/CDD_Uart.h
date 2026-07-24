/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: CDD_Uart.h
 *
 * Description: Implementation of CDD Uart High Level layer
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

#ifndef UART_H
#define UART_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES 
 **********************************************************************************************************************/
#include "Uart_Ipc.h"
#include "CDD_Uart_Cfg.h"
/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                 FILE VERSION CHECK
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/
/**
 * @brief  Uart_GetCoreID
 *
 */
#if (STD_ON == UART_MULTICORE_SUPPORT)
    #define Uart_GetCoreID() ((uint8)OsIf_GetCoreID())
#else
    #define Uart_GetCoreID() ((uint8)0UL)
#endif


#if (UART_DEV_ERROR_DETECT == STD_ON)
/*
* API is called with with a NULL value
*/
#define UART_E_PARAM_POINTER             ((uint8)0x0A)

/*
* API service used without module initialization
*/
#define UART_E_UNINIT                    ((uint8)0x0B)

/*
* API service called with wrong parameter
*/
#define UART_E_PARAM_CONFIG              ((uint8)0x0C)

/*
* API service called with wrong init
*/
#define UART_E_INIT_FAILED              ((uint8)0x0D)

/*
* API service called with wrong core
*/
#define UART_E_WRONG_CORE               ((uint8)0x0E)

/*
* API service called with wrong config number DMA
*/
#define UART_E_PARAM_CONFIG_NUMBER     ((uint8)0x0F)

/*
* API service called with wrong parameter
*/
#define UART_E_INVALID_PARAMETER     ((uint8)0x1F)


/**
 * @brief  API service ID for Uart_Init function
 */
#define UART_SID_INIT (uint8)(0U)

/**
 * @brief  API service ID for CDD_Uart_SetConfig function
 */
#define UART_SID_SETCONFIG (uint8)(2U)

/**
 * @brief  API service ID for CDD_Uart_AsyncSend function
 */
#define UART_SID_ASYNCSEND (uint8)(3U)

/**
 * @brief  API service ID for CDD_Uart_AsyncReceive function
 */
#define UART_SID_ASYNCRECEIVE (uint8)(4U)

/**
 * @brief  API service ID for CDD_Uart_SyncSend function
 */
#define UART_SID_SYNCSEND (uint8)(5U)

/**
 * @brief  API service ID for CDD_Uart_SyncReceive function
 */
#define UART_SID_SYNCRECEIVE (uint8)(6U)

/**
 * @brief  API service ID for CDD_Uart_ChangeBaudrate function
 */
#define UART_SID_CHANGEBAUDRATE (uint8)(7U)

/**
 * @brief  API service ID for Uart_GetErrorStatus function
 */
#define UART_SID_GETERRORSTATUS (uint8)(8U)

/**
 * @brief  API service ID for CDD_Uart_Abort function
 */
#define UART_SID_ABORT (uint8)(9U)

/**
 * @brief  API service ID for CDD_Uart_DeInit function
 */
#define UART_SID_DEINIT (uint8)(10U)

/**
 * @brief  API service ID for Uart_GetVersionInfo function
 */
#define UART_SID_GET_VERSION_INFO (uint8)(1U)


#endif

/***********************************************************************************************************************
 *                                       LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                      EXTERN
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                  LOCAL CONSTANTS
 **********************************************************************************************************************/
#if (STD_OFF == UART_PRECOMPILE_SUPPORT)
    #define START_CONFIG_DATA_UNSPECIFIED
    #include "MemMap.h"
        CDD_UART_CONFIG_EXT
    #define STOP_CONFIG_DATA_UNSPECIFIED
    #include "MemMap.h"
#endif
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
 *                  Service ID:        0x00
 *                  SRS ID:            SWS_Uart_HuLa_XXXXX
 *                  Design ID:         CDD_Uart_Init_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            CDD_Uart_ConfigType *  
 *  @param[in]      ConfigPtr         Pointer to configuration structure.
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
void CDD_Uart_Init
(
    CDD_Uart_ConfigType * ConfigPtr
);

/**
 *  @brief          This function sets config uart.
 *
 *  @details
 *                  Service ID:        0x02
 *                  SRS ID:            SWS_Mcl_HuLa_XXXXX
 *                  Design ID:         CDD_Uart_SetConfig_Activity
 *                  Sync/Async:        Asynchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Uart_ConfigSetNumberType
 *  @param[in]      para_ConfigNumber_u32            Config setting ID from config structure to be set.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
void CDD_Uart_SetConfig
(
    Uart_ConfigSetNumberType para_ConfigNumber_u32
);

/**
 *  @brief          This function to Async Send.
 *
 *  @details
 *                  Service ID:        0x03
 *                  SRS ID:            SWS_Mcl_HuLa_XXXXX
 *                  Design ID:         CDD_Uart_AsyncSend_Activity
 *                  Sync/Async:        Asynchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Uart_ConfigSetNumberType
 *  @param[in]      para_ConfigNumber_u32            Config setting ID from config structure to be set.
 *  @arg            uint8*
 *  @param[in]      para_Buffer_ptr                  Pointer to Buffer.
 *  @arg            uint32
 *  @param[in]      para_BufferSize_u32              Size of Bufer.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType CDD_Uart_AsyncSend
(
    Uart_ConfigSetNumberType para_ConfigNumber_u32,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);

/**
 *  @brief          This function to Async Receive.
 *
 *  @details
 *                  Service ID:        0x04
 *                  SRS ID:            SWS_Mcl_HuLa_XXXXX
 *                  Design ID:         CDD_Uart_AsyncReceive_Activity
 *                  Sync/Async:        Asynchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Uart_ConfigSetNumberType
 *  @param[in]      para_ConfigNumber_u32            Config setting ID from config structure to be set.
 *  @arg            uint8*
 *  @param[in]      para_Buffer_ptr                  Pointer to Buffer.
 *  @arg            uint32
 *  @param[in]      para_BufferSize_u32              Size of Bufer.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType CDD_Uart_AsyncReceive
(
    Uart_ConfigSetNumberType para_ConfigNumber_u32,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);


/**
 *  @brief          This function to sync Send.
 *
 *  @details
 *                  Service ID:        0x05
 *                  SRS ID:            SWS_Mcl_HuLa_XXXXX
 *                  Design ID:         CDD_Uart_SyncSend_Activity
 *                  Sync/Async:        Asynchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Uart_ConfigSetNumberType
 *  @param[in]      para_ConfigNumber_u32            Config setting ID from config structure to be set.
 *  @arg            uint8*
 *  @param[in]      para_Buffer_ptr                  Pointer to Buffer.
 *  @arg            uint32
 *  @param[in]      para_BufferSize_u32              Size of Bufer.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType CDD_Uart_SyncSend
(
    Uart_ConfigSetNumberType para_ConfigNumber_u32,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);


/**
 *  @brief          This function to Sync Receive.
 *
 *  @details
 *                  Service ID:        0x06
 *                  SRS ID:            SWS_Mcl_HuLa_XXXXX
 *                  Design ID:         CDD_Uart_SyncReceive_Activity
 *                  Sync/Async:        Asynchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Uart_ConfigSetNumberType
 *  @param[in]      para_ConfigNumber_u32            Config setting ID from config structure to be set.
 *  @arg            uint8*
 *  @param[in]      para_Buffer_ptr                  Pointer to Buffer.
 *  @arg            uint32
 *  @param[in]      para_BufferSize_u32              Size of Bufer.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType CDD_Uart_SyncReceive
(
    Uart_ConfigSetNumberType para_ConfigNumber_u32,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);

/**
 *  @brief          This function to Change Baudrate.
 *
 *  @details
 *                  Service ID:        0x07
 *                  SRS ID:            SWS_Mcl_HuLa_XXXXX
 *                  Design ID:         CDD_Uart_ChangeBaudrate_Activity
 *                  Sync/Async:        Asynchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Uart_ConfigSetNumberType
 *  @param[in]      para_ConfigNumber_u32            Config setting ID from config structure to be set.
 *  @arg            Uart_BaudrateType
 *  @param[in]      para_Baudrate_e                  New baudrate.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType CDD_Uart_ChangeBaudrate
(
    Uart_ConfigSetNumberType para_ConfigNumber_u32,
    Uart_BaudrateType para_Baudrate_e
);


/**
 *  @brief          This function to get error code status.
 *
 *  @details
 *                  Service ID:        0x08
 *                  SRS ID:            SWS_Mcl_HuLa_XXXXX
 *                  Design ID:         Uart_GetErrorStatus_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            None
 *  @param[in]      None
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Uart_ErrorCodeType Uart_GetErrorStatus(void);


/**
 *  @brief          This function to Abort.
 *
 *  @details
 *                  Service ID:        0x09
 *                  SRS ID:            SWS_Mcl_HuLa_XXXXX
 *                  Design ID:         CDD_Uart_Abort_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Uart_ConfigSetNumberType
 *  @param[in]      para_ConfigNumber_u32            Config setting ID from config structure to be set.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType CDD_Uart_Abort
(
    Uart_ConfigSetNumberType para_ConfigNumber_u32
);

/**
 *  @brief          This function to Deinit.
 *
 *  @details
 *                  Service ID:        0x0A
 *                  SRS ID:            SWS_Mcl_HuLa_XXXXX
 *                  Design ID:         CDD_Uart_DeInit_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            Uart_ConfigSetNumberType
 *  @param[in]      para_ConfigNumber_u32            Config setting ID from config structure to be set.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
Std_ReturnType CDD_Uart_DeInit
(
    Uart_ConfigSetNumberType para_ConfigNumber_u32
);

#if (UART_GETVERSION_INFO_API == STD_ON)
/**
 *  @brief          This function get version info.
 *
 *  @details
 *                  Service ID:        0x01
 *                  SRS ID:            SWS_Uart__HuLa_XXXXX
 *                  Design ID:         CDD_Uart_GetVersionInfo_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Reentrant
 *
 *  @arg            Versioninfo *
 *  @param[in]      versioninfo        Pointer to where to store the version information of this module.
 *
 *  @return         None     
 *  @retval         None
 *
 *  @note           None
 *
 *  @pre            None
 *
 *  @post           None
 *
 **/
void CDD_Uart_GetVersionInfo
(
    Std_VersionInfoType * versioninfo
);
#endif /* (UART_GETVERSION_INFO_API == STD_ON) */


#define STOP_CODE
#include "MemMap.h"

#ifdef __cplusplus
}
#endif

#endif /* UART_H */

/*--------------------------------------------------- EOF ------------------------------------------------------------*/
