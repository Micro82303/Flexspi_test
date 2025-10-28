/*
 * Copyright 2018-2021 NXP
 * All rights reserved.
 *
 * SPDXLicense-Identifier: BSD-3-Clause
 */
#include "flash_config.h"

/* Component ID definition, used by tools. */
#ifndef FSL_COMPONENT_ID
#define FSL_COMPONENT_ID "platform.drivers.flash_config"
#endif

/*******************************************************************************
 * Code
 ******************************************************************************/
#if defined(BOOT_HEADER_ENABLE) && (BOOT_HEADER_ENABLE == 1)
#if defined(__ARMCC_VERSION) || defined(__GNUC__)
__attribute__((section(".flash_conf"), used))
#elif defined(__ICCARM__)
#pragma location = ".flash_conf"
#endif

const flexspi_nor_config_t flash_config = {
		.memConfig =
		{
				.tag = FLEXSPI_CFG_BLK_TAG,
				.version = FLEXSPI_CFG_BLK_VERSION,
				.readSampleClkSrc = kFlexSPIReadSampleClk_LoopbackFromDqsPad,
				.csHoldTime = 3,
				.csSetupTime = 3,
				.deviceModeCfgEnable = 0,
				.deviceModeType = kDeviceConfigCmdType_Generic,
				.waitTimeCfgCommands = 0,
				.controllerMiscOption = (1u << kFlexSpiMiscOffset_SafeConfigFreqEnable),
				.deviceType = kFlexSpiDeviceType_SerialNOR,
				.sflashPadType = kSerialFlash_4Pads,
				.serialClkFreq = kFlexSpiSerialClk_80MHz,
				.sflashA1Size = 8ul * 1024u * 1024u,
				.lookupTable =
				{
						/* Read */
						[0] = FLEXSPI_LUT_SEQ(CMD_SDR, FLEXSPI_1PAD, 0xEB, RADDR_SDR, FLEXSPI_4PAD, 0x18),
						[1] = FLEXSPI_LUT_SEQ(MODE8_SDR, FLEXSPI_4PAD, 0x00, DUMMY_SDR,
								FLEXSPI_4PAD, 0x04),
								[2] = FLEXSPI_LUT_SEQ(READ_SDR, FLEXSPI_4PAD, 0x04, STOP_EXE, FLEXSPI_1PAD, 0x0),
								/* Read Status */
								[4 * 1 + 0] = FLEXSPI_LUT_SEQ(CMD_SDR, FLEXSPI_1PAD, 0x05, READ_SDR,
										FLEXSPI_1PAD, 0x24),
										/* Write Enable */
										[4 * 3 + 0] = FLEXSPI_LUT_SEQ(CMD_SDR, FLEXSPI_1PAD, 0x06, STOP_EXE,
												FLEXSPI_1PAD, 0x00),
				},
		},
		.pageSize = 256u,
		.sectorSize = 4u * 1024u,
		.blockSize = 64u * 1024u,
		.flashStateCtx = 0,
};
#endif /* BOOT_HEADER_ENABLE */
