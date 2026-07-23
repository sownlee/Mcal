/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: Uart_Ip_Types.h
 *
 * Description: Implementation of Uart_Ip_Types IP Level layer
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

#ifndef UART_IP_TYPES_H
#define UART_IP_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES 
 **********************************************************************************************************************/

#include "Std_Types.h"
#include "Uart_Ip_Devassert.h"
#include "Uart_Ip_Types_Cfg.h"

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
/**
 *  @brief   Type of the Controller UART.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_ControllerType_Enumeration
 */
typedef enum 
{
    CONTROLLER_USART1 = 0x00U,    
    CONTROLLER_USART2,           
    CONTROLLER_USART3,         
    CONTROLLER_UART4,         
    CONTROLLER_UART5,         
    CONTROLLER_USART6  
} Uart_Ip_ControllerType;

/**
 *  @brief   Type of the Direction UART.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_DirectionType_Enumeration
 */
typedef enum 
{
    USART_MODE_ONLY_TX = 0x00U,    
    USART_MODE_ONLY_RX,           
    USART_MODE_TXRX
} Uart_Ip_DirectionType;

/**
 *  @brief   Type of the Baudrate UART.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_BaudrateType_Enumeration
 */
typedef enum 
{
    USART_BAUDRATE_1200 = 1200U,    
    USART_BAUDRATE_2400 = 2400U,    
    USART_BAUDRATE_9600 = 9600U,    
    USART_BAUDRATE_19200 = 19200U,    
    USART_BAUDRATE_38400 = 38400U,    
    USART_BAUDRATE_57600 = 57600U,    
    USART_BAUDRATE_115200 = 115200U,    
    USART_BAUDRATE_230400 = 230400U,    
    USART_BAUDRATE_460800 = 460800U,    
    USART_BAUDRATE_921600 = 921600U,    
    USART_BAUDRATE_2M = 2000000U,    
    USART_BAUDRATE_3M = 3000000U   
} Uart_Ip_BaudrateType;

/**
 *  @brief   Type of the Parity Control UART.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_ParityControlType_Enumeration
 */
typedef enum 
{
    USART_PARITY_DISABLE = 0U,    
    USART_PARITY_EN_EVEN,    
    USART_PARITY_EN_ODD 
} Uart_Ip_ParityControlType;

/**
 *  @brief   Type of the Word Length UART.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_WordLengthType_Enumeration
 */
typedef enum 
{
    USART_WORDLENGTH_8BITS = 0U,    
    USART_WORDLENGTH_9BITS
} Uart_Ip_WordLengthType;

/**
 *  @brief   Type of the Number Of Stop Bit UART.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_NumberOfStopBitType_Enumeration
 */
typedef enum 
{
    USART_STOP_BIT_1 = 0U,    
    USART_STOP_BIT_0_POINT_5,
    USART_STOP_BIT_2,
    USART_STOP_BIT_1_POINT_5
} Uart_Ip_NumberOfStopBitType;

/**
 *  @brief   Type of the HW Flow Control UART.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_HWFlowControlType_Enumeration
 */
typedef enum 
{
    USART_HW_FLOW_CTRL_NONE = 0U,    
    USART_HW_FLOW_CTRL_CTS,
    USART_HW_FLOW_CTRL_RTS,
    USART_HW_FLOW_CTRL_CTS_RTS
} Uart_Ip_HWFlowControlType;

/**
 *  @brief   Type of the Over Sampling UART.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_OverSamplingType_Enumeration
 */
typedef enum 
{
    USART_OVER_SAMPLING_16 = 0U,    
    USART_OVER_SAMPLING_8
} Uart_Ip_OverSamplingType;

/**
 *  @brief   Type of the Transfer Method UART.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_TransferMethodType_Enumeration
 */
typedef enum 
{
    USART_TRANSFER_METHOD_POLLING = 0U,    
    USART_TRANSFER_METHOD_INTERRUPT,
    USART_TRANSFER_METHOD_DMA
} Uart_Ip_TransferMethodType;


/**
 *  @brief   Defines the identification (ID) for Uart setting.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_ConfigSetNumberType_Class
 */
typedef uint32 Uart_Ip_ConfigSetNumberType;


/**
 *  @brief   Type of Call back ID.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_CallBackIDType_Enumeration
 */
typedef enum
{
  UART_STATUS_TX_COMPLETE_CB_ID              = 0x00U,  
  UART_STATUS_EVENT_CTS_CB_ID                = 0x01U,  
  UART_STATUS_TRANSMITCOMPLETE_CB_ID         = 0x02U,  
  UART_STATUS_RX_COMPLETE_CB_ID              = 0x03U,  
  UART_STATUS_OVERRUN_ERROR_CB_ID            = 0x04U,  
  UART_STATUS_EVENT_IDLE_CB_ID               = 0x05U,  
  UART_STATUS_PARITY_ERROR_CB_ID             = 0x06U,  
  UART_STATUS_BREAKFLAG_CB_ID                = 0x07U,  
  UART_STATUS_NOISE_ERROR_CB_ID              = 0x08U,
  UART_STATUS_FRAMING_ERROR_CB_ID            = 0x09U,
  UART_STATUS_TIMING_ERROR_CB_ID             = 0x0AU,
  UART_STATUS_DMA_ERROR_CB_ID                = 0x0BU,
  UART_STATUS_BUSY_ERROR_CB_ID               = 0x0CU,
  UART_STATUS_ABORTED_CB_ID                  = 0x0DU,
}Uart_Ip_CallBackIDType;


/**
 *  @brief   Type of Error Code Type.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_ErrorCodeType_Enumeration
 */
typedef enum
{
  UART_ERRORCODE_NO_ERROR              = 0x00U,
  UART_ERRORCODE_TX_COMPLETE           = 0x01U,
  UART_ERRORCODE_EVENT_CTS             = 0x02U,
  UART_ERRORCODE_TRANSMITCOMPLETE      = 0x03U,
  UART_ERRORCODE_RX_COMPLETE           = 0x04U,
  UART_ERRORCODE_OVERRUN_ERROR         = 0x05U,
  UART_ERRORCODE_EVENT_IDLE            = 0x06U,
  UART_ERRORCODE_PARITY_ERROR          = 0x07U,
  UART_ERRORCODE_BREAKFLAG             = 0x08U,
  UART_ERRORCODE_NOISE_ERROR           = 0x09U,
  UART_ERRORCODE_FRAMING_ERROR         = 0x10U,
  UART_ERRORCODE_TIMING_ERROR          = 0x11U,
  UART_ERRORCODE_ABORTED               = 0x12U,
  UART_ERRORCODE_DMA_ERROR             = 0x13U,
  UART_ERRORCODE_BUSY_ERROR            = 0x14U
}Uart_Ip_ErrorCodeType;


/**
 *  @brief   Type of the State machine.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_StateMachineType_Enumeration
 */
typedef enum
{
  UART_DRIVER_UNINIT   = 0x00U,            /* Uart not yet initialized or disabled */
  UART_DRIVER_INIT,                        /* Uart initialized and ready for use   */
  UART_DRIVER_ABORT                        /* Uart abort   */
}Uart_Ip_StateMachineType;


/**
 *  @brief   Definition of only a Uart configuration structure.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_OneConfigType_Class
 */
typedef struct 
{
    /* The Controller */
    Uart_Ip_ControllerType UartController_e;
    /* The UartTransferMethod */
    Uart_Ip_TransferMethodType UartTransferMethod_e;
    /* The UartDirection */
    Uart_Ip_DirectionType UartDirection_e;
    /* The UartBaudrate */
    Uart_Ip_BaudrateType UartBaudrate_e;
    /* The UartParityControl */
    Uart_Ip_ParityControlType UartParityControl_e;
    /* The UartWordLength */
    Uart_Ip_WordLengthType UartWordLength_e;
    /* The UartNumberOfStopBits */
    Uart_Ip_NumberOfStopBitType UartNumberOfStopBits_e;
    /* The UartHWFlowControl */
    Uart_Ip_HWFlowControlType UartHWFlowControl_e;
    /* The UartOverSampling */
    Uart_Ip_OverSamplingType UartOverSampling_e;
    /* The ClockFrequencyFromMcu */
    uint32 ClockFrequencyFromMcu_u32;
    /* The DmaConfigNumberTx */
    uint32 DmaConfigNumberTx_u32;
    /* The DmaConfigNumberRx */
    uint32 DmaConfigNumberRx_u32;
} Uart_Ip_OneConfigType;

/**
 *  @brief   Definition of a One configuration structure.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_EachConfigType_Class
 */
typedef struct 
{
    /* The ID for Uart configuration */
    Uart_Ip_ConfigSetNumberType UartConfigId_u32;      
    /* The config Peripheral */
    const Uart_Ip_OneConfigType c_Ip_ConfigUart_ptr;
} Uart_Ip_EachConfigType;

/**
 *  @brief   Type of state and error of Uart.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_StateType_Class
 */
typedef struct
{
    /* Uart State Machine */
    volatile Uart_Ip_StateMachineType StateMachine_e;
    /* Uart Application Error Code */
    volatile Uart_Ip_ErrorCodeType ErrorCode_e;
} Uart_Ip_StateType;

/**
 *  @brief   Type of State Structure of Uart.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_StateStructureType_Class
 */
typedef struct
{
    /* Uart Tx buffer */
    uint8 * UartTxBuff_ptr;
    /* Uart Rx buffer */
    uint8 * UartRxBuff_ptr;
    /* Uart Tx length */
    volatile uint32  UartTxLength_u32;
    /* Uart Rx length */
    volatile uint32  UartRxLength_u32;
    /* Uart Tx busy */
    volatile boolean IsTxBusy_b;
    /* Uart Rx busy */
    volatile boolean IsRxBusy_b;
} Uart_Ip_StateStructureType;

/**
 *  @brief   Type of the external data structure containing the initialization data for UART module.
 *  @details SRS ID:     UART_IP_HuLa_XXXXX
 *           Design ID:  Uart_Ip_ConfigType_Class
 */
typedef struct
{
    /* Number Uart configuration. */
    const Uart_Ip_ConfigSetNumberType c_ConfigNumber_u32;

    /* State and Error of Uart driver. */
    Uart_Ip_StateType UartState_st;

    /* State Structure Uart. */
    Uart_Ip_StateStructureType UartStateStruct_ptr;

    /* Uart data configuration. */
    const Uart_Ip_EachConfigType (*c_ConfigSet_ptr)[UART_TYPES_MAX_CONFIGSET];     
} Uart_Ip_ConfigType;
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


#ifdef __cplusplus
}
#endif

#endif /* UART_IP_TYPES_H */

/*--------------------------------------------------- EOF -----------------------------------------------------*/