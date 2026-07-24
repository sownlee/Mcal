################################################################################
# Information module
################################################################################
DEV_MODULE_NAME = Uart
DEV_PLATFORM_NAME = STM32F4XX

################################################################################
# BSW module ID (see 'AUTOSAR_BasicSoftwareModules.pdf' for details)
################################################################################
DEV_MODULE_ID_AUTOSAR = 255

# Get docs files
DEV_SRC_FILES +=$(MODULE_PATH)/specific/$(PLATFORM_NAME)/doc/design/1.txt@outdir=doc/design \
				$(MODULE_PATH)/specific/$(PLATFORM_NAME)/doc/FMEA/1.txt@outdir=doc/FMEA \
				$(MODULE_PATH)/specific/$(PLATFORM_NAME)/doc/reports/1.txt@outdir=doc/reports \
				$(MODULE_PATH)/specific/$(PLATFORM_NAME)/doc/requirement/SRS/1.txt@outdir=doc/requirement/SRS \
				$(MODULE_PATH)/specific/$(PLATFORM_NAME)/doc/review_checklist/1.txt@outdir=doc/review_checklist \

# Get example folder
DEV_SRC_DIR =$(MODULE_PATH)/specific/$(PLATFORM_NAME)/examples

################################################################################
# List of files and directories to build the tresos plugin
################################################################################

# Get xdm file
DEV_SRC_FILES = $(MODULE_PATH)/specific/$(PLATFORM_NAME)/config/Uart.xdm@outdir=config \

# Get source and include template (Post-Compiler) files
DEV_SRC_FILES +=$(MODULE_PATH)/generic/generate_PC/include/CDD_Uart_Cfg.h@outdir=generate_PC/include \
				$(MODULE_PATH)/generic/generate_PC/include/Uart_Ip_Cfg.h@outdir=generate_PC/include \
				$(MODULE_PATH)/generic/generate_PC/include/Uart_Ip_Types_Cfg.h@outdir=generate_PC/include \
				$(MODULE_PATH)/generic/generate_PC/include/Uart_Ipc_Cfg.h@outdir=generate_PC/include \
				$(MODULE_PATH)/generic/generate_PC/src/CDD_Uart_Cfg.c@outdir=generate_PC/src \
				$(MODULE_PATH)/generic/generate_PC/src/Uart_Ip_Cfg.c@outdir=generate_PC/src \
				
# Get source and include template (Post-Build) files
DEV_SRC_FILES +=$(MODULE_PATH)/generic/generate_PB/include/CDD_Uart_PB.h@outdir=generate_PB/include \
				$(MODULE_PATH)/generic/generate_PB/include/Uart_Ip_PB.h@outdir=generate_PB/include \
				$(MODULE_PATH)/generic/generate_PB/include/Uart_Ipc_PB.h@outdir=generate_PB/include \
				$(MODULE_PATH)/generic/generate_PB/src/CDD_Uart_PB.c@outdir=generate_PB/src \
				$(MODULE_PATH)/generic/generate_PB/src/Uart_Ip_PB.c@outdir=generate_PB/src \
				$(MODULE_PATH)/generic/generate_PB/src/Uart_Ipc_PB.c@outdir=generate_PB/src \
				$(MODULE_PATH)/generic/generate_PB/Uart_Ip_GenConfigAndClock.m@outdir=generate_PB \

# Get source and include files
DEV_SRC_FILES +=$(MODULE_PATH)/generic/include/CDD_Uart.h@outdir=include \
				$(MODULE_PATH)/generic/include/CDD_Uart_Types.h@outdir=include \
				$(MODULE_PATH)/generic/include/CDD_Uart_VersionInfo.h@outdir=include \
				$(MODULE_PATH)/generic/src/CDD_Uart.c@outdir=src \
				$(MODULE_PATH)/specific/$(PLATFORM_NAME)/include/Uart_Ipc.h@outdir=include \
				$(MODULE_PATH)/specific/$(PLATFORM_NAME)/include/Uart_Ipc_Types.h@outdir=include \
				$(MODULE_PATH)/specific/$(PLATFORM_NAME)/src/Uart_Ipc.c@outdir=src \
				$(MODULE_PATH)/Ip/IP_HULA/Hw/include/Uart_Hw.h@outdir=include \
				$(MODULE_PATH)/Ip/IP_HULA/Hw/src/Uart_Hw.c@outdir=src \
				$(MODULE_PATH)/Ip/IP_HULA/include/Uart_Ip.h@outdir=include \
				$(MODULE_PATH)/Ip/IP_HULA/include/Uart_Ip_Devassert.h@outdir=include \
				$(MODULE_PATH)/Ip/IP_HULA/include/Uart_Ip_irq.h@outdir=include \
				$(MODULE_PATH)/Ip/IP_HULA/include/Uart_Ip_Types.h@outdir=include \
				$(MODULE_PATH)/Ip/IP_HULA/include/Uart_Ip_VersionInfo.h@outdir=include \
				$(MODULE_PATH)/Ip/IP_HULA/src/Uart_Ip.c@outdir=src \
				
