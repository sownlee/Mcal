[!CODE!][!//
[!AUTOSPACING!][!//
/***********************************************************************************************************************
 * Project Name: Classic_Autosar_01
 *
 * File Name: Dio_Gpio_Ip_Cfg.h
 *
 * Description: Implementation of Dio_Gpio_Ip_Cfg High Level layer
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

#ifndef DIO_GPIO_IP_CFG_H
#define DIO_GPIO_IP_CFG_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/
[!IF "var:defined('postBuildVariant')"!][!//
[!LOOP "variant:all()"!][!//
#include "Dio_Gpio_Ip_[!"."!]_PBcfg.h"
[!ENDLOOP!][!//
[!ELSE!][!//
#include "Dio_Gpio_Ip_PBcfg.h"
[!ENDIF!][!//
#include "Dio_Gpio_Ip_Types.h"
/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/

/**
 * @brief   Definition of software version number at IP layer.
 */
#define DIO_GPIO_IP_CFG_SW_MAJOR_VERSION        0U
#define DIO_GPIO_IP_CFG_SW_MINOR_VERSION        0U
#define DIO_GPIO_IP_CFG_SW_PATCH_VERSION        1U

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/

/**
 * @brief   Definition of Dio external configure at IP layer.
 */
#define DIO_IP_CONFIG_EXT \
[!IF "var:defined('postBuildVariant')"!][!//
[!LOOP "variant:all()"!][!//
        DIO_IP_CONFIG_[!"."!]_PB \
[!ENDLOOP!][!//
[!ELSE!][!//
        DIO_IP_CONFIG_PB
[!ENDIF!]

/**
 * @brief   Count the currently defined number of DIO channels (all pins configured as GPIO by Port).
 * @details NOTE: this counts channels referenced under DioConfig/DioPort/DioChannel, i.e. only the
 *          pins the application actually maps to a Dio channel - NOT every physical pin on the MCU.
 */
[!SELECT "DioConfig"!][!//
#define DIO_GPIO_IP_NUM_OF_CHANNEL_CONFIG                        ([!"num:i(count(DioPort/*/DioChannel/*))"!]U)
#define DIO_GPIO_IP_NUM_OF_PORT_CONFIG                           ([!"num:i(count(DioPort/*))"!]U)
[!ENDSELECT!][!//

/**
 * @brief   Physical pin identification (shared numbering with Port_Gpio_Ip: PA_00..PI_15 -> 0..143).
 *          Kept here (not re-derived from Port) so Dio has no build dependency on Port's headers.
 */
[!CODE!]
#define DIO_GPIO_IP_PA_00                       (0U)
#define DIO_GPIO_IP_PA_01                       (1U)
#define DIO_GPIO_IP_PA_02                       (2U)
#define DIO_GPIO_IP_PA_03                       (3U)
#define DIO_GPIO_IP_PA_04                       (4U)
#define DIO_GPIO_IP_PA_05                       (5U)
#define DIO_GPIO_IP_PA_06                       (6U)
#define DIO_GPIO_IP_PA_07                       (7U)
#define DIO_GPIO_IP_PA_08                       (8U)
#define DIO_GPIO_IP_PA_09                       (9U)
#define DIO_GPIO_IP_PA_10                       (10U)
#define DIO_GPIO_IP_PA_11                       (11U)
#define DIO_GPIO_IP_PA_12                       (12U)
#define DIO_GPIO_IP_PA_13                       (13U)
#define DIO_GPIO_IP_PA_14                       (14U)
#define DIO_GPIO_IP_PA_15                       (15U)
#define DIO_GPIO_IP_PB_00                       (16U)
#define DIO_GPIO_IP_PB_01                       (17U)
#define DIO_GPIO_IP_PB_02                       (18U)
#define DIO_GPIO_IP_PB_03                       (19U)
#define DIO_GPIO_IP_PB_04                       (20U)
#define DIO_GPIO_IP_PB_05                       (21U)
#define DIO_GPIO_IP_PB_06                       (22U)
#define DIO_GPIO_IP_PB_07                       (23U)
#define DIO_GPIO_IP_PB_08                       (24U)
#define DIO_GPIO_IP_PB_09                       (25U)
#define DIO_GPIO_IP_PB_10                       (26U)
#define DIO_GPIO_IP_PB_11                       (27U)
#define DIO_GPIO_IP_PB_12                       (28U)
#define DIO_GPIO_IP_PB_13                       (29U)
#define DIO_GPIO_IP_PB_14                       (30U)
#define DIO_GPIO_IP_PB_15                       (31U)
#define DIO_GPIO_IP_PC_00                       (32U)
#define DIO_GPIO_IP_PC_01                       (33U)
#define DIO_GPIO_IP_PC_02                       (34U)
#define DIO_GPIO_IP_PC_03                       (35U)
#define DIO_GPIO_IP_PC_04                       (36U)
#define DIO_GPIO_IP_PC_05                       (37U)
#define DIO_GPIO_IP_PC_06                       (38U)
#define DIO_GPIO_IP_PC_07                       (39U)
#define DIO_GPIO_IP_PC_08                       (40U)
#define DIO_GPIO_IP_PC_09                       (41U)
#define DIO_GPIO_IP_PC_10                       (42U)
#define DIO_GPIO_IP_PC_11                       (43U)
#define DIO_GPIO_IP_PC_12                       (44U)
#define DIO_GPIO_IP_PC_13                       (45U)
#define DIO_GPIO_IP_PC_14                       (46U)
#define DIO_GPIO_IP_PC_15                       (47U)
#define DIO_GPIO_IP_PD_00                       (48U)
#define DIO_GPIO_IP_PD_01                       (49U)
#define DIO_GPIO_IP_PD_02                       (50U)
#define DIO_GPIO_IP_PD_03                       (51U)
#define DIO_GPIO_IP_PD_04                       (52U)
#define DIO_GPIO_IP_PD_05                       (53U)
#define DIO_GPIO_IP_PD_06                       (54U)
#define DIO_GPIO_IP_PD_07                       (55U)
#define DIO_GPIO_IP_PD_08                       (56U)
#define DIO_GPIO_IP_PD_09                       (57U)
#define DIO_GPIO_IP_PD_10                       (58U)
#define DIO_GPIO_IP_PD_11                       (59U)
#define DIO_GPIO_IP_PD_12                       (60U)
#define DIO_GPIO_IP_PD_13                       (61U)
#define DIO_GPIO_IP_PD_14                       (62U)
#define DIO_GPIO_IP_PD_15                       (63U)
#define DIO_GPIO_IP_PE_00                       (64U)
#define DIO_GPIO_IP_PE_01                       (65U)
#define DIO_GPIO_IP_PE_02                       (66U)
#define DIO_GPIO_IP_PE_03                       (67U)
#define DIO_GPIO_IP_PE_04                       (68U)
#define DIO_GPIO_IP_PE_05                       (69U)
#define DIO_GPIO_IP_PE_06                       (70U)
#define DIO_GPIO_IP_PE_07                       (71U)
#define DIO_GPIO_IP_PE_08                       (72U)
#define DIO_GPIO_IP_PE_09                       (73U)
#define DIO_GPIO_IP_PE_10                       (74U)
#define DIO_GPIO_IP_PE_11                       (75U)
#define DIO_GPIO_IP_PE_12                       (76U)
#define DIO_GPIO_IP_PE_13                       (77U)
#define DIO_GPIO_IP_PE_14                       (78U)
#define DIO_GPIO_IP_PE_15                       (79U)
#define DIO_GPIO_IP_PF_00                       (80U)
#define DIO_GPIO_IP_PF_01                       (81U)
#define DIO_GPIO_IP_PF_02                       (82U)
#define DIO_GPIO_IP_PF_03                       (83U)
#define DIO_GPIO_IP_PF_04                       (84U)
#define DIO_GPIO_IP_PF_05                       (85U)
#define DIO_GPIO_IP_PF_06                       (86U)
#define DIO_GPIO_IP_PF_07                       (87U)
#define DIO_GPIO_IP_PF_08                       (88U)
#define DIO_GPIO_IP_PF_09                       (89U)
#define DIO_GPIO_IP_PF_10                       (90U)
#define DIO_GPIO_IP_PF_11                       (91U)
#define DIO_GPIO_IP_PF_12                       (92U)
#define DIO_GPIO_IP_PF_13                       (93U)
#define DIO_GPIO_IP_PF_14                       (94U)
#define DIO_GPIO_IP_PF_15                       (95U)
#define DIO_GPIO_IP_PG_00                       (96U)
#define DIO_GPIO_IP_PG_01                       (97U)
#define DIO_GPIO_IP_PG_02                       (98U)
#define DIO_GPIO_IP_PG_03                       (99U)
#define DIO_GPIO_IP_PG_04                       (100U)
#define DIO_GPIO_IP_PG_05                       (101U)
#define DIO_GPIO_IP_PG_06                       (102U)
#define DIO_GPIO_IP_PG_07                       (103U)
#define DIO_GPIO_IP_PG_08                       (104U)
#define DIO_GPIO_IP_PG_09                       (105U)
#define DIO_GPIO_IP_PG_10                       (106U)
#define DIO_GPIO_IP_PG_11                       (107U)
#define DIO_GPIO_IP_PG_12                       (108U)
#define DIO_GPIO_IP_PG_13                       (109U)
#define DIO_GPIO_IP_PG_14                       (110U)
#define DIO_GPIO_IP_PG_15                       (111U)
#define DIO_GPIO_IP_PH_00                       (112U)
#define DIO_GPIO_IP_PH_01                       (113U)
#define DIO_GPIO_IP_PH_02                       (114U)
#define DIO_GPIO_IP_PH_03                       (115U)
#define DIO_GPIO_IP_PH_04                       (116U)
#define DIO_GPIO_IP_PH_05                       (117U)
#define DIO_GPIO_IP_PH_06                       (118U)
#define DIO_GPIO_IP_PH_07                       (119U)
#define DIO_GPIO_IP_PH_08                       (120U)
#define DIO_GPIO_IP_PH_09                       (121U)
#define DIO_GPIO_IP_PH_10                       (122U)
#define DIO_GPIO_IP_PH_11                       (123U)
#define DIO_GPIO_IP_PH_12                       (124U)
#define DIO_GPIO_IP_PH_13                       (125U)
#define DIO_GPIO_IP_PH_14                       (126U)
#define DIO_GPIO_IP_PH_15                       (127U)
#define DIO_GPIO_IP_PI_00                       (128U)
#define DIO_GPIO_IP_PI_01                       (129U)
#define DIO_GPIO_IP_PI_02                       (130U)
#define DIO_GPIO_IP_PI_03                       (131U)
#define DIO_GPIO_IP_PI_04                       (132U)
#define DIO_GPIO_IP_PI_05                       (133U)
#define DIO_GPIO_IP_PI_06                       (134U)
#define DIO_GPIO_IP_PI_07                       (135U)
#define DIO_GPIO_IP_PI_08                       (136U)
#define DIO_GPIO_IP_PI_09                       (137U)
#define DIO_GPIO_IP_PI_10                       (138U)
#define DIO_GPIO_IP_PI_11                       (139U)
#define DIO_GPIO_IP_PI_12                       (140U)
#define DIO_GPIO_IP_PI_13                       (141U)
#define DIO_GPIO_IP_PI_14                       (142U)
#define DIO_GPIO_IP_PI_15                       (143U)
[!ENDCODE!][!//

/**
 * @brief   Number of physical GPIO ports available on STM32F4xx (GPIOA..GPIOI).
 */
#define DIO_GPIO_IP_NUM_PHYSICAL_PORTS                      (9U)

/**
 * @brief   Enable or Disable Development Error Detection.
 */
#define DIO_GPIO_IP_DEV_ERROR_DETECT           [!IF "DioGeneral/DioDevErrorDetect"!][!WS "8"!](STD_ON)[!ELSE!][!WS "4"!](STD_OFF)[!ENDIF!]

/**
 * @brief   Enable or disable Dio_FlipChannel API function.
 */
#define DIO_GPIO_IP_FLIP_CHANNEL_API           [!IF "DioGeneral/DioFlipChannelApi"!][!WS "8"!](STD_ON)[!ELSE!][!WS "4"!](STD_OFF)[!ENDIF!]

/**
 * @brief   Enable or disable Dio_MaskedWritePort API function.
 */
#define DIO_GPIO_IP_MASKED_WRITE_PORT_API      [!IF "DioGeneral/DioMaskedWritePortApi"!][!WS "8"!](STD_ON)[!ELSE!][!WS "4"!](STD_OFF)[!ENDIF!]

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

/**
 * @brief   Channel and Port configuration tables (defined in Dio_Gpio_Ip_Cfg.c).
 */
extern const Dio_Gpio_Ip_ChannelConfigType Dio_Gpio_Ip_ChannelConfig[DIO_GPIO_IP_NUM_OF_CHANNEL_CONFIG];
extern const Dio_Gpio_Ip_PortConfigType    Dio_Gpio_Ip_PortConfig[DIO_GPIO_IP_NUM_OF_PORT_CONFIG];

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

#endif /* DIO_GPIO_IP_CFG_H */

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
[!ENDCODE!][!//
