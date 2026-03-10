/*
* Copyright (c) 2026 Marvell. All rights reserved.
* Unless otherwise expressly stated, this source code is licensed
* pursuant to the Marvell Limited Use License Agreement (LULA):
* https://www.marvell.com/agreement.html
* SPDX-License-Identifier: LicenseRef-Proprietary-Marvell
* SPDX-License-Identifier: LGPL-2.1-or-later
*/

#ifndef __LIBCXLMI_MRVL_H__
#define __LIBCXLMI_MRVL_H__

#include <libcxlmi.h>
#include "cxlmi/mrvl_api-types.h"

#ifdef __cplusplus
extern "C" {
#endif

int mrvl_cmd_get_telemetry_groups_sublist(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_get_telemetry_groups_sublist_req *in,
				    struct mrvl_cmd_get_telemetry_groups_sublist_rsp *ret);
int mrvl_cmd_get_telemetry_group_subitems(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_get_telemetry_group_subitems_req *in,
				    struct mrvl_cmd_get_telemetry_group_subitems_rsp *ret);

int mrvl_cmd_enable_qos_intload_control(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_enable_qos_intload_control_req *in);
int mrvl_cmd_set_qos_intload_control(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_set_qos_intload_control_req *in);
int mrvl_cmd_get_qos_devload_control(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_get_qos_devload_control_req *in,
				    struct mrvl_cmd_get_qos_devload_control_rsp *ret);

int mrvl_cmd_load_core_image(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_load_core_image_req *in,
				    struct mrvl_cmd_load_core_image_rsp *ret);
int mrvl_cmd_reset_core(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_reset_core_rsp *ret);
int mrvl_cmd_get_core_status(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_core_status_rsp *ret);
int mrvl_cmd_get_core_custom_data(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_core_custom_data_rsp *ret,
				    size_t max_data_len);
int mrvl_cmd_get_last_core_command_status(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_last_core_command_status_req *in,
				    struct mrvl_cmd_last_core_command_status_rsp *ret);

int mrvl_cmd_get_page_capabilities(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_page_capabilities_rsp *ret);
int mrvl_cmd_trim_page_ranges(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_page_ranges_list_req *in,
				    struct mrvl_cmd_page_ranges_list_rsp *ret);
int mrvl_cmd_flush_page_ranges(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_page_ranges_list_req *in,
				    struct mrvl_cmd_page_ranges_list_rsp *ret);

int mrvl_cmd_get_compression_config(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_compression_config_rsp *ret);
int mrvl_cmd_set_compression_config(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_set_compression_config_req *in);

int mrvl_cmd_dram_decode_address(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_dram_address_info *in,
				    struct mrvl_dram_address_info *ret);
int mrvl_cmd_get_dimm_spd_data(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_dimm_spd_data_req *in,
				    struct mrvl_cmd_get_dimm_spd_data_rsp *ret);
int mrvl_cmd_dpa_derive(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_dpa_derive_req *in,
				    struct mrvl_cmd_dpa_derive_rsp *ret);
int mrvl_cmd_get_fw_components_version_info(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_fw_components_version_info_rsp *ret);
int mrvl_cmd_get_version_info(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_version_info_req *in,
				    struct mrvl_cmd_get_version_info_rsp *ret,
					size_t max_log_size);
int mrvl_cmd_get_dtb_version_info(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_dtb_version_info_req *in,
				    struct mrvl_cmd_get_dtb_version_info_rsp *ret,
					size_t max_log_size);

int mrvl_cmd_set_log_level(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_set_log_level_req *in);
int mrvl_cmd_get_component_logs(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_get_component_logs_req *in,
				    struct mrvl_cmd_get_component_logs_rsp *ret,
				    size_t max_log_size);
int mrvl_cmd_config_hotpage(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_config_hotpage_req *in);
int mrvl_cmd_get_log_level(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_log_level_rsp *ret);
int mrvl_cmd_get_keep_alive_counters(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_keep_alive_counters_rsp *ret);

int mrvl_cmd_inject_memory_error(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_inject_memory_error_req *in);
int mrvl_cmd_inject_core_error(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_inject_core_error_req *in);

int mrvl_cmd_get_debug_config(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_debug_config_req *in,
				    struct mrvl_cmd_get_debug_config_rsp *ret);
int mrvl_cmd_set_debug_config(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_set_debug_config_req *in);
int mrvl_cmd_get_debug_traces(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_debug_traces_req *in,
				    struct mrvl_cmd_get_debug_traces_rsp *ret,
				    size_t max_data_size);
int mrvl_cmd_get_dpa_decode_parameters(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_dpa_decode_parameters_rsp *ret);

int mrvl_cmd_bootcfg_query(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_bootcfg_query_req *in,
				    struct mrvl_cmd_bootcfg_query_rsp *ret);
int mrvl_cmd_bootcfg_enable_ppr(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_bootcfg_enable_ppr_req *in);
int mrvl_cmd_bootcfg_set_adv_tests(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_bootcfg_set_adv_tests_req *in);
int mrvl_cmd_bootcfg_clear(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_bootcfg_clear_req *in);
int mrvl_cmd_get_ppr_status(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_ppr_status_rsp *ret);
int mrvl_cmd_get_adv_test_status(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_adv_test_status_rsp *ret);
int mrvl_cmd_read_ppr_log(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
					struct mrvl_cmd_read_ppr_log_req *in,
				    struct mrvl_cmd_read_ppr_log_rsp *ret,
					size_t max_records);
int mrvl_cmd_read_adv_test_log(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_read_adv_test_log_rsp *ret,
					size_t max_log_size);
int mrvl_cmd_bootcfg_set_rank_sparing(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_bootcfg_set_rank_sparing_req *in);

int mrvl_cmd_load_subcore_image(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_load_subcore_image_req *in,
				    struct mrvl_cmd_load_subcore_image_rsp *ret);
int mrvl_cmd_reset_subcore(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_reset_subcore_req *in,
				    struct mrvl_cmd_reset_subcore_rsp *ret);
int mrvl_cmd_get_subcore_status(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_subcore_status_req *in,
				    struct mrvl_cmd_get_subcore_status_rsp *ret);

#ifdef __cplusplus
}
#endif
#endif // __LIBCXLMI_MRVL_H__
