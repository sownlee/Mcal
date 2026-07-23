/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: CDD_Uart.c
 *
 * Description: Implementation of CDD_Uart High Level layer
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

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/

#include "CDD_Uart.h"
#if (UART_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif
#include "CDD_Uart_VersionInfo.h"

/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/
/* Common Published Information */
#define CDD_UART_VENDOR_ID_C                      15U
#define CDD_UART_MODULE_ID_C                      255U

/* AUTOSAR release version information */
#define CDD_UART_AR_RELEASE_MAJOR_VERSION_C       4U
#define CDD_UART_AR_RELEASE_MINOR_VERSION_C       4U 
#define CDD_UART_AR_RELEASE_REVISION_VERSION_C    0U 

/* File version information */
#define CDD_UART_SW_MAJOR_VERSION_C               1U 
#define CDD_UART_SW_MINOR_VERSION_C               0U 
#define CDD_UART_SW_PATCH_VERSION_C               0U 
/***********************************************************************************************************************
 *                                                 FILE VERSION CHECK
 **********************************************************************************************************************/

/**
 * @brief Check if Uart.c and Uart_VersionInfo.h are of the same version
 */
#if ((CDD_UART_SW_MAJOR_VERSION_C != CDD_UART_SW_MAJOR_VERSION) || \
     (CDD_UART_SW_MINOR_VERSION_C != CDD_UART_SW_MINOR_VERSION) || \
     (CDD_UART_SW_PATCH_VERSION_C != CDD_UART_SW_PATCH_VERSION))
#error "Inconsistent Software Versions of Uart.c and Uart_VersionInfo.h"
#endif

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                      EXTERN
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                       LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                  LOCAL CONSTANTS
 **********************************************************************************************************************/

#if (STD_ON == UART_PRECOMPILE_SUPPORT)
#define START_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"
/**
 * @brief  Extern variable to get data from generated config
 */
extern CDD_Uart_ConfigType CDD_Uart_g_c_Config_st;
#define STOP_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"
#endif

/***********************************************************************************************************************
 *                                                  LOCAL VARIABLES
 **********************************************************************************************************************/

#define START_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/**
 * @brief  Static pointer to save config set of Uart driver when init.
 */
static CDD_Uart_ConfigType *CDD_Uart_s_c_ConfigPtr_ptr;

#define STOP_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/***********************************************************************************************************************
 *                                                 GLOBAL VARIABLES
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                             LOCAL FUNCTION PROTOTYPES
 **********************************************************************************************************************/

#define START_CODE
#include "MemMap.h"

static Std_ReturnType Uart_ValidateInitFunction
(
    uint8 para_CoreId_u8,
    CDD_Uart_ConfigType *para_c_Config_ptr
);

#define STOP_CODE
#include "MemMap.h"

/***********************************************************************************************************************
 *                                                  LOCAL FUNCTION
 **********************************************************************************************************************/


#define START_CODE
#include "MemMap.h"

/**
 *  @brief          The function will validate CDD_Uart_g_c_Config_st parameter.
 *
 *  @details        
 *                  Service ID:        None
 *                  SRS ID:            None
 *                  Design ID:         Uart_ValidateInitFunction_Activity
 *                  Sync/Async:        Synchronous
 *                  Reentrancy:        Non Reentrant
 *
 *  @arg            uint8   
 *  @param[in]      para_CoreId_u8     Core current
 *  @arg            CDD_Uart_ConfigType*   
 *  @param[in]      para_c_Config_ptr  Pointer to a CDD_Uart_ConfigType structure
 *
 *  @return         Std_ReturnType     
 *  @retval         E_OK               The function call is valid                               
 *  @retval         E_NOT_OK           The function call is invalid                             
 *
 *  @note           None
 *  
 *  @pre            None
 *
 *  @post           None
 *
 **/
static Std_ReturnType Uart_ValidateInitFunction
(
    uint8 para_CoreId_u8,
    CDD_Uart_ConfigType *para_c_Config_ptr
)
{
    Std_ReturnType l_ReturnValue_u8 = (Std_ReturnType)E_NOT_OK;
    CDD_Uart_ConfigType *l_Config_ptr = para_c_Config_ptr;

    #if (UART_PRECOMPILE_SUPPORT == STD_OFF)
    if (NULL_PTR == l_Config_ptr)
    {
        l_ReturnValue_u8 = (Std_ReturnType)E_NOT_OK;
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_INIT, UART_E_INIT_FAILED);
    }
    else
    {
        l_ReturnValue_u8 = (Std_ReturnType)E_OK;
    }
    #else /* UART_PRECOMPILE_SUPPORT == STD_ON */
    
    if (NULL_PTR != l_Config_ptr)
    {
        l_ReturnValue_u8 = (Std_ReturnType)E_NOT_OK;
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_INIT, UART_E_INIT_FAILED);
    }
    else
    {
        l_ReturnValue_u8 = (Std_ReturnType)E_OK;
    }
    #endif /* (UART_PRECOMPILE_SUPPORT == STD_ON) */

    #if (STD_ON == UART_PRECOMPILE_SUPPORT)
    /* Assign generated global variable in Pre-Compile to l_Config_ptr */
    l_Config_ptr = &CDD_Uart_g_c_Config_st;
    #endif

    if (E_OK == l_ReturnValue_u8)
    {
        /* Validate Core */
        #if (STD_ON == UART_MULTICORE_SUPPORT)
            /* Check if exist core Id in core list */
            if ((uint8)1 != l_Config_ptr->CoreList_ptr[para_CoreId_u8])
            {
                l_ReturnValue_u8 = (Std_ReturnType)E_NOT_OK;
                /* Report UART_E_WRONG_CORE error to DET */
                #if (STD_ON == UART_DEV_ERROR_DETECT)
                    (void)Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_INIT, UART_E_WRONG_CORE);
                #endif /* (STD_ON == UART_DEV_ERROR_DETECT) */
            }
            else
            {
                l_ReturnValue_u8 = (Std_ReturnType)E_OK;
            }
        #else
            /* Check if don't exist core id in core list */
            if ((uint8)0 != l_Config_ptr->CoreList_ptr[para_CoreId_u8])
            {
                l_ReturnValue_u8 = (Std_ReturnType)E_NOT_OK;
                /* Report UART_E_WRONG_CORE error to DET */
                #if (STD_ON == UART_DEV_ERROR_DETECT)
                    (void)Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_INIT, UART_E_WRONG_CORE);
                #endif /* (STD_ON == UART_DEV_ERROR_DETECT) */
            }
            else
            {
                l_ReturnValue_u8 = (Std_ReturnType)E_OK;
            }
        #endif /*STD_ON == UART_MULTICORE_SUPPORT*/
    }

    /* Avoid Misra violation */
    (void)para_CoreId_u8;
    (void)l_Config_ptr;

    return l_ReturnValue_u8;
}

#define STOP_CODE
#include "MemMap.h"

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
)
{
    CDD_Uart_ConfigType *l_c_Config_ptr = NULL_PTR;
    uint8 l_CoreId_u8;
    Std_ReturnType l_ErrorStatus_u8;

    /* Get current core id */
    l_CoreId_u8 = Uart_GetCoreID();

    /* Validate ConfigPtr pointer parameter */
    l_ErrorStatus_u8 = Uart_ValidateInitFunction(l_CoreId_u8, ConfigPtr);

    if ((Std_ReturnType)E_OK == l_ErrorStatus_u8)
    {
        #if (STD_ON == UART_PRECOMPILE_SUPPORT)
            /* Assign local pointer equal address of global generated pointer. */
            l_c_Config_ptr = &CDD_Uart_g_c_Config_st;
        #else
            /* Assign local pointer equal address of ConfigPtr parameter */
            l_c_Config_ptr = ConfigPtr;
        #endif /* (STD_ON == UART_PRECOMPILE_SUPPORT) */

        /* Initialize Uart driver */
        (void)Uart_Ipc_Init(l_c_Config_ptr->CDDUartIpcConfig_ptr);
    }

    /* Save generated Uart config to global pointer contain information of Uart config set */
    CDD_Uart_s_c_ConfigPtr_ptr = l_c_Config_ptr;
}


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
)
{
    #if (UART_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR != CDD_Uart_s_c_ConfigPtr_ptr)
    {
        /* Check if para_ConfigNumber_u32 configuration is valid. */ 
        if (para_ConfigNumber_u32 < CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigNumber_u32)    
        {
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
            SchM_Enter_Uart_UART_EXCLUSIVE_AREA_00();
            Uart_Ipc_SetConfig(&(*CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigSet_ptr)[para_ConfigNumber_u32]);
            SchM_Exit_Uart_UART_EXCLUSIVE_AREA_00();
    #if (UART_DEV_ERROR_DETECT == STD_ON)
        }
        else
        {
            (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_SETCONFIG, UART_E_PARAM_CONFIG_NUMBER);
        }
    }
    else
    {
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_SETCONFIG, UART_E_UNINIT);
    }
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
}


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
)
{
    Std_ReturnType l_ReturnValue_u8 = E_NOT_OK;

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR != CDD_Uart_s_c_ConfigPtr_ptr)
    {
        /* Check if para_ConfigNumber_u32 configuration is valid. */ 
        if (para_ConfigNumber_u32 < CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigNumber_u32)    
        {
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

            if (NULL_PTR == para_Buffer_ptr)
            {
                #if (UART_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ASYNCSEND, UART_E_PARAM_POINTER);
                #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
            }
            else if (0U == para_BufferSize_u32)
            {
                #if (UART_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ASYNCSEND, UART_E_INVALID_PARAMETER);
                #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
            }
            else
            {
                l_ReturnValue_u8 = Uart_Ipc_AsyncSend(&(*CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigSet_ptr)[para_ConfigNumber_u32], para_Buffer_ptr, para_BufferSize_u32);
            }

    #if (UART_DEV_ERROR_DETECT == STD_ON)
        }
        else
        {
            (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ASYNCSEND, UART_E_PARAM_CONFIG_NUMBER);
        }
    }
    else
    {
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ASYNCSEND, UART_E_UNINIT);
    }
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

    return l_ReturnValue_u8;
}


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
)
{
    Std_ReturnType l_ReturnValue_u8 = E_NOT_OK;

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR != CDD_Uart_s_c_ConfigPtr_ptr)
    {
        /* Check if para_ConfigNumber_u32 configuration is valid. */ 
        if (para_ConfigNumber_u32 < CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigNumber_u32)    
        {
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

            if (NULL_PTR == para_Buffer_ptr)
            {
                #if (UART_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ASYNCRECEIVE, UART_E_PARAM_POINTER);
                #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
            }
            else if (0U == para_BufferSize_u32)
            {
                #if (UART_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ASYNCRECEIVE, UART_E_INVALID_PARAMETER);
                #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
            }
            else
            {
                l_ReturnValue_u8 = Uart_Ipc_AsyncReceive(&(*CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigSet_ptr)[para_ConfigNumber_u32], para_Buffer_ptr, para_BufferSize_u32);
            }

    #if (UART_DEV_ERROR_DETECT == STD_ON)
        }
        else
        {
            (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ASYNCRECEIVE, UART_E_PARAM_CONFIG_NUMBER);
        }
    }
    else
    {
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ASYNCRECEIVE, UART_E_UNINIT);
    }
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

    return l_ReturnValue_u8;
}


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
)
{
    Std_ReturnType l_ReturnValue_u8 = E_NOT_OK;

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR != CDD_Uart_s_c_ConfigPtr_ptr)
    {
        /* Check if para_ConfigNumber_u32 configuration is valid. */ 
        if (para_ConfigNumber_u32 < CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigNumber_u32)    
        {
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

            if (NULL_PTR == para_Buffer_ptr)
            {
                #if (UART_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_SYNCSEND, UART_E_PARAM_POINTER);
                #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
            }
            else if (0U == para_BufferSize_u32)
            {
                #if (UART_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_SYNCSEND, UART_E_INVALID_PARAMETER);
                #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
            }
            else
            {
                l_ReturnValue_u8 = Uart_Ipc_SyncSend(&(*CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigSet_ptr)[para_ConfigNumber_u32], para_Buffer_ptr, para_BufferSize_u32);
            }

    #if (UART_DEV_ERROR_DETECT == STD_ON)
        }
        else
        {
            (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_SYNCSEND, UART_E_PARAM_CONFIG_NUMBER);
        }
    }
    else
    {
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_SYNCSEND, UART_E_UNINIT);
    }
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

    return l_ReturnValue_u8;
}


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
)
{
    Std_ReturnType l_ReturnValue_u8 = E_NOT_OK;

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR != CDD_Uart_s_c_ConfigPtr_ptr)
    {
        /* Check if para_ConfigNumber_u32 configuration is valid. */ 
        if (para_ConfigNumber_u32 < CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigNumber_u32)    
        {
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

            if (NULL_PTR == para_Buffer_ptr)
            {
                #if (UART_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_SYNCRECEIVE, UART_E_PARAM_POINTER);
                #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
            }
            else if (0U == para_BufferSize_u32)
            {
                #if (UART_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_SYNCRECEIVE, UART_E_INVALID_PARAMETER);
                #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */
            }
            else
            {
                l_ReturnValue_u8 = Uart_Ipc_SyncReceive(&(*CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigSet_ptr)[para_ConfigNumber_u32], para_Buffer_ptr, para_BufferSize_u32);
            }

    #if (UART_DEV_ERROR_DETECT == STD_ON)
        }
        else
        {
            (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_SYNCRECEIVE, UART_E_PARAM_CONFIG_NUMBER);
        }
    }
    else
    {
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_SYNCRECEIVE, UART_E_UNINIT);
    }
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

    return l_ReturnValue_u8;
}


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
)
{
    Std_ReturnType l_ReturnValue_u8 = E_NOT_OK;

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR != CDD_Uart_s_c_ConfigPtr_ptr)
    {
        /* Check if para_ConfigNumber_u32 configuration is valid. */ 
        if (para_ConfigNumber_u32 < CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigNumber_u32)    
        {
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

        l_ReturnValue_u8 = Uart_Ipc_ChangeBaudrate(&(*CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigSet_ptr)[para_ConfigNumber_u32], para_Baudrate_e);

    #if (UART_DEV_ERROR_DETECT == STD_ON)
        }
        else
        {
            (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_CHANGEBAUDRATE, UART_E_PARAM_CONFIG_NUMBER);
        }
    }
    else
    {
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_CHANGEBAUDRATE, UART_E_UNINIT);
    }
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

    return l_ReturnValue_u8;
}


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
Uart_ErrorCodeType Uart_GetErrorStatus(void)
{
    Uart_ErrorCodeType l_ErrorCode_e = UART_ERRORCODE_NO_ERROR;

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR != CDD_Uart_s_c_ConfigPtr_ptr)
    {
        l_ErrorCode_e = CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->UartState_st.ErrorCode_e;
    }
    else
    {
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_GETERRORSTATUS, UART_E_UNINIT);
    }
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

    return l_ErrorCode_e;
}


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
)
{
    Std_ReturnType l_ReturnValue_u8 = E_NOT_OK;

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR != CDD_Uart_s_c_ConfigPtr_ptr)
    {
        /* Check if para_ConfigNumber_u32 configuration is valid. */ 
        if (para_ConfigNumber_u32 < CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigNumber_u32)    
        {
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

        l_ReturnValue_u8 = Uart_Ipc_Abort(&(*CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigSet_ptr)[para_ConfigNumber_u32]);

    #if (UART_DEV_ERROR_DETECT == STD_ON)
        }
        else
        {
            (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ABORT, UART_E_PARAM_CONFIG_NUMBER);
        }
    }
    else
    {
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ABORT, UART_E_UNINIT);
    }
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

    return l_ReturnValue_u8;
}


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
)
{
    Std_ReturnType l_ReturnValue_u8 = E_NOT_OK;

    #if (UART_DEV_ERROR_DETECT == STD_ON)
    if (NULL_PTR != CDD_Uart_s_c_ConfigPtr_ptr)
    {
        /* Check if para_ConfigNumber_u32 configuration is valid. */ 
        if (para_ConfigNumber_u32 < CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigNumber_u32)    
        {
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

        l_ReturnValue_u8 = Uart_Ipc_DeInit(&(*CDD_Uart_s_c_ConfigPtr_ptr->CDDUartIpcConfig_ptr->UartIpConfig_ptr->c_ConfigSet_ptr)[para_ConfigNumber_u32]);

    #if (UART_DEV_ERROR_DETECT == STD_ON)
        }
        else
        {
            (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ABORT, UART_E_PARAM_CONFIG_NUMBER);
        }
    }
    else
    {
        (void) Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_ABORT, UART_E_UNINIT);
    }
    #endif /* (UART_DEV_ERROR_DETECT == STD_ON) */

    return l_ReturnValue_u8;
}

#if (UART_GETVERSION_INFO_API == STD_ON)
/**
 *  @brief          This function to get version info.
 *
 *  @details
 *                  Service ID:        0x01
 *                  SRS ID:            SWS_Uart_HuLa_XXXXX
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
)
{
     uint8 l_InstanceId = 0x0U;

    /* Validate Versioninfo parameter */
    if (NULL_PTR != versioninfo)
    {
        /* Copy version information to output pointer */
        (versioninfo)->sw_major_version = (uint8)CDD_UART_SW_MAJOR_VERSION;
        (versioninfo)->sw_minor_version = (uint8)CDD_UART_SW_MINOR_VERSION;
        (versioninfo)->sw_patch_version = (uint8)CDD_UART_SW_PATCH_VERSION;
        (versioninfo)->vendorID         = (uint16)CDD_UART_VENDOR_ID;
        (versioninfo)->moduleID         = (uint16)CDD_UART_MODULE_ID;
    }
    else
    {
          #if (STD_ON == UART_DEV_ERROR_DETECT)
               /* Report UART_E_PARAM_POINTER error to DET */
               (void)Det_ReportError((uint16)CDD_UART_MODULE_ID, UART_INSTANCE, UART_SID_GET_VERSION_INFO, UART_E_PARAM_POINTER);
           #endif /* (STD_ON == UART_DEV_ERROR_DETECT) */
    }
}
#endif /* (UART_GETVERSION_INFO_API == STD_ON) */


#define STOP_CODE
#include "MemMap.h"

#ifdef __cplusplus
}
#endif

/*--------------------------------------------------- EOF ------------------------------------------------------------*/