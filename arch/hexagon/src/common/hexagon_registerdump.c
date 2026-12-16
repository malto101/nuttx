/****************************************************************************
 * arch/hexagon/src/common/hexagon_registerdump.c
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <inttypes.h>
#include <stdint.h>

#include <nuttx/arch.h>
#include <nuttx/debug.h>
#include <nuttx/irq.h>
#include <nuttx/sched.h>

#include "hexagon_internal.h"

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: up_dump_register
 ****************************************************************************/

void up_dump_register(FAR void *dumpregs)
{
  volatile uintptr_t *regs = dumpregs ? dumpregs : running_regs();
  int i;

  for (i = 0; i < 32; i += 4)
    {
      _alert("R%d: %08" PRIxPTR " %08" PRIxPTR " %08" PRIxPTR
             " %08" PRIxPTR "\n",
             i, regs[i], regs[i + 1], regs[i + 2], regs[i + 3]);
    }

  _alert("SA0: %08" PRIxPTR " LC0: %08" PRIxPTR " SA1: %08" PRIxPTR
         " LC1: %08" PRIxPTR "\n",
         regs[REG_SA0], regs[REG_LC0], regs[REG_SA1], regs[REG_LC1]);
  _alert("M0: %08" PRIxPTR " M1: %08" PRIxPTR " USR: %08" PRIxPTR
         " P3:0: %08" PRIxPTR "\n",
         regs[REG_M0], regs[REG_M1], regs[REG_USR], regs[REG_P3_0]);
  _alert("PC: %08" PRIxPTR " GSR: %08" PRIxPTR " BADVA: %08" PRIxPTR "\n",
         regs[REG_PC], regs[REG_GSR], regs[REG_BADVA]);
}
