[!CODE!][!//
[!AUTOSPACING!]
/***********************************************************************************************************************
 * Project Name: HuLa STM
 * 
 * File Name: CDD_Uart_Cfg.h
 *
 * Description: Implementation of CDD_Uart_Cfg High Level layer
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

#ifndef CDD_UART_CFG_H
#define CDD_UART_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES 
 **********************************************************************************************************************/

[!IF "var:defined('postBuildVariant')"!]
    [!LOOP "as:modconf('EcuC')[1]/EcucPostBuildVariants/EcucPostBuildVariantRef/*"!][!//
#include "CDD_Uart_[!"substring-after(substring-after(substring-after(node:value(.),'/'),'/'),'/')"!]_PB.h"
    [!ENDLOOP!][!//
[!ELSE!]
#include "CDD_Uart_PB.h"
[!ENDIF!]
#include "CDD_Uart_Types.h"

/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/

/**
 * @brief   Definition of software version number about Mcl config at High layer.
 */
#define CDD_UART_CFG_SW_MAJOR_VERSION        1U
#define CDD_UART_CFG_SW_MINOR_VERSION        0U
#define CDD_UART_CFG_SW_PATCH_VERSION        0U

/***********************************************************************************************************************
 *                                                 FILE VERSION CHECK
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/

/**
 * @brief   Definition of CDD Mcl external configure at High layer.
 */
[!IF "(IMPLEMENTATION_CONFIG_VARIANT = 'VariantPostBuild' or (variant:size()>1))"!][!//
#define CDD_UART_CONFIG_EXT \
    [!IF "var:defined('postBuildVariant')"!][!//
        [!LOOP "variant:all()"!][!//
                CDD_UART_CONFIG_[!"."!]_PB \
        [!ENDLOOP!][!//
    [!ELSE!][!//
                CDD_UART_CONFIG_PB
    [!ENDIF!]
[!ENDIF!]


/**
* @brief    Ip Instance ID of the Uart driver.
*/
#define UART_INSTANCE          ((uint8)0x00)


/**
 * @brief   Enable or Disable Development Error Detection.
 */
#define UART_DEV_ERROR_DETECT           [!IF "UartGeneral/UartDevErrorDetect"!][!WS "8"!](STD_ON)[!ELSE!][!WS "4"!](STD_OFF)[!ENDIF!]


/**
 * @brief   Enable or Disable Uart driver Pre-Compile configuration.
 */
[!IF "IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile' and variant:size()<=1"!][!//
#define UART_PRECOMPILE_SUPPORT     (STD_ON)
[!ELSE!][!//
#define UART_PRECOMPILE_SUPPORT     (STD_OFF)
[!ENDIF!][!//

[!NOCODE!]
    [!VAR "UartEcucPartitionRefCount" = "num:i(count(as:modconf('Uart')[1]/UartGeneral/UartEcucPartitionRef/*))"!]
    [!IF "$UartEcucPartitionRefCount != 0 "!]
        [!VAR "UartEcucPartitionRefNum" = "$UartEcucPartitionRefCount"!]
        [!IF "(IMPLEMENTATION_CONFIG_VARIANT !='VariantPostBuild' and (variant:size()<=1))"!][!//
            [!VAR "maxPartition" = "0"!]
            [!LOOP "./UartGeneral/UartEcucPartitionRef/*"!]
                [!VAR "UartCrtPart" = "node:value(.)"!]
                [!LOOP "as:modconf('Os')[1]/OsApplication/*"!]
                    [!IF "$UartCrtPart = node:value(./OsAppEcucPartitionRef)"!]
                        [!SELECT "node:ref(./OsApplicationCoreRef)"!]
                            [!IF "$maxPartition < node:value(./EcucCoreId)"!]
                                [!VAR "maxPartition" = "node:value(./EcucCoreId)"!]
                            [!ENDIF!]
                        [!ENDSELECT!]
                    [!ENDIF!]
                [!ENDLOOP!]
            [!ENDLOOP!]
        [!ELSE!]
            [!VAR "maxPartition" = "0"!]
            [!LOOP "as:modconf('Os')[1]/OsApplication/*"!]
                [!SELECT "node:ref(./OsApplicationCoreRef)"!]
                    [!IF "$maxPartition < node:value(./EcucCoreId)"!]
                        [!VAR "maxPartition" = "node:value(./EcucCoreId)"!]
                    [!ENDIF!]
                [!ENDSELECT!]
            [!ENDLOOP!]
        [!ENDIF!]
    [!ELSE!]
        [!VAR "maxPartition" = "0"!]
    [!ENDIF!]
[!ENDNOCODE!]
/**
 * @brief    Number of configured partitions
 */
#define UART_MAX_PARTITIONS                    [!WS "4"!]([!"num:i($maxPartition + 1)"!]U)


/**
 * @brief    Enable or disable multi-core features.
 */
#define UART_MULTICORE_SUPPORT                 [!IF "UartGeneral/UartMulticoreSupport"!][!WS "4"!](STD_ON)[!ELSE!][!WS "4"!](STD_OFF)[!ENDIF!]


/**
 * @brief    Enable or disable user mode features.
 */
#define UART_USERMODE_SUPPORT                 [!IF "UartGeneral/UartEnableUserModeSupport"!][!WS "4"!](STD_ON)[!ELSE!][!WS "4"!](STD_OFF)[!ENDIF!]


[!IF "node:value(UartGeneral/UartErrorIsrNotificationEnable) = 'true'"!]
/**
 *@brief    The callout configured by the user for Uart notifications.
 */
#define UART_ERROR_ISR_NOTIFICATION(para_ErrorCode_u8)   [!WS "4"!]([!"normalize-space(UartGeneral/UartErrorNotification)"!](para_ErrorCode_u8))
[!ENDIF!]


/**
 *@brief    Maximum number of Uart configurations.
 */
[!NOCODE!]
[!VAR "MaxNumberClockUartCFG" = "0"!]
    [!VAR "MaxNumberClockUartCFG" = "num:i(count(UartConfigSet/UARTConfig/*))"!]
[!ENDNOCODE!]
#define UART_MAX_CONFIGSET   [!WS "4"!]((uint32)[!"num:i($MaxNumberClockUartCFG)"!]U)


/**
 *@brief    Pre-processor switch to enable/disable the API Uart_VersionInfoApi.
 */
#define UART_GETVERSION_INFO_API           [!WS "4"!][!IF "UartGeneral/UartVersionInfoApi = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


/**
 *@brief    Pre-processor switch to enable/disable UartEnableInterrupt.
 */
#define UART_ENABLE_INTERRUPT           [!WS "4"!][!IF "UartGeneral/UartEnableInterrupt = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]


/**
 *@brief    Pre-processor switch to enable/disable UartDmaEnable.
 */
#define UART_ENABLE_DMA           [!WS "4"!][!IF "UartGeneral/UartDmaEnable = 'true'"!](STD_ON)[!ELSE!](STD_OFF)[!ENDIF!]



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


#ifdef __cplusplus
}
#endif

#endif /* CDD_UART_CFG_H */

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
[!ENDCODE!][!//