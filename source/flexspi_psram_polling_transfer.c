/*
 * Copyright 2019-2022 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_flexspi.h"
#include "app.h"
#include "fsl_debug_console.h"

#include "fsl_flexspi.h"
#include "board.h"
#include "clock_config.h"
#include "pin_mux.h"








//Step 1: Clock Configuration

//Step 2: Pin Configuration

//Step 3: Basic FlexSPI Initialization

//Step 4: Device Configuration

//Step 5: LUT Configuration (Most Critical)


//Step 6: Basic Transfer Functions




int main(void)
{
    BOARD_InitHardware();

    PRINTF("Ready - trigger logic analyzer now\r\n");

    static uint8_t data[4] = {0xA5, 0xAF, 0xFF, 0xA5};

    flexspi_transfer_t xfer = {
        .deviceAddress = 0,
        .port = kFLEXSPI_PortA1,
        .cmdType = kFLEXSPI_Write,
        .SeqNumber = 1,
        .seqIndex = 0,
        .data = (uint32_t*)data,
        .dataSize = 4
    };

    // Send once
    FLEXSPI_TransferBlocking(FLEXSPI1, &xfer);

    PRINTF("Transfer complete\r\n");
    while(1);
}





