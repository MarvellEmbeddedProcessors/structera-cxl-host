/* SPDX-License-Identifier: LGPL-2.1-or-later
*
* Marvell extensions for libcxlmi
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
};

#endif // _LIBCXLMI_MRVL_PRIVATE_H