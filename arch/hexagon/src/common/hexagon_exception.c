/****************************************************************************
 * arch/hexagon/src/common/hexagon_exception.c
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <assert.h>
#include <inttypes.h>
#include <stdint.h>

#include <nuttx/arch.h>
#include <nuttx/debug.h>
#include <nuttx/irq.h>

#include "hexagon_internal.h"

/****************************************************************************
 * Private Functions
 ****************************************************************************/

static const char *hexagon_event_str(uint32_t event)
{
  switch (event)
    {
      case HEXAGON_EVENT_MACHCHK:
        return "machine check";
      case HEXAGON_EVENT_GENERAL:
        return "general exception";
      case HEXAGON_EVENT_DEBUG:
        return "debug";
      case HEXAGON_EVENT_TRAP0:
        return "trap0";
      default:
        return "reserved";
    }
}

/****************************************************************************
 * Public Functions
 ****************************************************************************/

/****************************************************************************
 * Name: hexagon_exception
 ****************************************************************************/

void hexagon_exception(uint32_t event, uintptr_t *regs)
{
  _alert("EXCEPTION: %s, cause %02" PRIxPTR ", PC %08" PRIxPTR
         ", BADVA %08" PRIxPTR ", SP %08" PRIxPTR "\n",
         hexagon_event_str(event), regs[REG_GSR] & HEXAGON_GSR_CAUSE,
         regs[REG_PC], regs[REG_BADVA], regs[REG_SP]);

  up_irq_save();
  up_set_interrupt_context(true);
  PANIC_WITH_REGS("panic", regs);
}
