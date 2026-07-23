[!CODE!][!//
[!AUTOSPACING!]
/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: Uart_Ip_PB.c
 *
 * Description: Implementation of Uart_Ip_PB IP Level layer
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

#include "Uart_Ip_[!IF "var:defined('postBuildVariant')"!][!"$postBuildVariant"!]_[!ENDIF!]PB.h"
#include "Uart_Ip.h"

/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/

#define UART_IP[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PB_VENDOR_ID_C                         15U
#define UART_IP[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PB_AR_RELEASE_MAJOR_VERSION_C          4U
#define UART_IP[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PB_AR_RELEASE_MINOR_VERSION_C          4U
#define UART_IP[!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_PB_AR_RELEASE_REVISION_VERSION_C       0U


/***********************************************************************************************************************
 *                                                 FILE VERSION CHECK
 **********************************************************************************************************************/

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

/***********************************************************************************************************************
 *                                                 GLOBAL VARIABLES
 **********************************************************************************************************************/
[!NOCODE!]

/*************** Get_Each_Config ******************/
[!MACRO "Get_Each_Config","TheEnd"!][!//
[!NOCODE!][!//
    [!CODE!][!WS "8"!]{[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!]/* UartController_e */[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!][!"node:value(UartController)"!],  [!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!]/* UartTransferMethod_e */[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!][!"node:value(UartTransferMethod)"!],  [!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!]/* UartDirection_e */[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!][!"node:value(UartDirection)"!],  [!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!]/* UartBaudrate_e */[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!][!"node:value(UartBaudrate)"!],  [!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!]/* UartParityControl_e */[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!][!"node:value(UartParityControl)"!],  [!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!]/* UartWordLength_e */[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!][!"node:value(UartWordLength)"!],  [!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!]/* UartNumberOfStopBits_e */[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!][!"node:value(UartNumberOfStopBits)"!],  [!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!]/* UartHWFlowControl_e */[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!][!"node:value(UartHWFlowControl)"!],  [!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!]/* UartOverSampling_e */[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!][!"node:value(UartOverSampling)"!],  [!ENDCODE!][!CR!]

            [!SELECT "node:ref(UartClockRef)"!][!//
                [!VAR "ClockFrequencyFromMcu" = "McuClockReferencePointFrequency"!]
            [!ENDSELECT!][!//

            [!CODE!][!WS "12"!]/* ClockFrequencyFromMcu_u32 */[!ENDCODE!][!CR!]
            [!CODE!][!WS "12"!][!"num:i($ClockFrequencyFromMcu)"!]U,  [!ENDCODE!][!CR!]

            [!CODE!][!WS "12"!]/* DmaConfigNumberTx_u32 */[!ENDCODE!][!CR!]
            [!IF "(node:exists(UartDmaTxConfigRef))"!][!//
            [!SELECT "node:ref(UartDmaTxConfigRef)"!][!//
            [!CODE!][!WS "12"!][!"MclDmaConfigId"!]U,  [!ENDCODE!][!CR!]
            [!ENDSELECT!][!//
            [!ELSE!][!//
                [!CODE!][!WS "12"!]255,[!ENDCODE!][!CR!]
            [!ENDIF!][!//  

            [!CODE!][!WS "12"!]/* DmaConfigNumberRx_u32 */[!ENDCODE!][!CR!]
            [!IF "(node:exists(UartDmaRxConfigRef))"!][!//
            [!SELECT "node:ref(UartDmaRxConfigRef)"!][!//
            [!CODE!][!WS "12"!][!"MclDmaConfigId"!]U,  [!ENDCODE!][!CR!]
            [!ENDSELECT!][!//
            [!ELSE!][!//
                [!CODE!][!WS "12"!]255,[!ENDCODE!][!CR!]
            [!ENDIF!][!//  
           
    [!CODE!][!WS "8"!]}[!ENDCODE!][!IF "$TheEnd = 1"!][!CODE!],[!ENDCODE!][!ENDIF!][!CR!]
[!ENDNOCODE!]
[!ENDMACRO!][!//


[!MACRO "Uart_Ip_ArrayConfigSet","Type"!][!//
[!NOCODE!]
[!CODE!]
/* User Configuration structure for UART config */
const Uart_Ip_EachConfigType Uart_Ip_EachConfig[!"$Type"!][!IF "var:defined('postBuildVariant')"!]_[!"$postBuildVariant"!][!ENDIF!]_a[[!"num:i(count(UartConfigSet/UARTConfig/*))"!]U] = 
[!ENDCODE!]
[!CODE!]{[!ENDCODE!][!CR!]
[!LOOP "node:order(UartConfigSet/UARTConfig/*,'node:value(./UartConfigId)')"!][!//
[!CODE!][!WS "4"!]{[!ENDCODE!][!CR!]
            [!CODE!][!WS "8"!][!"num:i(node:value(./UartConfigId))"!]U, /* UartConfigId_u32 */[!ENDCODE!][!CR!]
            [!CALL "Get_Each_Config", "TheEnd"="0"!]
[!CODE!][!WS "4"!]},[!ENDCODE!][!CR!] 
[!ENDLOOP!][!// "UartConfigSet/UARTConfig/*"
[!CODE!]};[!ENDCODE!][!CR!]
[!ENDNOCODE!][!//
[!ENDMACRO!][!//

[!ENDNOCODE!]

#define START_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

[!CALL "Uart_Ip_ArrayConfigSet", "Type" = "'PB'"!]

[!INCLUDE "Uart_Ip_GenConfigAndClock.m"!]
[!CALL "Uart_GenAllConfig", "Type" = "'PB'"!]

#define STOP_CONFIG_DATA_UNSPECIFIED
#include "MemMap.h"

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

/*--------------------------------------------------- EOF ------------------------------------------------------------*/
[!ENDCODE!][!//
