/****************************************************************************
 * arch/hexagon/src/qemu-virt/qemu_virt_systemreset.c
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

#include "hexagon_internal.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_systemreset
 *
 * Description:
 *   H2 has no guest reset; stop the guest, which ends QEMU.
 *
 ****************************************************************************/

void up_systemreset(void)
{
  hexagon_vm_stop(HEXAGON_VM_STOP_POWEROFF);

  for (; ; );
}
