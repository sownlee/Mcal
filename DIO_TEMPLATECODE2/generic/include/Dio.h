/***********************************************************************************************************************
 * Project Name: Classic_Autosar_01
 *
 * File Name: Dio.h
 *
 * Description: Implementation of DIO High Level layer (AUTOSAR API)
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

#ifndef DIO_H
#define DIO_H

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/
#include "Dio_Types.h"
#include "Dio_Cfg.h"
#include "Std_Types.h"
#if (DIO_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

/***********************************************************************************************************************
 *                                                 SOURCE FILE VERSION
 **********************************************************************************************************************/
#define DIO_SW_MAJOR_VERSION        0U
#define DIO_SW_MINOR_VERSION        0U
#define DIO_SW_PATCH_VERSION        1U

#define DIO_MODULE_ID               (120U)
#define DIO_VENDOR_ID                (99U)
#define DIO_INSTANCE_ID              (0U)

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/

/**
 * @brief   DET error codes.
 * @details SRS ID: SWS_Dio_91001
 */
#define DIO_E_PARAM_INVALID_CHANNEL_ID   (uint8)(0x0AU)
#define DIO_E_PARAM_INVALID_PORT_ID      (uint8)(0x14U)
#define DIO_E_PARAM_INVALID_GROUP        (uint8)(0x1FU)
#define DIO_E_PARAM_POINTER              (uint8)(0x20U)

/**
 * @brief   Service IDs, per SWS_Dio 9.3.
 */
#define DIO_SID_READ_CHANNEL             (uint8)(0x00U)
#define DIO_SID_WRITE_CHANNEL            (uint8)(0x01U)
#define DIO_SID_READ_PORT                (uint8)(0x02U)
#define DIO_SID_WRITE_PORT               (uint8)(0x03U)
#define DIO_SID_READ_CHANNEL_GROUP       (uint8)(0x04U)
#define DIO_SID_WRITE_CHANNEL_GROUP      (uint8)(0x05U)
#define DIO_SID_GET_VERSION_INFO         (uint8)(0x12U)
#define DIO_SID_FLIP_CHANNEL             (uint8)(0x11U)
#define DIO_SID_MASKED_WRITE_PORT        (uint8)(0x13U)

/***********************************************************************************************************************
 *                                             LOCAL FUNCTION PROTOTYPES
 **********************************************************************************************************************/

/**
 * @brief   Returns the level of the specified DIO channel.
 * @details SRS ID: SWS_Dio_00133, SWS_Dio_00027, SWS_Dio_00074
 */
Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId);

/**
 * @brief   Sets the level of a single DIO channel.
 * @details SRS ID: SWS_Dio_00134, SWS_Dio_00006, SWS_Dio_00028, SWS_Dio_00029, SWS_Dio_00079
 */
void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level);

/**
 * @brief   Returns the level of all channels of the specified port.
 * @details SRS ID: SWS_Dio_00135, SWS_Dio_00031, SWS_Dio_00104
 */
Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId);

/**
 * @brief   Sets the levels of all output channels of the specified port; input channels unaffected.
 * @details SRS ID: SWS_Dio_00136, SWS_Dio_00034, SWS_Dio_00035, SWS_Dio_00105, SWS_Dio_00108
 */
void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level);

/**
 * @brief   Reads a subset of the adjoining bits of a port (channel group), aligned to LSB.
 * @details SRS ID: SWS_Dio_00137, SWS_Dio_00037, SWS_Dio_00092, SWS_Dio_00093
 */
Dio_PortLevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr);

/**
 * @brief   Sets a subset of the adjoining bits of a port (channel group) to a specified level.
 * @details SRS ID: SWS_Dio_00138, SWS_Dio_00039, SWS_Dio_00040, SWS_Dio_00090, SWS_Dio_00091
 */
void Dio_WriteChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr, Dio_PortLevelType Level);

#if (DIO_VERSION_INFO_API == STD_ON)
/**
 * @brief   Returns the version information of this module.
 * @details SRS ID: SWS_Dio_00139, SWS_Dio_00189, SRS_BSW_00411
 */
void Dio_GetVersionInfo(Std_VersionInfoType *VersionInfo);
#endif

#if (DIO_FLIP_CHANNEL_API == STD_ON)
/**
 * @brief   Flips (inverts) the level of a channel and returns the resulting level.
 * @details SRS ID: SWS_Dio_00190, SWS_Dio_00191, SWS_Dio_00192, SWS_Dio_00193
 */
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId);
#endif

#if (DIO_MASKED_WRITE_PORT_API == STD_ON)
/**
 * @brief   Sets the levels of the channels selected by Mask; unselected/input channels unaffected.
 * @details SRS ID: SWS_Dio_00300, SWS_Dio_00202, SWS_Dio_00203, SWS_Dio_00204
 */
void Dio_MaskedWritePort(Dio_PortType PortId, Dio_PortLevelType Level, Dio_PortLevelType Mask);
#endif

#ifdef __cplusplus
}
#endif

#endif /* DIO_H */

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
