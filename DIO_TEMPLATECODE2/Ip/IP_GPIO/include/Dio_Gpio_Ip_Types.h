/***********************************************************************************************************************
 * Project Name: Classic_Autosar_02
 *
 * File Name: Dio_Gpio_Ip_Types.h
 *
 * Description: Implementation of Dio_Gpio_Ip_Types IP Level layer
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

#ifndef DIO_GPIO_IP_TYPES_H
#define DIO_GPIO_IP_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/
#include "Std_Types.h"
#include "Dio_Gpio_Ip_Devassert.h"

/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                       LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
 **********************************************************************************************************************/

/*
 * NOTE: Dio does NOT own pin-mux / alternate-function configuration.
 * Per SWS_Dio_00001 / SWS_Dio_00061, that data belongs exclusively to the
 * Port module (Port_Gpio_Ip_PinConfigType / PinSettingType / AllModePinInfo).
 * The Dio IP layer only needs to know, for each already-configured channel,
 * WHICH register set and WHICH bit to read/write.
 */

/**
 *  @brief   Register set of one physical GPIO port, as memory-mapped on STM32F4xx.
 *  @details Design ID: Dio_Gpio_Ip_GpioRegType_Struct
 */
typedef struct
{
    volatile uint32 MODER;   /* offset 0x00 - not written by Dio, kept for readback checks */
    volatile uint32 OTYPER;  /* offset 0x04 */
    volatile uint32 OSPEEDR; /* offset 0x08 */
    volatile uint32 PUPDR;   /* offset 0x0C */
    volatile uint32 IDR;     /* offset 0x10 - Input Data Register  (read)                  */
    volatile uint32 ODR;     /* offset 0x14 - Output Data Register (read-back of output)   */
    volatile uint32 BSRR;    /* offset 0x18 - Bit Set/Reset Register (atomic write)        */
    volatile uint32 LCKR;    /* offset 0x1C */
    volatile uint32 AFR[2];  /* offset 0x20-0x24 - not written by Dio                      */
} Dio_Gpio_Ip_GpioRegType;

/**
 *  @brief   Maps one DIO channel (physical pin) to its GPIO register block and bit position.
 *  @details SRS ID: SRS_Dio_12355 (symbolic names), SWS_Dio_00180 (implementation-specific mapping)
 *           Design ID: Dio_Gpio_Ip_ChannelConfigType_Class
 */
typedef struct
{
    Dio_Gpio_Ip_GpioRegType *GpioBaseAddr_ptr; /* Base address of the owning GPIOx peripheral */
    uint16                   BitMask_u16;      /* Single-bit mask, e.g. (1U << 5) for pin 5   */
    uint8                    PortIdx_u8;       /* Port index (0=GPIOA .. 8=GPIOI)              */
} Dio_Gpio_Ip_ChannelConfigType;

/**
 *  @brief   Maps one DIO port to its GPIO register block (used by ReadPort/WritePort/MaskedWritePort).
 *  @details Design ID: Dio_Gpio_Ip_PortConfigType_Class
 */
typedef struct
{
    Dio_Gpio_Ip_GpioRegType *GpioBaseAddr_ptr; /* Base address of the owning GPIOx peripheral */
    uint16                   PortWidthMask_u16; /* SWS_Dio_00104/00105: valid-bit mask of port  */
} Dio_Gpio_Ip_PortConfigType;

/**
 *  @brief   Root config type passed to Dio_Gpio_Ip_Init (kept for symmetry with Port; Dio has
 *           no runtime init per SWS_Dio_00001, but the generator still emits one config root).
 *  @details Design ID: Dio_Gpio_Ip_ConfigType_Class
 */
typedef struct
{
    const Dio_Gpio_Ip_ChannelConfigType *ChannelConfig_ptr; /* Array indexed by Dio_ChannelType */
    const Dio_Gpio_Ip_PortConfigType   *PortConfig_ptr;     /* Array indexed by Dio_PortType    */
    uint8                               NumChannels_u8;
    uint8                               NumPorts_u8;
} Dio_Gpio_Ip_ConfigType;

#ifdef __cplusplus
}
#endif

#endif /* DIO_GPIO_IP_TYPES_H */

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
