/*
* Copyright (c) 2026 Marvell. All rights reserved.
* Unless otherwise expressly stated, this source code is licensed
* pursuant to the Marvell Limited Use License Agreement (LULA):
* https://www.marvell.com/agreement.html
* SPDX-License-Identifier: LicenseRef-Proprietary-Marvell
* SPDX-License-Identifier: LGPL-2.1-or-later
*/

#ifndef _LIBCXLMI_MRVL_PRIVATE_H
#define _LIBCXLMI_MRVL_PRIVATE_H

enum {
	TELEMETRY = 0xC0,
	#define GET_GRPS_SUBLIST 0x1
	#define GET_GRP_SUBITEMS 0x2
	QOS_CONTROL = 0xC1,
	#define ENABLE_QOS_INTLOAD 0x0
	#define SET_QOS_INTLOAD 0x1
	#define GET_QOS_DEVLOAD 0x2
	CORE_MGMT = 0xD0,
	#define LOAD_CORE_IMAGE 0x1
	#define RESET_CORE 0x2
	#define GET_CORE_STATUS 0x3
	#define GET_CORE_CUSTOM_DATA 0x4
	#define LAST_CORE_CMD_STATUS 0x5
	PAGE = 0xE0,
	#define GET_CAPABILITIES 0x1
	#define TRIM_PAGE_RANGES 0x2
	#define FLUSH_PAGE_RANGES 0x3
	CDB = 0xE1,
	#define GET_COMPRESSION_CONFIG 0x0
	#define SET_COMPRESSION_CONFIG 0x1
	DRAM = 0xE2,
	#define DRAM_DECODE_ADDRESS 0x0
	#define GET_DIMM_SPD_DATA 0x1
	#define DPA_DERIVE_ADDRESS 0x2
	#define GET_COMPONENTS_VERSION_INFO 0x3
	#define GET_VERSION_INFO 0x4
	#define GET_DTB_VERSION_INFO 0x5
	LOGGING = 0xE3,
	#define SET_LOG_LEVEL 0x0
	#define GET_COMPONENT_LOGS 0x1
	#define CONFIG_HOTPAGE 0x2
	#define GET_LOG_LEVEL 0x3
	#define GET_KEEP_ALIVE 0x4
	ERROR_INJECTION = 0xE4,
	#define INJECT_MEMORY_ERROR 0x0
	#define INJECT_CORE_ERROR 0x1
	DEBUG = 0xE5,
	#define GET_DEBUG_CONFIG 0x1
	#define SET_DEBUG_CONFIG 0x2
	#define GET_DEBUG_TRACES 0x3
	#define GET_DPA_DECODE_PARAMS 0x4
	ADV_TEST_PPR = 0xE6,
	#define BOOTCFG_QUERY 0x0
	#define BOOTCFG_ENABLE_PPR 0x1
	#define BOOTCFG_SET_ADV_TESTS 0x2
	#define BOOTCFG_CLEAR 0x3
	#define GET_PPR_STATUS 0x4
	#define GET_ADV_TEST_STATUS 0x5
	#define READ_PPR_LOG 0x6
	#define READ_ADV_TEST_LOG 0x7
	#define BOOTCFG_SET_RANK_SPARING 0x8
	SUBCORE = 0xF0,
	#define LOAD_SUBCORE_IMG 0x1
	#define RESET_SUBCORE 0x2
	#define GET_SUBCORE_STATUS 0x3
};

#endif // _LIBCXLMI_MRVL_PRIVATE_H
