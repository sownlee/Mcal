/***********************************************************************************************************************
 * Project Name: Classic_Autosar_02
 *
 * File Name: Dio_Gpio_Ip.h
 *
 * Description: Implementation of Dio_Gpio_Ip IP Level layer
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

#ifndef DIO_GPIO_IP_H
#define DIO_GPIO_IP_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/
#include "Dio_Types.h"
#include "Dio_Gpio_Ip_Cfg.h"

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/

/**
 * @brief  API service called with an invalid ChannelId / PortId / ChannelGroup.
 *         Mirrors SWS_Dio_91001 error codes, reported by the caller (Dio.c) via Det_ReportError.
 */
#define DIO_GPIO_IP_E_PARAM_INVALID_CHANNEL_ID   (uint8)(0x0AU)
#define DIO_GPIO_IP_E_PARAM_INVALID_PORT_ID      (uint8)(0x14U)
#define DIO_GPIO_IP_E_PARAM_INVALID_GROUP        (uint8)(0x1FU)

/***********************************************************************************************************************
 *                                       LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                             LOCAL FUNCTION PROTOTYPES
 **********************************************************************************************************************/

/**
 * @brief   Reads the physical level of one channel directly from IDR.
 * @details SRS ID: SWS_Dio_00011, SWS_Dio_00083 (STM32F4xx IDR reflects the pin state even
 *          when it is configured as output push-pull, so no ODR fallback path is needed).
 */
Dio_LevelType Dio_Gpio_Ip_ReadChannel(Dio_ChannelType ChannelId);

/**
 * @brief   Sets one channel's level using BSRR (atomic set/reset - satisfies SWS_Dio_00005:
 *          "Interruptible read-modify-write sequences are not allowed"). A plain
 *          "ODR |= mask" / "ODR &= ~mask" would NOT be atomic on this MCU and must never be
 *          used here.
 * @details SRS ID: SWS_Dio_00006, SWS_Dio_00005
 */
void Dio_Gpio_Ip_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level);

/**
 * @brief   Reads an entire port's IDR, masked to the port's valid-bit width.
 * @details SRS ID: SWS_Dio_00013, SWS_Dio_00104
 */
Dio_PortLevelType Dio_Gpio_Ip_ReadPort(Dio_PortType PortId);

/**
 * @brief   Writes an entire port via BSRR: sets bits present in Level, resets the rest,
 *          in a single atomic register write (SWS_Dio_00005 / SWS_Dio_00035).
 * @details SRS ID: SWS_Dio_00007, SWS_Dio_00004, SWS_Dio_00105
 */
void Dio_Gpio_Ip_WritePort(Dio_PortType PortId, Dio_PortLevelType Level);

/**
 * @brief   Writes a subset of a port's bits (selected by Mask) via BSRR, leaving all other
 *          bits (including input channels) untouched in the same atomic write.
 * @details SRS ID: SWS_Dio_00200, SWS_Dio_00201, SWS_Dio_00204
 */
void Dio_Gpio_Ip_MaskedWritePort(Dio_PortType PortId, Dio_PortLevelType Level, Dio_PortLevelType Mask);

#ifdef __cplusplus
}
#endif

#endif /* DIO_GPIO_IP_H */

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
