/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (c) 2024 Unisemipower / Infinix X6882 6.12 port
 */

#ifndef __LINUX_UPM7610_H
#define __LINUX_UPM7610_H

#include "std_tcpci_v10.h"
#include "pd_dbg_info.h"

#define UPM7610_VID			0x362f
#define UPM7610_PID			0x7610

#define UPM7610_REG_CC_CTRL		(0x92)
#define UPM7610_REG_VDR_DEF_STATUS	(0x97)
#define UPM7610_REG_VDR_DEF_ALERT	(0x98)
#define UPM7610_REG_VDR_DEF_ALERT_MASK	(0x99)
#define UPM7610_REG_RESET_CTRL		(0xA0)
#define UPM7610_REG_HIDDEN_MODE		(0xB0)
#define UPM7610_REG_DEBUG_B9		(0xB9)
#define UPM7610_REG_TRIM_R4		(0xC4)
#define UPM7610_REG_TRIM_R5		(0xC5)
#define UPM7610_REG_TRIM_C6		(0xC6)

#define UPM7610_REG_VBUS_80		(1 << 1)
#define UPM7610_REG_INT_VBUS_80		(1 << 1)
#define UPM7610_REG_M_VBUS_80		(1 << 1)
#define UPM7610_REG_M_WAKEUP		(1 << 7)

#define UPM7610_REG_SWRESET_MASK	(1 << 0)

#define UPM7610_INFO_ENABLE		0
#if UPM7610_INFO_ENABLE
#define UPM7610_INFO(format, args...)	pr_info("UPM7610-INFO: %s() " format, __func__, ##args)
#else
#define UPM7610_INFO(format, args...)
#endif

#endif /* __LINUX_UPM7610_H */
