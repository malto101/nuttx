/****************************************************************************
 * arch/hexagon/src/common/hexagon_start.c
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <nuttx/arch.h>
#include <nuttx/init.h>

#include "hexagon_internal.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: hexagon_start
 *
 * Description:
 *   C entry from the reset code, with the event vectors installed, the
 *   idle stack set up and .bss cleared.  .data is loaded in place.
 *
 ****************************************************************************/

void hexagon_start(void)
{
  hexagon_lowsetup();

#ifdef CONFIG_DEBUG_FEATURES
  up_putc('A');
  up_putc('\n');
#endif

  nx_start();

  for (; ; );
}
