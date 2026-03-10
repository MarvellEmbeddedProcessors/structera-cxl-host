/*
* Copyright (c) 2026 Marvell. All rights reserved.
* Unless otherwise expressly stated, this source code is licensed
* pursuant to the Marvell Limited Use License Agreement (LULA):
* https://www.marvell.com/agreement.html
* SPDX-License-Identifier: LicenseRef-Proprietary-Marvell
* SPDX-License-Identifier: LGPL-2.1-or-later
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
	} group_entries[];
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

/* Enable QoS Intload Control (opcode C100h)*/
struct mrvl_cmd_enable_qos_intload_control_req
{
	uint8_t config;
	uint8_t region;
	uint8_t override_value[4];
	uint16_t n_value;
} __attribute__((packed));

/* Set QoS Intload Control (opcode C101h)*/
struct mrvl_cmd_set_qos_intload_control_req
{
	uint8_t region;
	uint16_t threshold[3];
	uint8_t rsvd;
} __attribute__((packed));

/* Get QoS Devload Control (opcode C102h)*/
struct mrvl_cmd_get_qos_devload_control_req
{
	uint8_t region;
	uint8_t rsvd[7];
} __attribute__((packed));

struct mrvl_cmd_get_qos_devload_control_rsp
{
	uint16_t    total_drs_devload;
	uint16_t    total_ndr_devload;
	uint8_t     avg_drs_devload;
	uint8_t     avg_ndr_devload;
	uint16_t    threshold[3];
	uint16_t    n_value;
	uint8_t     override_value[4];
	uint8_t     config;
} __attribute__((packed));

/* Load Core Image (opcode D001h) */
struct mrvl_cmd_load_core_image_req
{
	uint64_t	img_addr_offset;
	uint64_t	img_info;
} __attribute__((packed));

struct mrvl_cmd_load_core_image_rsp
{
	uint16_t	vendor_return_code;
	uint16_t	reserved;
} __attribute__((packed));

/* Reset Core (opcode D002h) */
struct mrvl_cmd_reset_core_rsp
{
	uint16_t	vendor_return_code;
	uint16_t	reserved;
} __attribute__((packed));

/* Get Core Status (opcode D003h) */
struct mrvl_cmd_get_core_status_rsp
{
	uint8_t		core_status[16];
} __attribute__((packed));

/* Get Core Custom Data (opcode D004h) */
struct mrvl_cmd_get_core_custom_data_rsp
{
	uint32_t              custom_data_len;
	uint8_t               custom_data[];
} __attribute__((packed));

/* Last Core Command Status (opcode D005h) */
struct mrvl_cmd_last_core_command_status_req
{
	uint16_t	opcode;
	uint16_t	rsvd;
} __attribute__((packed));

struct mrvl_cmd_last_core_command_status_rsp
{
	uint8_t		status;
	uint8_t		percent_complete;
	uint16_t	opcode;
	uint16_t	ret_val;
} __attribute__((packed));

/* Get Page Capabilities (opcode E001h) */
struct mrvl_cmd_get_page_capabilities_rsp
{
	uint64_t max_trims;
	uint32_t max_trim_pages_per_range;
	uint16_t max_trim_page_ranges;
	uint16_t rsvd;
	uint32_t trim_buffer_read_index;
	uint32_t trim_buffer_write_index;
} __attribute__((packed));

/* Trim Page Range List (opcode E002h)/Flush Page Range List (opcode E003h)*/
struct mrvl_page_range_list
{
	uint64_t page_addr;
	uint32_t opcode;
	uint32_t num_pages;
} __attribute__((packed));

struct mrvl_cmd_page_ranges_list_req
{
	uint16_t num_ranges;
	struct mrvl_page_range_list page_range_list[];
} __attribute__((packed));

struct mrvl_cmd_page_ranges_list_rsp
{
	uint32_t trim_buffer_read_index;
	uint32_t trim_buffer_write_index;
} __attribute__((packed));

/* Get Compression Config (opcode 0xE100h) */
struct mrvl_cmd_get_compression_config_rsp
{
	struct __attribute__((packed)) {
		uint8_t     comp_effort;
		uint8_t     comp_ratio_threshold;
		uint32_t    free_list_low_threshold;
		uint32_t    free_list_high_threshold;
		uint8_t	    base_mdps_1;
		uint8_t	    effective_mdps_1;
		uint16_t    lru_cbusy_config;
		uint8_t     rsvd[2];
	} cdb_config[4];
	uint8_t		     ipg_size;
	uint16_t	     idc_size;
} __attribute__((packed));

/* Set Compression Config (opcode E101h) */
struct mrvl_cmd_set_compression_config_req
{
	uint8_t     comp_effort;
	uint8_t     comp_ratio_threshold;
	uint32_t    free_list_low_threshold;
	uint32_t    free_list_high_threshold;
	uint8_t	    base_mdps_1;
	uint8_t	    flags;
	uint8_t     rsvd[4];
} __attribute__((packed));

/* DRAM Decode Address (opcode E200h) */
struct mrvl_dram_address_info
{
	uint8_t		is_pa;
	union {
		uint64_t pa;
		struct __attribute__((packed))
		{
			uint64_t	offset;
			uint32_t	row;
			uint16_t	channel;
			uint16_t	dimm;
			uint16_t	rank;
			uint16_t	bank_group;
			uint16_t	bank;
			uint16_t	column;
		} dss_geometry;
	};
	uint8_t		rsvd[7];
} __attribute__((packed));

/* Get DIMM SPD Data (opcode E201h) */
struct mrvl_cmd_get_dimm_spd_data_req
{
	uint8_t	dimm_id;
} __attribute__((packed));

struct mrvl_cmd_get_dimm_spd_data_rsp
{
	#define DIMM_SPD_DATA_SIZE	1024
	uint8_t	data[DIMM_SPD_DATA_SIZE];
} __attribute__((packed));

/* DPA Derive Address (opcode E202h) */
struct mrvl_cmd_dpa_derive_req
{
	uint8_t is_relative;
	union {
		struct {
			uint8_t region;
			uint64_t offset;
			uint8_t rsvd0[6];
		} __attribute__((packed));
		struct {
			uint64_t hpa;
			uint8_t rsvd1[7];
		} __attribute__((packed));
	};
} __attribute__((packed));

struct mrvl_cmd_dpa_derive_rsp
{
	uint64_t	dpa;
} __attribute__((packed));

/* Get FW Components Version Info (opcode E203h) */
struct mrvl_cmd_get_fw_components_version_info_rsp {
	struct __attribute__((packed))
	{
		char fw_version_string[64];
	} component_info[8]; // number of components in firmware
} __attribute__((packed));

/* Get Version Information (opcode E204h) */
struct mrvl_cmd_get_version_info_req
{
	uint16_t    offset;
} __attribute__((packed));

struct mrvl_cmd_get_version_info_rsp
{
	uint16_t    total_log_size;
	uint16_t    current_log_size;
	uint16_t    current_offset;
	uint16_t    more_data;
	uint8_t     data[];
} __attribute__((packed));

/* Get DTB Version Information (opcode E205h) */
struct mrvl_cmd_get_dtb_version_info_req
{
	uint16_t    offset;
	uint8_t     dtb_type;
	uint8_t     rsvd;
} __attribute__((packed));

struct mrvl_cmd_get_dtb_version_info_rsp
{
	uint32_t    total_log_size;
	uint16_t    current_log_size;
	uint16_t    current_offset;
	uint16_t    more_data;
	uint16_t    rsvd;
	uint8_t     data[];
} __attribute__((packed));

/* Set Log Level (opcode E300h) */
struct mrvl_cmd_set_log_level_req
{
	uint8_t module_id;
	uint8_t log_level;
	uint16_t rsvd;
} __attribute__((packed));

/* Get Component Logs (opcode E301h) */
struct mrvl_cmd_get_component_logs_req
{
	uint8_t	    component_id;
	uint8_t	    rsvd[3];
} __attribute__((packed));

struct mrvl_cmd_get_component_logs_rsp
{
	uint16_t log_size;
	uint8_t  rsvd[6];
	uint8_t	 data[];
} __attribute__((packed));

/* Configure Hotpage (opcode E302h) */
struct mrvl_cmd_config_hotpage_req
{
        uint64_t     iova_addr;
        uint32_t     iova_region_size;
        uint8_t      region;
        uint8_t      rsvd[2];
        uint32_t     hotlist_size;
} __attribute__((packed));

/* Get Log Level (opcode E303h) */
struct mrvl_cmd_get_log_level_rsp
{
	uint8_t 	module_count;
	uint8_t 	rsvd[7];
	#define MRVL_FW_LOG_MODULE_COUNT 11 // number of modules in firmware
	struct __attribute__((packed))
	{
		uint8_t 	module_id;
		uint8_t 	log_level;
		uint8_t 	rsvd[6];
	} modules[MRVL_FW_LOG_MODULE_COUNT];
} __attribute__((packed));

/* Get Keep Alive Counters (opcode E304h) */
struct mrvl_cmd_get_keep_alive_counters_rsp
{
	uint8_t		num_counters;
	#define MRVL_KEEP_ALIVE_COUNTER_COUNT 5
	struct __attribute__((packed)) {
		uint8_t         counter_id;
		uint64_t        counter_value;
	} counters[MRVL_KEEP_ALIVE_COUNTER_COUNT];
} __attribute__((packed));

/* Inject Memory Error (opcode E400h) */
struct mrvl_cmd_inject_memory_error_req
{
    uint64_t     start_memory_addr;
    uint64_t     end_memory_addr;
    uint8_t      error_type;
    uint8_t      error_subtype;
    uint8_t      error_bit_mask_position;
	uint8_t      first_byte_number;
    uint8_t      ca_parity_error_cmd_type;
    uint8_t      ecc_target;
    uint8_t      rsvd[2];
} __attribute__((packed));

/* Inject Core Error (opcode E401h) */
struct mrvl_cmd_inject_core_error_req
{
	uint32_t     error_type;
	uint8_t      core_id;
	uint8_t      rsvd[3];
} __attribute__((packed));

/* Get Debug Config (opcode E501h) */
struct mrvl_cmd_get_debug_config_req
{
	uint16_t	config_id;
	uint16_t	payload_length;
	uint8_t		rsvd[4];
	uint8_t		data[];
} __attribute__((packed));

struct mrvl_cmd_get_debug_config_rsp
{
	union {
		uint32_t ltssm_state;
		uint64_t rutils_data;
		struct __attribute__((packed)) {
			uint64_t  perf_counter_config_reg;
			uint64_t  perf_counter_config_continue_reg;
			uint64_t  read_hit_config_reg;
			uint64_t  read_command_config_reg;
			uint64_t  write_command_config_reg;
		} dss_perf_counter_config;
	};
} __attribute__((packed));

/* Set Debug Config (opcode E502h) */
struct mrvl_cmd_set_debug_config_req
{
	uint16_t	config_id;
	uint16_t	payload_length;
	uint8_t		rsvd[4];
	uint8_t		data[];
} __attribute__((packed));

/* Get Debug Traces (opcode E503h) */
struct mrvl_cmd_get_debug_traces_req
{
	uint16_t      module_id;
	uint16_t      trace_offset;
} __attribute__((packed));

struct mrvl_cmd_get_debug_traces_rsp
{
	uint16_t module_id;
	uint16_t read_offset;
	uint16_t trace_size;
	uint8_t  more_data;
	uint8_t  rsvd;
	uint8_t	 trace_data[];
} __attribute__((packed));

/* Get DPA Decode Parameters (opcode E504h) */
struct mrvl_cmd_get_dpa_decode_parameters_rsp
{
	struct __attribute__((packed)) {
		uint64_t sam_cfg_reg;
		#define MRVL_SAM_HASH_BLOCK_COUNT 18
		uint64_t sam_hash[MRVL_SAM_HASH_BLOCK_COUNT];
		uint64_t sam_inverse_hash[MRVL_SAM_HASH_BLOCK_COUNT];
	} sam_cfg;
	#define MRVL_DSS_ADDR_MAP_VALUES 12
	uint32_t dss_addr_map[MRVL_DSS_ADDR_MAP_VALUES];
} __attribute__((packed));

/* Query Boot Configuration (opcode E600h) */
struct mrvl_cmd_bootcfg_query_req
{
	uint8_t config_type;
} __attribute__((packed));

struct mrvl_cmd_bootcfg_query_rsp
{
	uint32_t 	seq;
	uint32_t 	adv_test_mask;
	uint16_t 	ppr_mode;
	uint16_t 	ppr_flow;
	uint32_t	rank_sparing_mask;
} __attribute__((packed));

/* Enable PPR Boot Config (opcode E601h) */
struct mrvl_cmd_bootcfg_enable_ppr_req
{
	uint16_t	mode;
	uint16_t 	flow;
} __attribute__((packed));

/* Set Advance Test Boot Config (opcode E602h) */
struct mrvl_cmd_bootcfg_set_adv_tests_req
{
	uint32_t 	mask;
} __attribute__((packed));

/* Clear Boot Configuration (opcode E603h) */
struct mrvl_cmd_bootcfg_clear_req
{
	uint8_t 	config_type;
	uint8_t 	rsvd;
} __attribute__((packed));

/* Get PPR Status (opcode E604h) */
struct mrvl_cmd_get_ppr_status_rsp
{
	uint16_t 	mode;
	uint16_t 	status;
	uint16_t 	test_result;
	uint16_t 	num_records;
} __attribute__((packed));

/* Get Advance Test Status (opcode E605h) */
struct mrvl_cmd_get_adv_test_status_rsp
{
	uint16_t 	test_id;
	uint16_t 	state;
	uint16_t 	error_code;
} __attribute__((packed));

/* Read PPR Log (opcode E606h) */
struct mrvl_cmd_read_ppr_log_req
{
	uint16_t 	start_record_index;
} __attribute__((packed));

struct mrvl_cmd_read_ppr_log_rsp
{
	uint16_t 	num_records;
	uint8_t 	rsvd[6];
	uint64_t	records[];
} __attribute__((packed));

/* Read Advance Test Log (opcode E607h) */
struct mrvl_cmd_read_adv_test_log_rsp
{
	uint32_t	total_log_size;
	uint32_t	log_offset;
	uint16_t	more_log_data;
	uint16_t	log_size;
	uint8_t		log_data[];
} __attribute__((packed));

/* Set Rank Sparing Boot Config (opcode E608h) */
struct mrvl_cmd_bootcfg_set_rank_sparing_req
{
	uint32_t 	mask;
} __attribute__((packed));

/* Load Subcore Image (opcode F001h) */
struct mrvl_cmd_load_subcore_image_req
{
	uint64_t           	img_addr_offset;
	uint64_t           	img_info;
} __attribute__((packed));

struct mrvl_cmd_load_subcore_image_rsp
{
	uint16_t vendor_return_code;
	uint16_t rsvd;
}__attribute__((packed));

/* Reset Subcore (opcode F002h) */
struct mrvl_cmd_reset_subcore_req
{
	uint8_t		core_mask;
} __attribute__((packed));

struct mrvl_cmd_reset_subcore_rsp
{
	uint16_t vendor_return_code;
	uint16_t rsvd;
}__attribute__((packed));

/* Get Subcore Status (opcode F003h) */
struct mrvl_cmd_get_subcore_status_req
{
	uint8_t		core_mask;
} __attribute__((packed));

struct mrvl_cmd_get_subcore_status_rsp
{
	uint8_t		core_mask;
	uint8_t		core1_status;
	uint8_t		core2_status;
} __attribute__((packed));

#endif // _LIBCXLMI_MRVL_API_TYPES_H
