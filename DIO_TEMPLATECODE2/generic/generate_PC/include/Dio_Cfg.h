[!CODE!][!//
[!AUTOSPACING!][!//
/***********************************************************************************************************************
 * Project Name: Classic_Autosar_01
 *
 * File Name: Dio_Cfg.h
 *
 * Description: Implementation of DIO_CFG High Level layer
 *
 * AutoSAR Version:         4.4.0
 *
 * Compiler: GCC IAR GHS TASKING
 *
 * Revision:
 *              Version         Date                Change History
 *              0.0.1          07/19/2026           Initial version
 *
 **********************************************************************************************************************/

#ifndef DIO_CFG_H
#define DIO_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/
[!IF "var:defined('postBuildVariant')"!][!//
    [!LOOP "as:modconf('EcuC')[1]/EcucPostBuildVariants/EcucPostBuildVariantRef/*"!][!//
#include "Dio_[!"substring-after(substring-after(substring-after(node:value(.),'/'),'/'),'/')"!]_PBcfg.h"
    [!ENDLOOP!][!//
[!ELSE!]
#include "Dio_PBcfg.h"
[!ENDIF!]
#include "Dio_Types.h"

/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/
#define DIO_CFG_SW_MAJOR_VERSION        0U
#define DIO_CFG_SW_MINOR_VERSION        0U
#define DIO_CFG_SW_PATCH_VERSION        1U

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/

/**
 * @brief   Definition of Dio external configure at High layer.
 */
[!IF "(IMPLEMENTATION_CONFIG_VARIANT = 'VariantPostBuild' or (variant:size()>1))"!][!//
#define DIO_CONFIG_EXT \
    [!IF "var:defined('postBuildVariant')"!][!//
        [!LOOP "variant:all()"!][!//
                DIO_CONFIG_[!"."!]_PB \
        [!ENDLOOP!][!//
    [!ELSE!][!//
                DIO_CONFIG_PB
    [!ENDIF!]
[!ENDIF!]

/**
 * @brief   Enable or Disable Development Error Detection.
 */
#define DIO_DEV_ERROR_DETECT           [!IF "DioGeneral/DioDevErrorDetect"!][!WS "8"!](STD_ON)[!ELSE!][!WS "4"!](STD_OFF)[!ENDIF!]

/**
 * @brief   Enable or disable Dio_GetVersionInfo API function.
 */
#define DIO_VERSION_INFO_API           [!IF "DioGeneral/DioVersionInfoApi"!][!WS "8"!](STD_ON)[!ELSE!][!WS "4"!](STD_OFF)[!ENDIF!]

/**
 * @brief   Enable or disable Dio_FlipChannel API function.
 */
#define DIO_FLIP_CHANNEL_API           [!IF "DioGeneral/DioFlipChannelApi"!][!WS "8"!](STD_ON)[!ELSE!][!WS "4"!](STD_OFF)[!ENDIF!]

/**
 * @brief   Enable or disable Dio_MaskedWritePort API function.
 */
#define DIO_MASKED_WRITE_PORT_API      [!IF "DioGeneral/DioMaskedWritePortApi"!][!WS "8"!](STD_ON)[!ELSE!][!WS "4"!](STD_OFF)[!ENDIF!]

/**
 * @brief   Enable or Disable Dio driver Pre-Compile configuration.
 */
[!IF "IMPLEMENTATION_CONFIG_VARIANT='VariantPreCompile' and variant:size()<=1"!][!//
#define DIO_PRECOMPILE_SUPPORT     (STD_ON)
[!ELSE!][!//
#define DIO_PRECOMPILE_SUPPORT     (STD_OFF)
[!ENDIF!][!//

/**
 * @brief   Symbolic names for DioPort / DioChannel / DioChannelGroup.
 * @details SRS ID: SRS_Dio_12355 (SWS_Dio_00017, SWS_Dio_00020, SWS_Dio_00022)
 *          Values MUST stay consistent with DioPortId / DioChannelId used to generate
 *          Dio_Gpio_Ip_PortConfig[] / Dio_Gpio_Ip_ChannelConfig[] in Dio_Gpio_Ip_Cfg.c.
 */
[!NOCODE!]
    [!SELECT "DioConfig"!][!//
        [!LOOP "DioPort/*"!][!//
            [!VAR "NameOfPort" = "node:name(.)"!][!//
[!CODE!][!//
#define DioConf_DioPort_[!"$NameOfPort"!]  [!WS "4"!]([!"node:value(./DioPortId)"!]U)
[!ENDCODE!][!//
            [!LOOP "DioChannel/*"!][!//
[!CODE!][!//
#define DioConf_DioChannel_[!"node:name(.)"!]  [!WS "4"!]([!"node:value(./DioChannelId)"!]U)
[!ENDCODE!][!//
            [!ENDLOOP!][!//
        [!ENDLOOP!][!//
    [!ENDSELECT!][!//
[!ENDNOCODE!]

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

#endif /* DIO_CFG_H */

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
[!ENDCODE!][!//
