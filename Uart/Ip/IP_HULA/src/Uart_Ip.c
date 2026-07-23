/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: Uart_Ip.c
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

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/

#include "Uart_Ip.h"
#include "Uart_Ip_VersionInfo.h"
#include "Common.h"

#if(STD_ON == UART_IP_USERMODE_SUPPORT)
#include "OsIf_Internal.h"
#endif

/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                 FILE VERSION CHECK
 **********************************************************************************************************************/

#ifndef DISABLE_EXTERNAL_VERSION_CHECK
/**
 * @brief Check if Uart_Ip.c and Uart_Ip_Cfg.h are of the same version
 */
#if ((UART_IP_SW_MAJOR_VERSION != UART_IP_CFG_SW_MAJOR_VERSION) || \
     (UART_IP_SW_MINOR_VERSION != UART_IP_CFG_SW_MINOR_VERSION) || \
     (UART_IP_SW_PATCH_VERSION != UART_IP_CFG_SW_PATCH_VERSION))
#error "Inconsistent Software Versions of Uart_Ip.c and Uart_Ip_Cfg.h"
#endif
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

/***********************************************************************************************************************
 *                                                  LOCAL VARIABLES
 **********************************************************************************************************************/

#define START_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

static Uart_Ip_ConfigType *Uart_Ip_s_c_Config_ptr;

#define STOP_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/***********************************************************************************************************************
 *                                                 GLOBAL VARIABLES
 **********************************************************************************************************************/
#define START_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/* Event Tx Complete callback */
void (*EventTxCompleteCallback)(Uart_Ip_ConfigType *para_UARTConfig_ptr);       

/* Event Rx Complete callbackk */
void (*EventRxCompleteCallback)(Uart_Ip_ConfigType *para_UARTConfig_ptr);   

/* Event Idle callback */
void (*EventIdleCallback)(Uart_Ip_ConfigType *para_UARTConfig_ptr);      

/* Event CTS callback */
void (*EventCTSCallback)(Uart_Ip_ConfigType *para_UARTConfig_ptr);  

/* Event Parity Error callback  */
void (*EventParityErrorCallback)(Uart_Ip_ConfigType *para_UARTConfig_ptr);      

/* Event Framing Error callback */
void (*EventFramingErrorCallback)(Uart_Ip_ConfigType *para_UARTConfig_ptr); 

/* Event Noise Detect Error callback */
void (*EventNoiseDetectErrorCallback)(Uart_Ip_ConfigType *para_UARTConfig_ptr); 

/* Event Overrun Error callback */
void (*EventOverrunErrorCallback)(Uart_Ip_ConfigType *para_UARTConfig_ptr); 

boolean g_SetDmaConfigFlag_b = FALSE;

#define STOP_VAR_CLEARED_UNSPECIFIED
#include "MemMap.h"

/***********************************************************************************************************************
 *                                             LOCAL FUNCTION PROTOTYPES
 **********************************************************************************************************************/

#define START_CODE
#include "MemMap.h"

static void Mcu_Ip_StartTimeout
(
    uint32 *para_StartTimeOut_ptr,
    uint32 *para_ElapsedTimeOut_ptr,
    uint32 *para_TimeoutTicksOut_ptr,
    uint32  para_TimeoutUs_u32
);

static boolean Mcu_Ip_TimeoutExpired
(
    uint32 *para_StartTimeInOut_ptr,
    uint32 *para_ElapsedTimeInOut_ptr,
    uint32 para_TimeoutTicks_u32
);

static void Uart_Ip_SetBaudrate
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    Uart_Ip_BaudrateType para_Baudrate_e
);

static boolean Uart_Ip_UpdateUartConfigset
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr
);

static uint8 Uart_Ip_StartSendDataUsingInterrupt
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);

static uint8 Uart_Ip_StartSendDataUsingDma
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);

static uint8 Uart_Ip_StartReceiveDataUsingInterrupt
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);

static uint8 Uart_Ip_StartReceiveDataUsingDma
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
);

static void Uart_Ip_AssignFunctionInterruptCallBack(void);

static void Uart_Ip_ResetStateErrorStruct(void);

#define STOP_CODE
#include "MemMap.h"

/***********************************************************************************************************************
 *                                                  LOCAL FUNCTION
 **********************************************************************************************************************/


#define START_CODE
#include "MemMap.h"


static void Mcu_Ip_StartTimeout
(
    uint32 *para_StartTimeOut_ptr,
    uint32 *para_ElapsedTimeOut_ptr,
    uint32 *para_TimeoutTicksOut_ptr,
    uint32  para_TimeoutUs_u32
)
{
    (void)GetCounterValue(0,para_StartTimeOut_ptr);
    *para_ElapsedTimeOut_ptr  = 0U;
    *para_TimeoutTicksOut_ptr = para_TimeoutUs_u32;
}

static boolean Mcu_Ip_TimeoutExpired
(
    uint32 *para_StartTimeInOut_ptr,
    uint32 *para_ElapsedTimeInOut_ptr,
    uint32 para_TimeoutTicks_u32
)
{
   (void)GetElapsedValue(0,para_StartTimeInOut_ptr,para_ElapsedTimeInOut_ptr);
    
    return ((*para_ElapsedTimeInOut_ptr >= para_TimeoutTicks_u32)? TRUE : FALSE);
}

static void Uart_Ip_AssignFunctionInterruptCallBack(void)
{ 
     /* Interrupt Handler */
     #if (UART_IP_ENABLE_INTERRUPT == STD_ON)
          /**
          *@brief  Interrupt of Uart_EventTxComplete_cbk.
          */
          #if (UART_EVENTTXCOMPLETE_CBK_ENABLE == STD_ON)
               EventTxCompleteCallback = &Uart_EventTxComplete_cbk;
          #else 
               EventTxCompleteCallback = NULL_PTR;
          #endif

          /**
          *@brief  Interrupt of Uart_EventRxComplete_cbk.
          */
          #if (UART_EVENTRXCOMPLETE_CBK_ENABLE == STD_ON)
               EventRxCompleteCallback = &Uart_EventRxComplete_cbk;
          #else 
               EventTxCompleteCallback = NULL_PTR;
          #endif

          /**
          *@brief  Interrupt of Uart_EventIdle_cbk.
          */
          #if (UART_EVENTIDLE_CBK_ENABLE == STD_ON)
               EventIdleCallback = &Uart_EventIdle_cbk;
          #else 
               EventIdleCallback = NULL_PTR;
          #endif

          /**
          *@brief  Interrupt of Uart_EventCTS_cbk.
          */
          #if (UART_EVENTCTS_CBK_ENABLE == STD_ON)
               EventCTSCallback = &Uart_EventCTS_cbk;
          #else 
               EventCTSCallback = NULL_PTR;
          #endif

          /**
          *@brief  Interrupt of Uart_EventParityError_cbk.
          */
          #if (UART_EVENTPARITYERROR_CBK_ENABLE == STD_ON)
               EventParityErrorCallback = &Uart_EventParityError_cbk;
          #else 
               EventParityErrorCallback = NULL_PTR;
          #endif

          /**
          *@brief  Interrupt of Uart_EventFramingError_cbk.
          */
          #if (UART_EVENTFRAMINGERROR_CBK_ENABLE == STD_ON)
               EventFramingErrorCallback = &Uart_EventFramingError_cbk;
          #else 
               EventFramingErrorCallback = NULL_PTR;
          #endif

          /**
          *@brief  Interrupt of Uart_EventNoiseDetectError_cbk.
          */
          #if (UART_EVENTNOISEDETECTERROR_CBK_ENABLE == STD_ON)
               EventNoiseDetectErrorCallback = &Uart_EventNoiseDetectError_cbk;
          #else 
               EventNoiseDetectErrorCallback = NULL_PTR;
          #endif

          /**
          *@brief  Interrupt of Uart_EventOverrunError_cbk.
          */
          #if (UART_EVENTOVERRUNERROR_CBK_ENABLE == STD_ON)
               EventOverrunErrorCallback = &Uart_EventOverrunError_cbk;
          #else 
               EventOverrunErrorCallback = NULL_PTR;
          #endif
     #endif
}

static void Uart_Ip_SetBaudrate
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    Uart_Ip_BaudrateType para_Baudrate_e
)
{
     uint32 l_PeripheralClock_u32 = 0;
     uint32 l_USARTDIV_u32 = 0;
     uint32 l_Mantissa_u32 = 0;
     uint32 l_Fraction_u32 = 0;
     uint32 l_BaudRate_u32 = 0;
     uint32 l_BRR_u32 = 0;
     Uart_Ip_ControllerType l_Controller_e;

     l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;
     l_BaudRate_u32 = (uint32)para_Baudrate_e;

     l_PeripheralClock_u32 = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.ClockFrequencyFromMcu_u32;

     if (Uart_Hw_GetOverSampling(l_Controller_e) == USART_OVER_SAMPLING_16)
     {
          l_USARTDIV_u32 = ((25 * l_PeripheralClock_u32) / (4 *l_BaudRate_u32));
     }
     else if (Uart_Hw_GetOverSampling(l_Controller_e) == USART_OVER_SAMPLING_8)
     {
          l_USARTDIV_u32 = ((25 * l_PeripheralClock_u32) / (2 *l_BaudRate_u32));
     }

     /* Mantissa */
     l_Mantissa_u32 = l_USARTDIV_u32 / 100U;
     l_BRR_u32 |= (l_Mantissa_u32 << 4U);

     /* Fraction */
     l_Fraction_u32 = (l_USARTDIV_u32 - (l_Mantissa_u32 * 100U));

     if (Uart_Hw_GetOverSampling(l_Controller_e) == USART_OVER_SAMPLING_16)
     {
          l_Fraction_u32 = ((( l_Fraction_u32 * 16U) + 50U) / 100U) & ((uint8_t)0x0FU);
     }
     else if (Uart_Hw_GetOverSampling(l_Controller_e) == USART_OVER_SAMPLING_8)
     {
          l_Fraction_u32 = ((( l_Fraction_u32 * 8U) + 50U) / 100U)& ((uint8_t)0x07U);
     }
     l_BRR_u32 |=  l_Fraction_u32;

     /* Setting Baudrate */
     Uart_Hw_SettingBaudrate(l_Controller_e, l_BRR_u32);
}


static boolean Uart_Ip_UpdateUartConfigset
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr
)
{
     Uart_Ip_ControllerType l_Controller_e;
     boolean l_ReturnValue_b = TRUE;

     if (NULL_PTR != para_UartConfig_ptr)
     {
          l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;

          /* Setting for Begin CR1 */
          /* Setting Direction */
          if (USART_MODE_ONLY_TX == para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartDirection_e)
          {
               Uart_Hw_SettingDirectionTx(l_Controller_e);
          }
          else if (USART_MODE_ONLY_RX == para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartDirection_e)
          {
               Uart_Hw_SettingDirectionRx(l_Controller_e);
          }
          else if (USART_MODE_TXRX == para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartDirection_e)
          {
               Uart_Hw_SettingDirectionTx(l_Controller_e);
               Uart_Hw_SettingDirectionRx(l_Controller_e);
          }
          
          /* Setting Word length */ 
          Uart_Hw_SettingWordLength(l_Controller_e, para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartWordLength_e);

          /* Setting Setting Parity */ 
          Uart_Hw_SettingParity(l_Controller_e, para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartParityControl_e);

          /* Setting OverSampling */ 
          Uart_Hw_SettingOverSampling(l_Controller_e, para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartOverSampling_e);


          /* Setting for Begin CR2 */
          /* Setting Stop bit */ 
          Uart_Hw_SettingStopBit(l_Controller_e, para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartNumberOfStopBits_e);


          /* Setting for Begin CR3 */
          /* Setting HW Flow Control */ 
          Uart_Hw_SettingHWFlowControl(l_Controller_e, para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartHWFlowControl_e);

          
          /* Set Baudrate */
          Uart_Ip_SetBaudrate(para_UartConfig_ptr, para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartBaudrate_e);

          /* Enable Uart */
          Uart_Hw_EnableUart(l_Controller_e);
          

          /* Clean all flag in SR register */
          Uart_Hw_CleanAllFlag(l_Controller_e);

          l_ReturnValue_b = TRUE;
     }
     else
     {
          l_ReturnValue_b = FALSE;
     }
     
     return l_ReturnValue_b;
}

static void Uart_Ip_ResetStateErrorStruct(void)
{
     UART_IP_DEV_ASSERT(NULL_PTR != Uart_Ip_s_c_Config_ptr);

     /* Reset State machine */
     Uart_Ip_s_c_Config_ptr->UartState_st.StateMachine_e = UART_DRIVER_UNINIT;

     /* Reset Error of Driver */
     Uart_Ip_s_c_Config_ptr->UartState_st.ErrorCode_e = UART_ERRORCODE_NO_ERROR;

     /* Reset Struct Interrupt */
     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b = FALSE;
     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b = FALSE;
}

static uint8 Uart_Ip_StartSendDataUsingInterrupt
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
)
{
     Uart_Ip_ControllerType l_Controller_e;
     l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;
               

     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxLength_u32 = para_BufferSize_u32;
     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxBuff_ptr = para_Buffer_ptr;
     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b = TRUE;

     /* Enable interrupt for TXE (Transmit Data Register Empty) */
     Uart_Hw_EnableTXE(l_Controller_e);

     /* Enable interrupt for TC (Transmission Complete) */
     Uart_Hw_EnableTC(l_Controller_e);

     return E_OK;
}

static uint8 Uart_Ip_StartSendDataUsingDma
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
)
{
     Uart_Ip_ControllerType l_Controller_e;
     l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;
               
     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b = TRUE;

     #if (UART_IP_ENABLE_DMA == STD_ON)
     /* Set config for DMA */
     Mcl_SetDmaConfig(para_UartConfig_ptr->c_Ip_ConfigUart_ptr.DmaConfigNumberTx_u32);

     /* Start transfer from Buffer to DR register */
     Mcl_StartDmaTransfer(para_UartConfig_ptr->c_Ip_ConfigUart_ptr.DmaConfigNumberTx_u32, (uint32)para_Buffer_ptr, (uint32)(Uart_Hw_GetBaseAddressDR(l_Controller_e)), para_BufferSize_u32);

     /* Enable DMA Request for TX send data */
     Uart_Hw_EnableRequestTxDMA(l_Controller_e);
     #endif

     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b = FALSE;

     return E_OK;
}


static uint8 Uart_Ip_StartReceiveDataUsingInterrupt
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
)
{
     Uart_Ip_ControllerType l_Controller_e;
     l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;
               

     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxLength_u32 = para_BufferSize_u32;
     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxBuff_ptr = para_Buffer_ptr;
     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b = TRUE;

     /* Read DR register to RXNE is SET */
     Uart_Hw_ReadDataFromDR(l_Controller_e);

     /* Enable interrupt for RXNE (Receive Data Ready to be Read) */
     Uart_Hw_EnableRXNE(l_Controller_e);

     return (E_OK);
}

static uint8 Uart_Ip_StartReceiveDataUsingDma
(
    const Uart_Ip_EachConfigType *para_UartConfig_ptr,
    uint8* para_Buffer_ptr,
    uint32 para_BufferSize_u32
)
{
     Uart_Ip_ControllerType l_Controller_e;
     l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;
               
     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b = TRUE;

     #if (UART_IP_ENABLE_DMA == STD_ON)

     if (g_SetDmaConfigFlag_b == FALSE)
     {
          /* Set config for DMA */
          Mcl_SetDmaConfig(para_UartConfig_ptr->c_Ip_ConfigUart_ptr.DmaConfigNumberRx_u32);

          g_SetDmaConfigFlag_b = TRUE;
     }

     /* Start transfer from DR to Buffer register */
     Mcl_StartDmaTransfer(para_UartConfig_ptr->c_Ip_ConfigUart_ptr.DmaConfigNumberRx_u32, (uint32)(Uart_Hw_GetBaseAddressDR(l_Controller_e)), (uint32)para_Buffer_ptr , para_BufferSize_u32);

     /* Enable DMA Request for RX send data */
     Uart_Hw_EnableRequestRxDMA(l_Controller_e);
     #endif

     Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b = FALSE;

     return E_OK;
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
)
{
     UART_IP_DEV_ASSERT(NULL_PTR != para_UartIpConfig_ptr);

     /* Assign config for local ip config */
     Uart_Ip_s_c_Config_ptr = para_UartIpConfig_ptr;

     /* Assing Function Interrupt Callback */
     Uart_Ip_AssignFunctionInterruptCallBack();

     /* Reset State machine and Error */
     Uart_Ip_ResetStateErrorStruct();

     /* Init for configset Zero */
     (void)Uart_Ip_UpdateUartConfigset(&(*Uart_Ip_s_c_Config_ptr->c_ConfigSet_ptr)[0]);

     /* Change StateMachine driver to INIT */
     Uart_Ip_s_c_Config_ptr->UartState_st.StateMachine_e = UART_DRIVER_INIT;
}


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
)
{
     UART_IP_DEV_ASSERT(NULL_PTR != para_UartConfig_ptr);

     if (NULL_PTR != Uart_Ip_s_c_Config_ptr)
     {
          (void)Uart_Ip_UpdateUartConfigset(para_UartConfig_ptr);
     }
}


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
)
{
     Std_ReturnType l_ReturnValue_u8 = E_OK;

     UART_IP_DEV_ASSERT(NULL_PTR != para_UartConfig_ptr);
     UART_IP_DEV_ASSERT(NULL_PTR != para_Buffer_ptr);
     UART_IP_DEV_ASSERT(0U != para_BufferSize_u32);

     if (Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b == TRUE)
     {
          Uart_Ip_s_c_Config_ptr->UartState_st.ErrorCode_e = UART_ERRORCODE_BUSY_ERROR;
          UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_BUSY_ERROR_CB_ID);
          l_ReturnValue_u8 = E_NOT_OK;
     }

     if (l_ReturnValue_u8 == E_OK)
     {
          Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b = TRUE;

          if (USART_TRANSFER_METHOD_INTERRUPT == para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartTransferMethod_e)
          {
               /* Start the transmission process using interrupts */
               l_ReturnValue_u8 = Uart_Ip_StartSendDataUsingInterrupt(para_UartConfig_ptr, para_Buffer_ptr, para_BufferSize_u32);
          }
          #if (UART_IP_ENABLE_DMA == STD_ON)
          else if (USART_TRANSFER_METHOD_DMA == para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartTransferMethod_e)
          {
               /* Start the transmission process using DMA */
               l_ReturnValue_u8 = Uart_Ip_StartSendDataUsingDma(para_UartConfig_ptr, para_Buffer_ptr, para_BufferSize_u32);
          }
          #endif /* (UART_IP_ENABLE_DMA == STD_ON) */
     }

     return l_ReturnValue_u8;
}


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
)
{
     Std_ReturnType l_ReturnValue_u8 = E_NOT_OK;

     UART_IP_DEV_ASSERT(NULL_PTR != para_UartConfig_ptr);
     UART_IP_DEV_ASSERT(NULL_PTR != para_Buffer_ptr);
     UART_IP_DEV_ASSERT(0U != para_BufferSize_u32);

     if (USART_TRANSFER_METHOD_INTERRUPT == para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartTransferMethod_e)
     {
          if (Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b == FALSE)
          {
               Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b = TRUE;

               /* Start the receive process using interrupts */
               l_ReturnValue_u8 = Uart_Ip_StartReceiveDataUsingInterrupt(para_UartConfig_ptr, para_Buffer_ptr, para_BufferSize_u32);
          }
          else
          {
               l_ReturnValue_u8 = E_NOT_OK;
          }
     }
     #if (UART_IP_ENABLE_DMA == STD_ON)
     else if (USART_TRANSFER_METHOD_DMA == para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartTransferMethod_e)
     {
          /* Start the receive process using DMA */
          l_ReturnValue_u8 = Uart_Ip_StartReceiveDataUsingDma(para_UartConfig_ptr, para_Buffer_ptr, para_BufferSize_u32);
     }
     #endif /* (UART_IP_ENABLE_DMA == STD_ON) */

     return l_ReturnValue_u8;
}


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
)
{
     Std_ReturnType l_ReturnValue_u8 = E_OK;
     uint32 l_Counter_u32;
     uint32 l_StartTime_u32;
     uint32 l_ElapsedTime_u32;
     uint32 l_TimeoutTicks_u32;
     boolean l_Timeout_b = FALSE;
     uint32 l_FlagStatus_u32;
     Uart_Ip_ControllerType l_Controller_e;
     l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;

     UART_IP_DEV_ASSERT(NULL_PTR != para_UartConfig_ptr);
     UART_IP_DEV_ASSERT(NULL_PTR != para_Buffer_ptr);
     UART_IP_DEV_ASSERT(0U != para_BufferSize_u32);

     if (TRUE == Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b)
     {
          l_ReturnValue_u8 = E_NOT_OK;
          Uart_Ip_s_c_Config_ptr->UartState_st.ErrorCode_e = UART_ERRORCODE_BUSY_ERROR;
          UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_BUSY_ERROR_CB_ID);
     }
     else
     {
          Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b = TRUE;

          for (l_Counter_u32 = 0; l_Counter_u32 < para_BufferSize_u32; l_Counter_u32++)
          {
               /* Wait until TXE flag is SET in SR Register */
               Mcu_Ip_StartTimeout(&l_StartTime_u32, &l_ElapsedTime_u32, &l_TimeoutTicks_u32, 100000);
               do
               {
                    l_Timeout_b = Mcu_Ip_TimeoutExpired(&l_StartTime_u32, &l_ElapsedTime_u32, l_TimeoutTicks_u32);
                    l_FlagStatus_u32 = (Uart_Hw_GetSRRegister(l_Controller_e) & (1U << USART_SR_TXE));
               } while ((RESET == l_FlagStatus_u32) && (FALSE == l_Timeout_b));

               if (para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartWordLength_e == USART_WORDLENGTH_9BITS)
               {
                    Uart_Hw_WriteDataToDR(l_Controller_e, (*para_Buffer_ptr & (uint8)0xFFU));
                    para_Buffer_ptr++;
               }
               else /* USART_WORDLENGTH_8BITS */
               {
                    Uart_Hw_WriteDataToDR(l_Controller_e, (*para_Buffer_ptr & (uint8)0xFFU));
                    para_Buffer_ptr++;
               }
          }

          Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b = FALSE;

          l_ReturnValue_u8 = E_OK;
     }

     /* Wait until TC flag is SET in SR Register */
     Mcu_Ip_StartTimeout(&l_StartTime_u32, &l_ElapsedTime_u32, &l_TimeoutTicks_u32, 100000);
     do
     {
          l_Timeout_b = Mcu_Ip_TimeoutExpired(&l_StartTime_u32, &l_ElapsedTime_u32, l_TimeoutTicks_u32);
          l_FlagStatus_u32 = (Uart_Hw_GetSRRegister(l_Controller_e) & (1U << USART_SR_TC));
     } while ((RESET == l_FlagStatus_u32) && (FALSE == l_Timeout_b));

     UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_TX_COMPLETE_CB_ID);

     return l_ReturnValue_u8;
}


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
)
{
     Std_ReturnType l_ReturnValue_u8 = E_OK;
     uint32 l_Counter_u32;
     uint32 l_StartTime_u32;
     uint32 l_ElapsedTime_u32;
     uint32 l_TimeoutTicks_u32;
     boolean l_Timeout_b = FALSE;
     uint32 l_FlagStatus_u32;
     Uart_Ip_ControllerType l_Controller_e;
     l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;

     UART_IP_DEV_ASSERT(NULL_PTR != para_UartConfig_ptr);
     UART_IP_DEV_ASSERT(NULL_PTR != para_Buffer_ptr);
     UART_IP_DEV_ASSERT(0U != para_BufferSize_u32);

     if (TRUE == Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b)
     {
          l_ReturnValue_u8 = E_NOT_OK;
          Uart_Ip_s_c_Config_ptr->UartState_st.ErrorCode_e = UART_ERRORCODE_BUSY_ERROR;
          UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_BUSY_ERROR_CB_ID);
     }
     else
     {
          Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b = TRUE;

          for (l_Counter_u32 = 0; l_Counter_u32 < para_BufferSize_u32; l_Counter_u32++)
          {
               /* Wait until RXNE flag be SET in SR Register */
               Mcu_Ip_StartTimeout(&l_StartTime_u32, &l_ElapsedTime_u32, &l_TimeoutTicks_u32, 100000000U);
               do
               {
                    l_Timeout_b = Mcu_Ip_TimeoutExpired(&l_StartTime_u32, &l_ElapsedTime_u32, l_TimeoutTicks_u32);
                    l_FlagStatus_u32 = (Uart_Hw_GetSRRegister(l_Controller_e) & (1U << USART_SR_RXNE));
               } while ((RESET == l_FlagStatus_u32) && (FALSE == l_Timeout_b));


               if (para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartWordLength_e == USART_WORDLENGTH_9BITS)
               {
                    if (para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartParityControl_e == USART_PARITY_DISABLE)
                    {
                         /* Don't care 9th bit */
                         *para_Buffer_ptr = (uint8)(Uart_Hw_ReadDataFromDR(l_Controller_e) & (uint8)0x1FFU);
                    }
                    else
                    {
                         *para_Buffer_ptr = (uint8)(Uart_Hw_ReadDataFromDR(l_Controller_e) & (uint8)0xFFU);
                    }

                    para_Buffer_ptr++;
               }
               else /* USART_WORDLENGTH_8BITS */
               {
                    if (para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartParityControl_e == USART_PARITY_DISABLE)
                    {
                         *para_Buffer_ptr = (uint8)((Uart_Hw_ReadDataFromDR(l_Controller_e)) & (uint8)0xFFU);
                    }
                    else
                    {
                         *para_Buffer_ptr = (uint8)(Uart_Hw_ReadDataFromDR(l_Controller_e) & (uint8)0x7FU);
                    }

                    para_Buffer_ptr++;
               }
          }

          UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_RX_COMPLETE_CB_ID);

          Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b = FALSE;

          l_ReturnValue_u8 = E_OK;
     }

     return l_ReturnValue_u8;
}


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
)
{
     Std_ReturnType l_ReturnValue_u8 = E_OK;
     UART_IP_DEV_ASSERT(NULL_PTR != para_UartConfig_ptr);

     if (NULL_PTR != Uart_Ip_s_c_Config_ptr)
     {
          Uart_Ip_SetBaudrate(para_UartConfig_ptr, para_Baudrate_e);

          l_ReturnValue_u8 = E_OK;
     }
     else
     {
          l_ReturnValue_u8 = E_NOT_OK;

          (void)para_UartConfig_ptr;
          (void)para_Baudrate_e;
     }
     
     return l_ReturnValue_u8;
}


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
)
{
     Std_ReturnType l_ReturnValue_u8 = E_OK;
     Uart_Ip_ControllerType l_Controller_e;
     l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;
     UART_IP_DEV_ASSERT(NULL_PTR != para_UartConfig_ptr);

     if (NULL_PTR != Uart_Ip_s_c_Config_ptr)
     {
          Uart_Ip_s_c_Config_ptr->UartState_st.StateMachine_e = UART_DRIVER_ABORT;
          Uart_Ip_s_c_Config_ptr->UartState_st.ErrorCode_e = UART_ERRORCODE_ABORTED;

          /* Disable Uart */
          Uart_Hw_DisableUart(l_Controller_e);

          UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_ABORTED_CB_ID);

          l_ReturnValue_u8 = E_OK;
     }
     else
     {
          l_ReturnValue_u8 = E_NOT_OK;
          (void)para_UartConfig_ptr;
     }
     
     return l_ReturnValue_u8;
}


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
)
{
     Std_ReturnType l_ReturnValue_u8 = E_OK;
     Uart_Ip_ControllerType l_Controller_e;
     l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;
     UART_IP_DEV_ASSERT(NULL_PTR != para_UartConfig_ptr);

     if (NULL_PTR != Uart_Ip_s_c_Config_ptr)
     {
          Uart_Ip_s_c_Config_ptr->UartState_st.StateMachine_e = UART_DRIVER_UNINIT;
          Uart_Ip_s_c_Config_ptr->UartState_st.ErrorCode_e = UART_ERRORCODE_NO_ERROR;

          Uart_Ip_s_c_Config_ptr = NULL_PTR;

          EventTxCompleteCallback = NULL_PTR;
          EventTxCompleteCallback = NULL_PTR;
          EventIdleCallback = NULL_PTR;
          EventCTSCallback = NULL_PTR;
          EventParityErrorCallback = NULL_PTR;
          EventFramingErrorCallback = NULL_PTR;
          EventNoiseDetectErrorCallback = NULL_PTR;
          EventOverrunErrorCallback = NULL_PTR;

          /* Disable Uart */
          Uart_Hw_DisableUart(l_Controller_e);

          l_ReturnValue_u8 = E_OK;
     }
     else
     {
          l_ReturnValue_u8 = E_NOT_OK;
          (void)l_Controller_e;
     }
     
     return l_ReturnValue_u8;
}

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
)
{
     Uart_Ip_ControllerType l_Controller_e;
     const Uart_Ip_EachConfigType *para_UartConfig_ptr = &(*Uart_Ip_s_c_Config_ptr->c_ConfigSet_ptr)[para_ConfigNumber_u32];
     l_Controller_e = para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartController_e;
     uint32 l_SRRegister_u32 = Uart_Hw_GetSRRegister(l_Controller_e);
     uint32 l_CR1Register_u32 = Uart_Hw_GetCR1Register(l_Controller_e);
     uint32 l_CR3Register_u32 = Uart_Hw_GetCR3Register(l_Controller_e);
     uint16 *l_TempData_ptr;

     /* TXE (Transmit Data Register Empty) */
     if ((l_SRRegister_u32 & (1U << USART_SR_TXE)) && (l_CR1Register_u32 & (1U << USART_CR1_TXEIE)))
     {
          /* Interrupt because of TXE flag */
          if (TRUE == Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b)
          {
               if (Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxLength_u32 > 0U)
               {
                    if (para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartWordLength_e == USART_WORDLENGTH_9BITS)
                    {
                         Uart_Hw_WriteDataToDR(l_Controller_e, (*Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxBuff_ptr & (uint8)0xFFU));
                         Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxBuff_ptr++;
                         Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxLength_u32 -=1;
                    }
                    else /* USART_WORDLENGTH_8BITS */
                    {
                         Uart_Hw_WriteDataToDR(l_Controller_e, (*Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxBuff_ptr & (uint8)0xFFU));
                         Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxBuff_ptr++;
                         Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxLength_u32 -=1;
                    }
               }

               if (Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxLength_u32 == 0U)
               {
                    /* Clean TXEIE bit */
                    Uart_Hw_CleanTXEIE(l_Controller_e);
               }
          }
     }

     /* TC (Transmit Complete Flag) */
     if ((l_SRRegister_u32 & (1U << USART_SR_TC)) && (l_CR1Register_u32 & (1U << USART_CR1_TCIE)))
     {
          /* Interrupt because of TC flag, if TxLength is Zero, close transmit and call notification */
          if (TRUE == Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b)
          {
               if (Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxLength_u32 == 0U)
               {
                    /* Clean the TC Flag */
                    Uart_Hw_CleanTCFlag(l_Controller_e);

                    /* Clean the TCIE control bit */
                    Uart_Hw_CleanTCIEControlBit(l_Controller_e);

                    /* Reset Structure Interrupt */
                    Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsTxBusy_b = FALSE;
                    Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxBuff_ptr = NULL_PTR;
                    Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartTxLength_u32 = 0U;

                    #if (UART_EVENTTXCOMPLETE_CBK_ENABLE == STD_ON)
                         if (EventTxCompleteCallback != NULL_PTR)
                         {
                              EventTxCompleteCallback(Uart_Ip_s_c_Config_ptr);
                         }    
                    #endif
               }
          }
     }

     /* RXNE (Received Data Ready to be Read) */
     if ((l_SRRegister_u32 & (1U << USART_SR_RXNE)) && (l_CR1Register_u32 & (1U << USART_CR1_RXNEIE)))
     {
          /* Interrupt because of RXNE flag */
          if (TRUE == Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b)
          {
               if (Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxLength_u32 > 0U)
               {
                    if (para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartWordLength_e == USART_WORDLENGTH_9BITS)
                    {
                         if (para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartParityControl_e == USART_PARITY_DISABLE)
                         {
                              /* Don't care 9th bit */
                              *Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxBuff_ptr = (uint8)(Uart_Hw_ReadDataFromDR(l_Controller_e) & (uint8)0x1FFU);
                         }
                         else
                         {
                              *Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxBuff_ptr = (uint8)(Uart_Hw_ReadDataFromDR(l_Controller_e) & (uint8)0xFFU);
                         }
                         Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxBuff_ptr++;
                         Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxLength_u32 -= 1U;
                    }
                    else /* USART_WORDLENGTH_8BITS */
                    {
                         if (para_UartConfig_ptr->c_Ip_ConfigUart_ptr.UartParityControl_e == USART_PARITY_DISABLE)
                         {
                              *Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxBuff_ptr = (uint8)(Uart_Hw_ReadDataFromDR(l_Controller_e) & (uint8)0xFFU);
                         }
                         else
                         {
                              *Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxBuff_ptr = (uint8)(Uart_Hw_ReadDataFromDR(l_Controller_e) & (uint8)0x7FU);
                         }

                         Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxBuff_ptr++;
                         Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxLength_u32 -= 1U;
                    }
               }

               if (Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.UartRxLength_u32 == 0U)
               {
                    /* Clean RXNE (Received Data Ready to be Read) */
                    Uart_Hw_CleanRXNEControlBit(l_Controller_e);

                    /* Clean RXNE Flag */
                    Uart_Hw_CleanRXNEFlag(l_Controller_e);

                    Uart_Ip_s_c_Config_ptr->UartStateStruct_ptr.IsRxBusy_b = FALSE;

                    #if (UART_EVENTRXCOMPLETE_CBK_ENABLE == STD_ON)
                         if (EventRxCompleteCallback != NULL_PTR)
                         {
                              EventRxCompleteCallback(Uart_Ip_s_c_Config_ptr);
                         }    
                    #endif

               }
          }
     }

     /* CTS Flag (not use for UART4 and UART5) */
     if ((l_SRRegister_u32 & (1U << USART_SR_CTS)) && (l_CR3Register_u32 & (1U << USART_CR3_CTSE)))
     {
          /* Clean CTS Flag */
          Uart_Hw_CleanCTSFlag(l_Controller_e);

          #if (UART_EVENTCTS_CBK_ENABLE == STD_ON)
               if (EventCTSCallback != NULL_PTR)
               {
                    EventCTSCallback(Uart_Ip_s_c_Config_ptr);
               }    
          #endif
     }

     /* IDLE Flag */
     if ((l_SRRegister_u32 & (1U << USART_SR_IDLE)) && (l_CR1Register_u32 & (1U << USART_CR1_IDLEIE)))
     {
          /* IDLE detection Flag */
          Uart_Hw_CleanIDLEFlag(l_Controller_e);

          #if (UART_EVENTIDLE_CBK_ENABLE == STD_ON)
               if (EventIdleCallback != NULL_PTR)
               {
                    EventIdleCallback(Uart_Ip_s_c_Config_ptr);
               }    
          #endif
     }

     /* Other Error Flag */
     if (l_CR3Register_u32 & (1U << USART_CR3_EIE))
     {
          if (l_SRRegister_u32 & (1U << USART_SR_FE))
          {
               #if (UART_EVENTFRAMINGERROR_CBK_ENABLE == STD_ON)
                    if (EventFramingErrorCallback != NULL_PTR)
                    {
                         EventFramingErrorCallback(Uart_Ip_s_c_Config_ptr);
                    }    
               #endif
          }

          if (l_SRRegister_u32 & (1U << USART_SR_NE))
          {
               #if (UART_EVENTNOISEDETECTERROR_CBK_ENABLE == STD_ON)
                    if (EventNoiseDetectErrorCallback != NULL_PTR)
                    {
                         EventNoiseDetectErrorCallback(Uart_Ip_s_c_Config_ptr);
                    }    
               #endif
          }

          if (l_SRRegister_u32 & (1U << USART_SR_ORE))
          {
               #if (UART_EVENTOVERRUNERROR_CBK_ENABLE == STD_ON)
                    if (EventOverrunErrorCallback != NULL_PTR)
                    {
                         EventOverrunErrorCallback(Uart_Ip_s_c_Config_ptr);
                    }    
               #endif
          }

          if (l_SRRegister_u32 & (1U << USART_SR_PE))
          {
               #if (UART_EVENTPARITYERROR_CBK_ENABLE == STD_ON)
                    if (EventParityErrorCallback != NULL_PTR)
                    {
                         EventParityErrorCallback(Uart_Ip_s_c_Config_ptr);
                    }    
               #endif
          }
          
     }
}


/* Interrupt Handler */
#if (UART_IP_ENABLE_INTERRUPT == STD_ON)
/**
*@brief  Interrupt of Uart_EventTxComplete_cbk.
*/
#if (UART_EVENTTXCOMPLETE_CBK_ENABLE == STD_ON)
void Uart_EventTxComplete_cbk( Uart_Ip_ConfigType *para_UARTConfig_ptr)
{
     UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_TX_COMPLETE_CB_ID);
}
#endif

/**
*@brief  Interrupt of Uart_EventRxComplete_cbk.
*/
#if (UART_EVENTRXCOMPLETE_CBK_ENABLE == STD_ON)
void Uart_EventRxComplete_cbk( Uart_Ip_ConfigType *para_UARTConfig_ptr)
{
     UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_RX_COMPLETE_CB_ID);
}
#endif

/**
*@brief  Interrupt of Uart_EventIdle_cbk.
*/
#if (UART_EVENTIDLE_CBK_ENABLE == STD_ON)
void Uart_EventIdle_cbk( Uart_Ip_ConfigType *para_UARTConfig_ptr)
{
     UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_EVENT_IDLE_CB_ID);
}
#endif

/**
*@brief  Interrupt of Uart_EventCTS_cbk.
*/
#if (UART_EVENTCTS_CBK_ENABLE == STD_ON)
void Uart_EventCTS_cbk( Uart_Ip_ConfigType *para_UARTConfig_ptr)
{
     UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_EVENT_CTS_CB_ID);
}
#endif

/**
*@brief  Interrupt of Uart_EventParityError_cbk.
*/
#if (UART_EVENTPARITYERROR_CBK_ENABLE == STD_ON)
void Uart_EventParityError_cbk( Uart_Ip_ConfigType *para_UARTConfig_ptr)
{
     UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_PARITY_ERROR_CB_ID);
}
#endif

/**
*@brief  Interrupt of Uart_EventFramingError_cbk.
*/
#if (UART_EVENTFRAMINGERROR_CBK_ENABLE == STD_ON)
void Uart_EventFramingError_cbk( Uart_Ip_ConfigType *para_UARTConfig_ptr)
{
     UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_TIMING_ERROR_CB_ID);
}
#endif

/**
*@brief  Interrupt of Uart_EventNoiseDetectError_cbk.
*/
#if (UART_EVENTNOISEDETECTERROR_CBK_ENABLE == STD_ON)
void Uart_EventNoiseDetectError_cbk( Uart_Ip_ConfigType *para_UARTConfig_ptr)
{
     UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_NOISE_ERROR_CB_ID);
}
#endif

/**
*@brief  Interrupt of Uart_EventOverrunError_cbk.
*/
#if (UART_EVENTOVERRUNERROR_CBK_ENABLE == STD_ON)
void Uart_EventOverrunError_cbk( Uart_Ip_ConfigType *para_UARTConfig_ptr)
{
     UART_IP_ERROR_ISR_NOTIFICATION(UART_STATUS_OVERRUN_ERROR_CB_ID);
}
#endif

#endif

#define STOP_CODE
#include "MemMap.h"

#ifdef __cplusplus
}
#endif

/*--------------------------------------------------- EOF ------------------------------------------------------------*/