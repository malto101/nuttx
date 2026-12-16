/****************************************************************************
 * arch/hexagon/src/qemu-virt/qemu_virt_lowsetup.c
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <nuttx/serial/uart_pl011.h>

#include "hexagon_internal.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: hexagon_lowsetup
 *
 * Description:
 *   Early console setup, before nx_start().
 *
 ****************************************************************************/

void hexagon_lowsetup(void)
{
#ifdef USE_EARLYSERIALINIT
  pl011_earlyserialinit();
#endif
}
