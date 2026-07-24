/***********************************************************************************************************************
 * Project Name: Classic_Autosar_01
 *
 * File Name: Dio_Types.h
 *
 * Description: Implementation of DIO_TYPES High Level layer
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

#ifndef DIO_TYPES_H
#define DIO_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/
#include "Std_Types.h"

/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/
#define DIO_TYPES_SW_MAJOR_VERSION        0U
#define DIO_TYPES_SW_MINOR_VERSION        0U
#define DIO_TYPES_SW_PATCH_VERSION        1U

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/

/**
 * @brief  Physical level values a DIO channel can have.
 * @details SRS ID: SWS_Dio_00089, SWS_Dio_00185
 */
#define STD_LOW     ((Dio_LevelType)0x00U)
#define STD_HIGH    ((Dio_LevelType)0x01U)

/***********************************************************************************************************************
 *                                       LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
 **********************************************************************************************************************/

/**
 * @brief   Numeric ID of a DIO channel (single pin).
 * @details SRS ID: SWS_Dio_00182. Range covers all available DIO channels (PinId scheme,
 *          identical numbering to Port_Gpio_Ip pin IDs: PA_00..PI_15 -> 0..143).
 */
typedef uint8 Dio_ChannelType;

/**
 * @brief   Numeric ID of a DIO port.
 * @details SRS ID: SWS_Dio_00183. 0 = GPIOA, 1 = GPIOB, ... 8 = GPIOI on STM32F4xx.
 */
typedef uint8 Dio_PortType;

/**
 * @brief   Possible levels a DIO channel can have (input or output).
 * @details SRS ID: SWS_Dio_00185
 */
typedef uint8 Dio_LevelType;

/**
 * @brief   Value of an entire DIO port. Width covers the largest port on the MCU
 *          which may be accessed by the DIO driver (STM32F4xx GPIO = 16-bit).
 * @details SRS ID: SWS_Dio_00103, SWS_Dio_00186
 */
typedef uint16 Dio_PortLevelType;

/**
 * @brief   Definition of a channel group: several adjoining DIO channels within one port.
 * @details SRS ID: SWS_Dio_00184, SWS_Dio_00056
 */
typedef struct
{
    Dio_PortLevelType mask;   /* Positions of the channel group within the port         */
    uint8             offset; /* Position of the group on the port, counted from LSB    */
    Dio_PortType      port;   /* Port on which the channel group is defined             */
} Dio_ChannelGroupType;

#ifdef __cplusplus
}
#endif

#endif /* DIO_TYPES_H */

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
