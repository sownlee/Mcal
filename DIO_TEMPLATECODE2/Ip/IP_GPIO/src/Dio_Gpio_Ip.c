/***********************************************************************************************************************
 * Project Name: Classic_Autosar_02
 *
 * File Name: Dio_Gpio_Ip.c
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

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/
#include "Dio_Gpio_Ip.h"

/***********************************************************************************************************************
 *                                                  GLOBAL FUNCTION
 **********************************************************************************************************************/

Dio_LevelType Dio_Gpio_Ip_ReadChannel(Dio_ChannelType ChannelId)
{
    const Dio_Gpio_Ip_ChannelConfigType *cfg = &Dio_Gpio_Ip_ChannelConfig[ChannelId];

    /* SWS_Dio_00083: STM32F4xx IDR returns the real pin level for both input and
     * output-configured pins, so this single path covers 00083 and 00084. */
    return ((cfg->GpioBaseAddr_ptr->IDR & cfg->BitMask_u16) != 0U) ? STD_HIGH : STD_LOW;
}

void Dio_Gpio_Ip_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level)
{
    const Dio_Gpio_Ip_ChannelConfigType *cfg = &Dio_Gpio_Ip_ChannelConfig[ChannelId];

    /* BSRR[0:15] = set bits, BSRR[16:31] = reset bits - single atomic write,
     * no read-modify-write on ODR (SWS_Dio_00005). */
    if (Level == STD_HIGH)
    {
        cfg->GpioBaseAddr_ptr->BSRR = (uint32)cfg->BitMask_u16;
    }
    else
    {
        cfg->GpioBaseAddr_ptr->BSRR = ((uint32)cfg->BitMask_u16 << 16U);
    }
}

Dio_PortLevelType Dio_Gpio_Ip_ReadPort(Dio_PortType PortId)
{
    const Dio_Gpio_Ip_PortConfigType *cfg = &Dio_Gpio_Ip_PortConfig[PortId];

    /* SWS_Dio_00104: mask off any bits beyond the port's valid width (0xFFFF on this MCU,
     * kept generic in case a narrower virtual port is configured). */
    return (Dio_PortLevelType)(cfg->GpioBaseAddr_ptr->IDR & cfg->PortWidthMask_u16);
}

void Dio_Gpio_Ip_WritePort(Dio_PortType PortId, Dio_PortLevelType Level)
{
    const Dio_Gpio_Ip_PortConfigType *cfg = &Dio_Gpio_Ip_PortConfig[PortId];
    uint32 setMask   = (uint32)(Level & cfg->PortWidthMask_u16);
    uint32 resetMask = (uint32)((~Level) & cfg->PortWidthMask_u16) << 16U;

    /* Single atomic BSRR write sets configured '1' bits and resets '0' bits together;
     * input channels are physically unaffected by BSRR (SWS_Dio_00004/00035/00108). */
    cfg->GpioBaseAddr_ptr->BSRR = setMask | resetMask;
}

void Dio_Gpio_Ip_MaskedWritePort(Dio_PortType PortId, Dio_PortLevelType Level, Dio_PortLevelType Mask)
{
    const Dio_Gpio_Ip_PortConfigType *cfg = &Dio_Gpio_Ip_PortConfig[PortId];
    uint32 setMask   = (uint32)(Level & Mask & cfg->PortWidthMask_u16);
    uint32 resetMask = (uint32)((~Level) & Mask & cfg->PortWidthMask_u16) << 16U;

    /* Only bits selected by Mask are touched; everything else (incl. input channels
     * and non-masked output channels) stays untouched in the same atomic write. */
    cfg->GpioBaseAddr_ptr->BSRR = setMask | resetMask;
}

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
