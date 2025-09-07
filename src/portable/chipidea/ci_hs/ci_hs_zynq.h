/*
 * The MIT License (MIT)
 *
 * Copyright (c) 2021, Ha Thach (tinyusb.org)
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 *
 * This file is part of the TinyUSB stack.
 */

#ifndef _CI_HS_ZYNQ_H_
#define _CI_HS_ZYNQ_H_

#include "xparameters.h"
#include "xscugic.h"

extern XScuGic IntcInstance;

static const ci_hs_controller_t _ci_controller[] =
{
    { .reg_base = XPS_USB0_BASEADDR, .irqnum = XPS_USB0_INT_ID},
    { .reg_base = XPS_USB1_BASEADDR, .irqnum = XPS_USB1_INT_ID}
};

#define CI_HS_REG(_port)        ((ci_hs_regs_t*) _ci_controller[_port].reg_base)

//------------- DCD -------------//
#define CI_DCD_INT_ENABLE(_p)   XScuGic_Enable (&IntcInstance, _ci_controller[_p].irqnum)
#define CI_DCD_INT_DISABLE(_p)  XScuGic_Disable(&IntcInstance, _ci_controller[_p].irqnum)

//------------- HCD -------------//
#define CI_HCD_INT_ENABLE(_p)   XScuGic_Enable (&IntcInstance, _ci_controller[_p].irqnum)
#define CI_HCD_INT_DISABLE(_p)  XScuGic_Disable(&IntcInstance, _ci_controller[_p].irqnum)

//------------- DCache -------------//
#if CFG_TUD_MEM_DCACHE_ENABLE || CFG_TUH_MEM_DCACHE_ENABLE
TU_ATTR_ALWAYS_INLINE static inline uint32_t round_up_to_cache_line_size(uint32_t size) {
  if (size & (CFG_TUD_MEM_DCACHE_LINE_SIZE-1)) {
    size = (size & ~(CFG_TUD_MEM_DCACHE_LINE_SIZE-1)) + CFG_TUD_MEM_DCACHE_LINE_SIZE;
  }
  return size;
}

TU_ATTR_ALWAYS_INLINE static inline bool zynq_dcache_clean(void const* addr, uint32_t data_size) {
  const uintptr_t addr32 = (uintptr_t) addr;
  TU_ASSERT(tu_is_aligned32(addr32));
  data_size = round_up_to_cache_line_size(data_size);
  // Use flush instead of clean for now
  Xil_DCacheFlushRange((unsigned int)addr32, data_size);
  return true;
}

TU_ATTR_ALWAYS_INLINE static inline bool zynq_dcache_invalidate(void const* addr, uint32_t data_size) {
  const uintptr_t addr32 = (uintptr_t) addr;
  // Invalidating does not push cached changes back to RAM so we need to be
  // *very* careful when we do it. If we're not aligned, then we risk resetting
  // values back to their RAM state.
  TU_ASSERT(tu_is_aligned32(addr32));
  data_size = round_up_to_cache_line_size(data_size);
  Xil_DCacheInvalidateRange((unsigned int)addr32, data_size);
  return true;
}

TU_ATTR_ALWAYS_INLINE static inline bool zynq_dcache_clean_invalidate(void const* addr, uint32_t data_size) {
  const uintptr_t addr32 = (uintptr_t) addr;
  TU_ASSERT(tu_is_aligned32(addr32));
  data_size = round_up_to_cache_line_size(data_size);
  Xil_DCacheFlushRange((unsigned int)addr32, data_size);
  return true;
}
#endif

#endif
