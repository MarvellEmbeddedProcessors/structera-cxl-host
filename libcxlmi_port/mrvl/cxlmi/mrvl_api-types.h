/* SPDX-License-Identifier: LGPL-2.1-or-later
*
* Marvell extensions for libcxlmi
*/

#ifndef _LIBCXLMI_MRVL_API_TYPES_H
#define _LIBCXLMI_MRVL_API_TYPES_H

#include <stdint.h>
#include <linux/types.h>

/* Get Telemetry Groups Sublist (opcode C001h)*/
struct mrvl_cmd_get_telemetry_groups_sublist_req
{
	uint16_t start_idx;
	uint16_t max_num_entries;
} __attribute__((packed));

struct mrvl_cmd_get_telemetry_groups_sublist_rsp
{
	uint16_t start_idx;
	uint16_t num_entries_in_response;
	uint16_t total_num_entries;
	uint8_t sku;
	uint8_t reserved;
	struct __attribute__((packed)) {
		uint16_t group_id;
		uint16_t group_version;
		uint32_t num_items;
	} group_entries[14]; // total number of telemetry groups
} __attribute__((packed));

/* Get Telemetry Groups Subitems (opcode C002h)*/
struct mrvl_cmd_get_telemetry_group_subitems_req
{
	uint16_t group_id;
	uint16_t start_id;
	uint16_t max_items;
} __attribute__((packed));

struct mrvl_cmd_get_telemetry_group_subitems_rsp
{
	uint16_t start_id;
	uint16_t num_items;
	uint8_t sku;
	uint8_t reserved[3];
	uint64_t timestamp;
	uint64_t group_items[];
} __attribute__((packed));

#endif // _LIBCXLMI_MRVL_API_TYPES_H