/***********************************************************************************************************************
 * Project Name: Classic_Autosar_01
 *
 * File Name: Dio.c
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

/***********************************************************************************************************************
 *                                                     INCLUDES
 **********************************************************************************************************************/
#include "Dio.h"
#include "Dio_Gpio_Ip.h"

/***********************************************************************************************************************
 *                                                   LOCAL MACROS
 **********************************************************************************************************************/

/***********************************************************************************************************************
 *                                             LOCAL FUNCTION PROTOTYPES
 **********************************************************************************************************************/
#if (DIO_DEV_ERROR_DETECT == STD_ON)
static boolean Dio_IsChannelIdValid(Dio_ChannelType ChannelId);
static boolean Dio_IsPortIdValid(Dio_PortType PortId);
static boolean Dio_IsGroupPtrValid(const Dio_ChannelGroupType *GroupPtr);
#endif

/***********************************************************************************************************************
 *                                                  LOCAL FUNCTION
 **********************************************************************************************************************/
#if (DIO_DEV_ERROR_DETECT == STD_ON)
static boolean Dio_IsChannelIdValid(Dio_ChannelType ChannelId)
{
    return (ChannelId < DIO_GPIO_IP_NUM_OF_CHANNEL_CONFIG) ? TRUE : FALSE;
}

static boolean Dio_IsPortIdValid(Dio_PortType PortId)
{
    return (PortId < DIO_GPIO_IP_NUM_OF_PORT_CONFIG) ? TRUE : FALSE;
}

static boolean Dio_IsGroupPtrValid(const Dio_ChannelGroupType *GroupPtr)
{
    /* SWS_Dio_00114: NULL pointer or PortId out of range -> invalid group */
    if (GroupPtr == NULL_PTR)
    {
        return FALSE;
    }
    return Dio_IsPortIdValid(GroupPtr->port);
}
#endif

/***********************************************************************************************************************
 *                                                  GLOBAL FUNCTION
 **********************************************************************************************************************/

Dio_LevelType Dio_ReadChannel(Dio_ChannelType ChannelId)
{
    Dio_LevelType level = STD_LOW;

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    if (Dio_IsChannelIdValid(ChannelId) == FALSE)
    {
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_SID_READ_CHANNEL,
                               DIO_E_PARAM_INVALID_CHANNEL_ID);
        return STD_LOW; /* SWS_Dio_00119-equivalent: do not process on error */
    }
#endif

    level = Dio_Gpio_Ip_ReadChannel(ChannelId);
    return level;
}

void Dio_WriteChannel(Dio_ChannelType ChannelId, Dio_LevelType Level)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
    if (Dio_IsChannelIdValid(ChannelId) == FALSE)
    {
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_SID_WRITE_CHANNEL,
                               DIO_E_PARAM_INVALID_CHANNEL_ID);
        return; /* SWS_Dio_00119: do not process the write command on error */
    }
#endif

    Dio_Gpio_Ip_WriteChannel(ChannelId, Level);
}

Dio_PortLevelType Dio_ReadPort(Dio_PortType PortId)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
    if (Dio_IsPortIdValid(PortId) == FALSE)
    {
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_SID_READ_PORT,
                               DIO_E_PARAM_INVALID_PORT_ID);
        return (Dio_PortLevelType)0U;
    }
#endif

    return Dio_Gpio_Ip_ReadPort(PortId);
}

void Dio_WritePort(Dio_PortType PortId, Dio_PortLevelType Level)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
    if (Dio_IsPortIdValid(PortId) == FALSE)
    {
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_SID_WRITE_PORT,
                               DIO_E_PARAM_INVALID_PORT_ID);
        return;
    }
#endif

    Dio_Gpio_Ip_WritePort(PortId, Level);
}

Dio_PortLevelType Dio_ReadChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr)
{
    Dio_PortLevelType portValue;

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    if (Dio_IsGroupPtrValid(ChannelGroupIdPtr) == FALSE)
    {
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_SID_READ_CHANNEL_GROUP,
                               DIO_E_PARAM_INVALID_GROUP);
        return (Dio_PortLevelType)0U;
    }
#endif

    portValue = Dio_Gpio_Ip_ReadPort(ChannelGroupIdPtr->port);

    /* SWS_Dio_00092/00093: mask then shift down to LSB */
    return (Dio_PortLevelType)((portValue & ChannelGroupIdPtr->mask) >> ChannelGroupIdPtr->offset);
}

void Dio_WriteChannelGroup(const Dio_ChannelGroupType *ChannelGroupIdPtr, Dio_PortLevelType Level)
{
    Dio_PortLevelType maskedLevel;

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    if (Dio_IsGroupPtrValid(ChannelGroupIdPtr) == FALSE)
    {
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_SID_WRITE_CHANNEL_GROUP,
                               DIO_E_PARAM_INVALID_GROUP);
        return;
    }
#endif

    /* SWS_Dio_00090/00091: shift Level up to its group position, then mask */
    maskedLevel = (Dio_PortLevelType)((Level << ChannelGroupIdPtr->offset) & ChannelGroupIdPtr->mask);

    /* SWS_Dio_00040: must not disturb the rest of the port -> masked write only */
    Dio_Gpio_Ip_MaskedWritePort(ChannelGroupIdPtr->port, maskedLevel, ChannelGroupIdPtr->mask);
}

#if (DIO_VERSION_INFO_API == STD_ON)
void Dio_GetVersionInfo(Std_VersionInfoType *VersionInfo)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
    if (VersionInfo == NULL_PTR)
    {
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_SID_GET_VERSION_INFO,
                               DIO_E_PARAM_POINTER);
        return; /* SWS_Dio_00189: raise DET and return without any action */
    }
#endif

    VersionInfo->vendorID         = DIO_VENDOR_ID;
    VersionInfo->moduleID         = DIO_MODULE_ID;
    VersionInfo->sw_major_version = DIO_SW_MAJOR_VERSION;
    VersionInfo->sw_minor_version = DIO_SW_MINOR_VERSION;
    VersionInfo->sw_patch_version = DIO_SW_PATCH_VERSION;
}
#endif

#if (DIO_FLIP_CHANNEL_API == STD_ON)
Dio_LevelType Dio_FlipChannel(Dio_ChannelType ChannelId)
{
    Dio_LevelType current;
    Dio_LevelType flipped;

#if (DIO_DEV_ERROR_DETECT == STD_ON)
    if (Dio_IsChannelIdValid(ChannelId) == FALSE)
    {
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_SID_FLIP_CHANNEL,
                               DIO_E_PARAM_INVALID_CHANNEL_ID);
        return STD_LOW;
    }
#endif

    /* SWS_Dio_00191/00192: read current level (works for both input and output channels;
     * for input channels the write below has no physical effect, per SWS_Dio_00193). */
    current = Dio_Gpio_Ip_ReadChannel(ChannelId);
    flipped = (current == STD_HIGH) ? STD_LOW : STD_HIGH;
    Dio_Gpio_Ip_WriteChannel(ChannelId, flipped);

    return flipped;
}
#endif

#if (DIO_MASKED_WRITE_PORT_API == STD_ON)
void Dio_MaskedWritePort(Dio_PortType PortId, Dio_PortLevelType Level, Dio_PortLevelType Mask)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
    if (Dio_IsPortIdValid(PortId) == FALSE)
    {
        (void)Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_SID_MASKED_WRITE_PORT,
                               DIO_E_PARAM_INVALID_PORT_ID);
        return;
    }
#endif

    Dio_Gpio_Ip_MaskedWritePort(PortId, Level, Mask);
}
#endif

/*--------------------------------------------------- End Of File -----------------------------------------------------*/
