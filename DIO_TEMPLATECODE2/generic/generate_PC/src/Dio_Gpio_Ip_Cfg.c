[!CODE!][!//
[!AUTOSPACING!]
/***********************************************************************************************************************
 * Project Name: Classic_Autosar_01
 *
 * File Name: Dio_Gpio_Ip_Cfg.c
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

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/
#include "Dio_Gpio_Ip_Cfg.h"
#include "Common.h"
#include "stm32f4xx.h"   /* GPIOA..GPIOI peripheral base addresses (CMSIS device header) */

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/

/**
 * @brief   Base register addresses of the 9 physical GPIO ports on STM32F4xx, ordered A..I.
 *          Index in Dio_Gpio_Ip_PortConfig[] below = DioPortId as configured in the .xdm
 *          (ECUC_Dio_00145) and MUST follow the project convention 0=GPIOA ... 8=GPIOI.
 */
[!CODE!]
#define DIO_GPIO_IP_GPIOA_BASE  ((Dio_Gpio_Ip_GpioRegType *)GPIOA_BASE)
#define DIO_GPIO_IP_GPIOB_BASE  ((Dio_Gpio_Ip_GpioRegType *)GPIOB_BASE)
#define DIO_GPIO_IP_GPIOC_BASE  ((Dio_Gpio_Ip_GpioRegType *)GPIOC_BASE)
#define DIO_GPIO_IP_GPIOD_BASE  ((Dio_Gpio_Ip_GpioRegType *)GPIOD_BASE)
#define DIO_GPIO_IP_GPIOE_BASE  ((Dio_Gpio_Ip_GpioRegType *)GPIOE_BASE)
#define DIO_GPIO_IP_GPIOF_BASE  ((Dio_Gpio_Ip_GpioRegType *)GPIOF_BASE)
#define DIO_GPIO_IP_GPIOG_BASE  ((Dio_Gpio_Ip_GpioRegType *)GPIOG_BASE)
#define DIO_GPIO_IP_GPIOH_BASE  ((Dio_Gpio_Ip_GpioRegType *)GPIOH_BASE)
#define DIO_GPIO_IP_GPIOI_BASE  ((Dio_Gpio_Ip_GpioRegType *)GPIOI_BASE)
[!ENDCODE!][!//

/***********************************************************************************************************************
 *                                                  LOCAL CONSTANTS
 **********************************************************************************************************************/

/**
 * @brief   Per-port register mapping. Index = DioPortId (SWS_Dio ECUC_Dio_00145),
 *          0=GPIOA .. 8=GPIOI. STM32F4xx GPIO ports are full 16-bit -> mask 0xFFFF.
 *          This table is a fixed hardware fact (all 9 ports always exist); DioConfig/DioPort
 *          in the .xdm only selects which of these get a symbolic name + channels, it does
 *          not re-number the physical hardware.
 * @details SRS ID: SRS_Dio_12352, SWS_Dio_00053
 */
[!CODE!]
const Dio_Gpio_Ip_PortConfigType Dio_Gpio_Ip_PortConfig[DIO_GPIO_IP_NUM_PHYSICAL_PORTS] =
{
    { DIO_GPIO_IP_GPIOA_BASE, 0xFFFFU }, /* DioPortId 0 -> GPIOA */
    { DIO_GPIO_IP_GPIOB_BASE, 0xFFFFU }, /* DioPortId 1 -> GPIOB */
    { DIO_GPIO_IP_GPIOC_BASE, 0xFFFFU }, /* DioPortId 2 -> GPIOC */
    { DIO_GPIO_IP_GPIOD_BASE, 0xFFFFU }, /* DioPortId 3 -> GPIOD */
    { DIO_GPIO_IP_GPIOE_BASE, 0xFFFFU }, /* DioPortId 4 -> GPIOE */
    { DIO_GPIO_IP_GPIOF_BASE, 0xFFFFU }, /* DioPortId 5 -> GPIOF */
    { DIO_GPIO_IP_GPIOG_BASE, 0xFFFFU }, /* DioPortId 6 -> GPIOG */
    { DIO_GPIO_IP_GPIOH_BASE, 0xFFFFU }, /* DioPortId 7 -> GPIOH */
    { DIO_GPIO_IP_GPIOI_BASE, 0xFFFFU }  /* DioPortId 8 -> GPIOI */
};
[!ENDCODE!][!//

/**
 * @brief   Per-channel register + bit mapping, GENERATED from DioConfig/DioPort/DioChannel
 *          in the .xdm. Only channels the integrator actually declared appear here - not all
 *          144 physical pins. This is the "rai data" (data-spreading) step: each DioChannelId
 *          (ECUC_Dio_00147, same 0..143 PA_00..PI_15 numbering as Port_Gpio_Ip) is resolved to
 *          {GPIOx base, bit mask, port index}, consumed directly by Dio_Gpio_Ip.c read/write -
 *          no pointer chasing or division/modulo at runtime.
 * @details SRS ID: SRS_Dio_12352, SWS_Dio_00128, SWS_Dio_00180
 *          NOTE: the GPIOx base macro is picked HERE, at generation time, from DioPortId -
 *          never by indexing back into Dio_Gpio_Ip_PortConfig[], since reading another
 *          global const object's member is not a valid C constant initializer.
 */
[!CODE!]
const Dio_Gpio_Ip_ChannelConfigType Dio_Gpio_Ip_ChannelConfig[DIO_GPIO_IP_NUM_OF_CHANNEL_CONFIG] =
{
[!ENDCODE!][!//
[!NOCODE!]
    [!VAR "PortLetters" = "'ABCDEFGHI'"!][!//
[!ENDNOCODE!]
[!LOOP "DioConfig/DioPort/*"!][!//
    [!VAR "DioPortIdVal" = "num:i(node:value(./DioPortId))"!][!//
    [!VAR "PortLetter"   = "substring($PortLetters, $DioPortIdVal + 1, 1)"!][!//
    [!VAR "DioPortName"  = "node:name(.)"!][!//
    [!LOOP "DioChannel/*"!][!//
        [!VAR "ChIdVal" = "num:i(node:value(./DioChannelId))"!][!//
        [!VAR "BitPos"  = "num:i($ChIdVal mod 16)"!][!//
[!CODE!][!WS "4"!]{ /* [!"$DioPortName"!].[!"node:name(.)"!] (DioChannelId=[!"$ChIdVal"!], DioPortId=[!"$DioPortIdVal"!]) */
[!WS "8"!]DIO_GPIO_IP_GPIO[!"$PortLetter"!]_BASE, (uint16)(1U << [!"$BitPos"!]U), (uint8)[!"$DioPortIdVal"!]U },
[!ENDCODE!][!//
    [!ENDLOOP!][!//
[!ENDLOOP!][!//
[!CODE!]
};
[!ENDCODE!][!//

/***********************************************************************************************************************
 *                                                 GLOBAL VARIABLES
 **********************************************************************************************************************/

#ifdef __cplusplus
}
#endif

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
[!ENDCODE!][!//
