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
};

#endif // _LIBCXLMI_MRVL_PRIVATE_H