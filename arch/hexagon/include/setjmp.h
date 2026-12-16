/****************************************************************************
 * arch/hexagon/include/setjmp.h
 *
 * Copyright (c) Qualcomm Technologies, Inc. and/or its subsidiaries.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
 *
 ****************************************************************************/

#ifndef __ARCH_HEXAGON_INCLUDE_SETJMP_H
#define __ARCH_HEXAGON_INCLUDE_SETJMP_H

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>
#include <nuttx/compiler.h>

#include <stdint.h>

/****************************************************************************
 * Public Types
 ****************************************************************************/

/* r16-r27, r30, r31, r29 and a pad word: memd needs 8-byte alignment */

struct setjmp_buf_s
{
  uint64_t regs[8];
};

/* Traditional typedef for setjmp_buf */

typedef struct setjmp_buf_s jmp_buf[1];

/****************************************************************************
 * Public Function Prototypes
 ****************************************************************************/

int setjmp(jmp_buf env);
void longjmp(jmp_buf env, int val) noreturn_function;

#endif /* __ARCH_HEXAGON_INCLUDE_SETJMP_H */
