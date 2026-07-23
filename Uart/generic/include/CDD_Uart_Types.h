/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: CDD_Uart_Types.h
 *
 * Description: Implementation of CDD_Uart_Types High Level layer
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

#ifndef CDD_UART_TYPES_H
#define CDD_UART_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES 
 **********************************************************************************************************************/

#include "Uart_Ipc_Types.h"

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
 * @brief   Type of the external data structure containing the initialization data for this module.
 * @details SRS ID:    SWS_Uart_Hula_XXXXX
 *          Design ID: CDD_Uart_ConfigType_Class
 */
typedef struct
{
    Uart_Ipc_ConfigType (*CDDUartIpcConfig_ptr);   /* Structure contain information of CDD Uart Ipc config set. */
    const uint8 *CoreList_ptr;                 /* Core Index. */
} CDD_Uart_ConfigType;


/**
 *  @brief   Type of the Controller.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_ControllerType_Class
 */
typedef Uart_Ipc_ControllerType Uart_ControllerType;

/**
 *  @brief   Type of the Direction.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_DirectionType_Class
 */
typedef Uart_Ipc_DirectionType Uart_DirectionType;

/**
 *  @brief   Type of the Baudrate Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_BaudrateType_Class
 */
typedef Uart_Ipc_BaudrateType Uart_BaudrateType;

/**
 *  @brief   Type of the Word Length Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_WordLengthType_Class
 */
typedef Uart_Ipc_WordLengthType Uart_WordLengthType;

/**
 *  @brief   Type of the NumberOfStopBit Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_NumberOfStopBitType_Class
 */
typedef Uart_Ipc_NumberOfStopBitType Uart_NumberOfStopBitType;

/**
 *  @brief   Type of the Over Sampling Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_OverSamplingType_Class
 */
typedef Uart_Ipc_OverSamplingType Uart_OverSamplingType;

/**
 *  @brief   Type of the Transfer Method Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_TransferMethodType_Class
 */
typedef Uart_Ipc_TransferMethodType Uart_TransferMethodType;

/**
 *  @brief   Type of the ConfigSet Number Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_ConfigSetNumberType_Class
 */
typedef Uart_Ipc_ConfigSetNumberType Uart_ConfigSetNumberType;

/**
 *  @brief   Type of the CallBackID Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_CallBackIDType_Class
 */
typedef Uart_Ipc_CallBackIDType Uart_CallBackIDType;

/**
 *  @brief   Type of the Application Error Code Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_ErrorCodeType_Class
 */
typedef Uart_Ipc_ErrorCodeType Uart_ErrorCodeType;

/**
 *  @brief   Type of the State Machine Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_StateMachineType_Class
 */
typedef Uart_Ipc_StateMachineType Uart_StateMachineType;

/**
 *  @brief   Type of the One Config Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_OneConfigType_Class
 */
typedef Uart_Ipc_OneConfigType Uart_OneConfigType;

/**
 *  @brief   Type of the EachConfig Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_EachConfigType_Class
 */
typedef Uart_Ipc_EachConfigType Uart_EachConfigType;


/**
 *  @brief   Type of the State Type.
 *  @details SRS ID:     SWS_Uart_Hula_XXXXX
 *           Design ID:  Uart_StateType_Class
 */
typedef Uart_Ipc_StateType Uart_StateType;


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

#endif /* CDD_UART_TYPES_H */

/*--------------------------------------------------- EOF -----------------------------------------------------*/