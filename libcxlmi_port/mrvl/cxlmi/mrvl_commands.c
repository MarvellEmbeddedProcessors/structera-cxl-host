/*
* Copyright (c) 2026 Marvell. All rights reserved.
* Unless otherwise expressly stated, this source code is licensed
* pursuant to the Marvell Limited Use License Agreement (LULA):
* https://www.marvell.com/agreement.html
* SPDX-License-Identifier: LicenseRef-Proprietary-Marvell
* SPDX-License-Identifier: LGPL-2.1-or-later
*/

#include <stdlib.h>

#include <ccan/array_size/array_size.h>
#include <ccan/minmax/minmax.h>
#include <ccan/endian/endian.h>

#include <libcxlmi.h>
#include <libcxlmi_mrvl.h>

#include "cxlmi/private.h"
#include "mrvl_private.h"

CXLMI_EXPORT int mrvl_cmd_get_telemetry_groups_sublist(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_get_telemetry_groups_sublist_req *in,
				    struct mrvl_cmd_get_telemetry_groups_sublist_rsp *ret)
{
	int i, rc;
	ssize_t req_sz, rsp_sz_min, rsp_sz;
	struct mrvl_cmd_get_telemetry_groups_sublist_req *req_pl;
	struct mrvl_cmd_get_telemetry_groups_sublist_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), TELEMETRY, GET_GRPS_SUBLIST);
	req_pl = (struct mrvl_cmd_get_telemetry_groups_sublist_req *)req->payload;
	req_pl->start_idx = cpu_to_le16(in->start_idx);
	req_pl->max_num_entries = cpu_to_le16(in->max_num_entries);

	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl) + (req_pl->max_num_entries * sizeof(rsp_pl->group_entries[0]));

	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_telemetry_groups_sublist_rsp *)rsp->payload;
	ret->start_idx = le16_to_cpu(rsp_pl->start_idx);
	ret->num_entries_in_response = le16_to_cpu(rsp_pl->num_entries_in_response);
	ret->total_num_entries = le16_to_cpu(rsp_pl->total_num_entries);
	ret->sku = le16_to_cpu(rsp_pl->sku);

	for (i = 0; i < ret->num_entries_in_response; i++) {
		ret->group_entries[i].group_id = le16_to_cpu(rsp_pl->group_entries[i].group_id);
		ret->group_entries[i].group_version = le16_to_cpu(rsp_pl->group_entries[i].group_version);
		ret->group_entries[i].num_items = le32_to_cpu(rsp_pl->group_entries[i].num_items);
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_telemetry_group_subitems(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_get_telemetry_group_subitems_req *in,
				    struct mrvl_cmd_get_telemetry_group_subitems_rsp *ret)
{
	int i, rc;
	ssize_t req_sz, rsp_sz, rsp_sz_min;
	struct mrvl_cmd_get_telemetry_group_subitems_req *req_pl;
	struct mrvl_cmd_get_telemetry_group_subitems_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), TELEMETRY, GET_GRP_SUBITEMS);
	req_pl = (struct mrvl_cmd_get_telemetry_group_subitems_req *)req->payload;
	req_pl->group_id = cpu_to_le16(in->group_id);
	req_pl->start_id = cpu_to_le16(in->start_id);
	req_pl->max_items = cpu_to_le16(in->max_items);

	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl) + (in->max_items * sizeof(uint64_t));
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_telemetry_group_subitems_rsp *)rsp->payload;
	ret->start_id = le16_to_cpu(rsp_pl->start_id);
	ret->num_items = le16_to_cpu(rsp_pl->num_items);
	ret->sku = rsp_pl->sku;
	ret->timestamp = le64_to_cpu(rsp_pl->timestamp);

	for (i = 0; i < ret->num_items; i++) {
		ret->group_items[i] = le64_to_cpu(rsp_pl->group_items[i]);
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_enable_qos_intload_control(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_enable_qos_intload_control_req *in)
{
	int rc, i;
	ssize_t req_sz;
	struct mrvl_cmd_enable_qos_intload_control_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), QOS_CONTROL, ENABLE_QOS_INTLOAD);

	req_pl = (struct mrvl_cmd_enable_qos_intload_control_req *)req->payload;
	req_pl->config = in->config;
	req_pl->region = in->region;
	for (i = 0; i < ARRAY_SIZE(req_pl->override_value); i++)
	{
		req_pl->override_value[i] = in->override_value[i];
	}
	req_pl->n_value = cpu_to_le16(in->n_value);

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_set_qos_intload_control(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_set_qos_intload_control_req *in)
{
	int rc, i;
	ssize_t req_sz;
	struct mrvl_cmd_set_qos_intload_control_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), QOS_CONTROL, SET_QOS_INTLOAD);
	req_pl = (struct mrvl_cmd_set_qos_intload_control_req *)req->payload;
	req_pl->region = in->region;
	for (i = 0; i < ARRAY_SIZE(req_pl->threshold); i++)
	{
		req_pl->threshold[i] = cpu_to_le16(in->threshold[i]);
	}

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_qos_devload_control(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_get_qos_devload_control_req *in,
				    struct mrvl_cmd_get_qos_devload_control_rsp *ret)
{
	int i, rc;
	ssize_t req_sz, rsp_sz;
	struct mrvl_cmd_get_qos_devload_control_req *req_pl;
	struct mrvl_cmd_get_qos_devload_control_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), QOS_CONTROL, GET_QOS_DEVLOAD);
	req_pl = (struct mrvl_cmd_get_qos_devload_control_req *)req->payload;
	req_pl->region = in->region;

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_qos_devload_control_rsp *)rsp->payload;
	ret->total_drs_devload = le16_to_cpu(rsp_pl->total_drs_devload);
	ret->total_ndr_devload = le16_to_cpu(rsp_pl->total_ndr_devload);
	ret->avg_drs_devload = rsp_pl->avg_drs_devload;
	ret->avg_ndr_devload = rsp_pl->avg_ndr_devload;
	for (i = 0; i < ARRAY_SIZE(ret->threshold); i++)
	{
		ret->threshold[i] = le16_to_cpu(rsp_pl->threshold[i]);
	}
	ret->n_value = le16_to_cpu(rsp_pl->n_value);
	for (i = 0; i < ARRAY_SIZE(ret->override_value); i++)
	{
		ret->override_value[i] = rsp_pl->override_value[i];
	}
	ret->config = rsp_pl->config;

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_load_core_image(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_load_core_image_req *in,
				    struct mrvl_cmd_load_core_image_rsp *ret)
{
	int rc;
	ssize_t req_sz, rsp_sz;
	struct mrvl_cmd_load_core_image_req *req_pl;
	struct mrvl_cmd_load_core_image_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), CORE_MGMT, LOAD_CORE_IMAGE);
	req_pl = (struct mrvl_cmd_load_core_image_req *)req->payload;
	req_pl->img_addr_offset = cpu_to_le64(in->img_addr_offset);
	req_pl->img_info = cpu_to_le64(in->img_info);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_load_core_image_rsp *)rsp->payload;
	ret->vendor_return_code = le16_to_cpu(rsp_pl->vendor_return_code);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_reset_core(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_reset_core_rsp *ret)
{
	int rc;
	ssize_t rsp_sz;
	struct mrvl_cmd_reset_core_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, CORE_MGMT, RESET_CORE);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_reset_core_rsp *)rsp->payload;
	ret->vendor_return_code = le16_to_cpu(rsp_pl->vendor_return_code);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_core_status(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_core_status_rsp *ret)
{
	int i, rc;
	ssize_t rsp_sz;
	struct mrvl_cmd_get_core_status_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, CORE_MGMT, GET_CORE_STATUS);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_core_status_rsp *)rsp->payload;
	for (i = 0; i < ARRAY_SIZE(ret->core_status); i++) {
		ret->core_status[i] = rsp_pl->core_status[i];
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_core_custom_data(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_core_custom_data_rsp *ret,
				    size_t max_data_len)
{
	int rc;
	ssize_t rsp_sz, rsp_sz_min;
	struct mrvl_cmd_get_core_custom_data_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, CORE_MGMT, GET_CORE_CUSTOM_DATA);

	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl) + max_data_len;
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_core_custom_data_rsp *)rsp->payload;
	ret->custom_data_len = le32_to_cpu(rsp_pl->custom_data_len);

	if (ret->custom_data_len <= max_data_len) {
		memcpy(ret->custom_data, rsp_pl->custom_data, ret->custom_data_len);
	} else {
		/* invalid data length */
		rc = -1;
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_last_core_command_status(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_last_core_command_status_req *in,
				    struct mrvl_cmd_last_core_command_status_rsp *ret)
{
	int rc;
	ssize_t req_sz, rsp_sz;
	struct mrvl_cmd_last_core_command_status_req *req_pl;
	struct mrvl_cmd_last_core_command_status_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), CORE_MGMT, LAST_CORE_CMD_STATUS);
	req_pl = (struct mrvl_cmd_last_core_command_status_req *)req->payload;
	req_pl->opcode = cpu_to_le16(in->opcode);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_last_core_command_status_rsp *)rsp->payload;
	ret->status = rsp_pl->status;
	ret->percent_complete = rsp_pl->percent_complete;
	ret->opcode = le16_to_cpu(rsp_pl->opcode);
	ret->ret_val = le16_to_cpu(rsp_pl->ret_val);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_page_capabilities(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_page_capabilities_rsp *ret)
{
	int rc;
	ssize_t rsp_sz;
	struct mrvl_cmd_get_page_capabilities_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, PAGE, GET_CAPABILITIES);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_page_capabilities_rsp *)rsp->payload;
	ret->max_trims = le64_to_cpu(rsp_pl->max_trims);
	ret->max_trim_pages_per_range = le32_to_cpu(rsp_pl->max_trim_pages_per_range);
	ret->max_trim_page_ranges = le16_to_cpu(rsp_pl->max_trim_page_ranges);
	ret->trim_buffer_read_index = le32_to_cpu(rsp_pl->trim_buffer_read_index);
	ret->trim_buffer_write_index = le32_to_cpu(rsp_pl->trim_buffer_write_index);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_trim_page_ranges(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_page_ranges_list_req *in,
				    struct mrvl_cmd_page_ranges_list_rsp *ret)
{
	int i, rc;
	ssize_t req_sz, req_pl_sz, rsp_sz;
	struct mrvl_cmd_page_ranges_list_req *req_pl;
	struct mrvl_cmd_page_ranges_list_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_pl_sz = sizeof(*req_pl) + (in->num_ranges * sizeof(struct mrvl_page_range_list));
	req_sz = sizeof(*req) + req_pl_sz;
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, req_pl_sz, PAGE, TRIM_PAGE_RANGES);
	req_pl = (struct mrvl_cmd_page_ranges_list_req *)req->payload;
	req_pl->num_ranges = cpu_to_le16(in->num_ranges);
	for (i = 0; i < in->num_ranges; i++) {
		req_pl->page_range_list[i].page_addr = cpu_to_le64(in->page_range_list[i].page_addr);
		req_pl->page_range_list[i].opcode = cpu_to_le32(in->page_range_list[i].opcode);
		req_pl->page_range_list[i].num_pages = cpu_to_le32(in->page_range_list[i].num_pages);
	}

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_page_ranges_list_rsp *)rsp->payload;
	ret->trim_buffer_read_index = le32_to_cpu(rsp_pl->trim_buffer_read_index);
	ret->trim_buffer_write_index = le32_to_cpu(rsp_pl->trim_buffer_write_index);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_flush_page_ranges(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_page_ranges_list_req *in,
				    struct mrvl_cmd_page_ranges_list_rsp *ret)
{
	int i, rc;
	ssize_t req_sz, req_pl_sz, rsp_sz;
	struct mrvl_cmd_page_ranges_list_req *req_pl;
	struct mrvl_cmd_page_ranges_list_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_pl_sz = sizeof(*req_pl) + (in->num_ranges * sizeof(struct mrvl_page_range_list));
	req_sz = sizeof(*req) + req_pl_sz;
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, req_pl_sz, PAGE, FLUSH_PAGE_RANGES);
	req_pl = (struct mrvl_cmd_page_ranges_list_req *)req->payload;
	req_pl->num_ranges = cpu_to_le16(in->num_ranges);
	for (i = 0; i < in->num_ranges; i++) {
		req_pl->page_range_list[i].page_addr = cpu_to_le64(in->page_range_list[i].page_addr);
		req_pl->page_range_list[i].opcode = cpu_to_le32(in->page_range_list[i].opcode);
		req_pl->page_range_list[i].num_pages = cpu_to_le32(in->page_range_list[i].num_pages);
	}

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_page_ranges_list_rsp *)rsp->payload;
	ret->trim_buffer_read_index = le32_to_cpu(rsp_pl->trim_buffer_read_index);
	ret->trim_buffer_write_index = le32_to_cpu(rsp_pl->trim_buffer_write_index);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_compression_config(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_compression_config_rsp *ret)
{
	int i, rc;
	ssize_t rsp_sz;
	struct mrvl_cmd_get_compression_config_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, CDB, GET_COMPRESSION_CONFIG);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_compression_config_rsp *)rsp->payload;

	for (i = 0; i < ARRAY_SIZE(ret->cdb_config); i++) {
		ret->cdb_config[i].comp_effort = rsp_pl->cdb_config[i].comp_effort;
		ret->cdb_config[i].comp_ratio_threshold = rsp_pl->cdb_config[i].comp_ratio_threshold;
		ret->cdb_config[i].free_list_low_threshold = le32_to_cpu(rsp_pl->cdb_config[i].free_list_low_threshold);
		ret->cdb_config[i].free_list_high_threshold = le32_to_cpu(rsp_pl->cdb_config[i].free_list_high_threshold);
		ret->cdb_config[i].base_mdps_1 = rsp_pl->cdb_config[i].base_mdps_1;
		ret->cdb_config[i].effective_mdps_1 = rsp_pl->cdb_config[i].effective_mdps_1;
		ret->cdb_config[i].lru_cbusy_config = le16_to_cpu(rsp_pl->cdb_config[i].lru_cbusy_config);
	}
	ret->ipg_size = rsp_pl->ipg_size;
	ret->idc_size = le16_to_cpu(rsp_pl->idc_size);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_set_compression_config(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_set_compression_config_req *in)
{
	int rc;
	ssize_t req_sz;
	struct mrvl_cmd_set_compression_config_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), CDB, SET_COMPRESSION_CONFIG);

	req_pl = (struct mrvl_cmd_set_compression_config_req *)req->payload;
	req_pl->comp_effort = in->comp_effort;
	req_pl->comp_ratio_threshold = in->comp_ratio_threshold;
	req_pl->free_list_low_threshold = cpu_to_le32(in->free_list_low_threshold);
	req_pl->free_list_high_threshold = cpu_to_le32(in->free_list_high_threshold);
	req_pl->base_mdps_1 = in->base_mdps_1;
	req_pl->flags = in->flags;

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));
	return rc;
}

CXLMI_EXPORT int mrvl_cmd_dram_decode_address(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_dram_address_info *in,
				    struct mrvl_dram_address_info *ret)
{
	int rc;
	ssize_t req_sz, rsp_sz;
	struct mrvl_dram_address_info *req_pl;
	struct mrvl_dram_address_info *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), DRAM, DRAM_DECODE_ADDRESS);

	req_pl = (struct mrvl_dram_address_info *)req->payload;
	req_pl->is_pa = in->is_pa;

	if (in->is_pa) {
		req_pl->pa = cpu_to_le64(in->pa);
	} else {
		req_pl->dss_geometry.offset = cpu_to_le64(in->dss_geometry.offset);
		req_pl->dss_geometry.row = cpu_to_le32(in->dss_geometry.row);
		req_pl->dss_geometry.channel = cpu_to_le16(in->dss_geometry.channel);
		req_pl->dss_geometry.dimm = cpu_to_le16(in->dss_geometry.dimm);
		req_pl->dss_geometry.rank = cpu_to_le16(in->dss_geometry.rank);
		req_pl->dss_geometry.bank_group = cpu_to_le16(in->dss_geometry.bank_group);
		req_pl->dss_geometry.bank = cpu_to_le16(in->dss_geometry.bank);
		req_pl->dss_geometry.column = cpu_to_le16(in->dss_geometry.column);
	}

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_dram_address_info *)rsp->payload;
	ret->is_pa = rsp_pl->is_pa;

	if (ret->is_pa) {
		ret->pa = le64_to_cpu(rsp_pl->pa);
	} else {
		ret->dss_geometry.offset = le64_to_cpu(rsp_pl->dss_geometry.offset);
		ret->dss_geometry.row = le32_to_cpu(rsp_pl->dss_geometry.row);
		ret->dss_geometry.channel = le16_to_cpu(rsp_pl->dss_geometry.channel);
		ret->dss_geometry.dimm = le16_to_cpu(rsp_pl->dss_geometry.dimm);
		ret->dss_geometry.rank = le16_to_cpu(rsp_pl->dss_geometry.rank);
		ret->dss_geometry.bank_group = le16_to_cpu(rsp_pl->dss_geometry.bank_group);
		ret->dss_geometry.bank = le16_to_cpu(rsp_pl->dss_geometry.bank);
		ret->dss_geometry.column = le16_to_cpu(rsp_pl->dss_geometry.column);
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_dimm_spd_data(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_dimm_spd_data_req *in,
				    struct mrvl_cmd_get_dimm_spd_data_rsp *ret)
{
	int rc;
	ssize_t req_sz, rsp_sz, rsp_sz_min;
	struct mrvl_cmd_get_dimm_spd_data_req *req_pl;
	struct mrvl_cmd_get_dimm_spd_data_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), DRAM, GET_DIMM_SPD_DATA);

	req_pl = (struct mrvl_cmd_get_dimm_spd_data_req *)req->payload;
	req_pl->dimm_id = in->dimm_id;

	rsp_sz_min = sizeof(*rsp); // minimum size corresponds to no data
	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_dimm_spd_data_rsp *)rsp->payload;
	memcpy(ret->data, rsp_pl->data, DIMM_SPD_DATA_SIZE);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_dpa_derive(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_dpa_derive_req *in,
				    struct mrvl_cmd_dpa_derive_rsp *ret)
{
	int rc;
	ssize_t req_sz, rsp_sz;
	struct mrvl_cmd_dpa_derive_req *req_pl;
	struct mrvl_cmd_dpa_derive_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), DRAM, DPA_DERIVE_ADDRESS);
	req_pl = (struct mrvl_cmd_dpa_derive_req *)req->payload;
	req_pl->is_relative = in->is_relative;

	if (in->is_relative) {
		req_pl->region = in->region;
		req_pl->offset = cpu_to_le64(in->offset);
	} else {
		req_pl->hpa = cpu_to_le64(in->hpa);
	}

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_dpa_derive_rsp *)rsp->payload;
	ret->dpa = le64_to_cpu(rsp_pl->dpa);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_fw_components_version_info(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_fw_components_version_info_rsp *ret)
{
	int i, rc;
	ssize_t rsp_sz;
	struct mrvl_cmd_get_fw_components_version_info_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, DRAM, GET_COMPONENTS_VERSION_INFO);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_fw_components_version_info_rsp *)rsp->payload;
	for (i = 0; i < ARRAY_SIZE(ret->component_info); i++) {
		memcpy(ret->component_info[i].fw_version_string,
		       rsp_pl->component_info[i].fw_version_string,
		       sizeof(ret->component_info[i].fw_version_string));
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_version_info(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_version_info_req *in,
				    struct mrvl_cmd_get_version_info_rsp *ret,
					size_t max_log_size)
{
	int rc;
	ssize_t req_sz, rsp_sz, rsp_sz_min, log_size;
	struct mrvl_cmd_get_version_info_req *req_pl;
	struct mrvl_cmd_get_version_info_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), DRAM, GET_VERSION_INFO);
	req_pl = (struct mrvl_cmd_get_version_info_req *)req->payload;
	req_pl->offset = cpu_to_le16(in->offset);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl) + max_log_size;
	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_version_info_rsp *)rsp->payload;
	ret->total_log_size = le16_to_cpu(rsp_pl->total_log_size);
	ret->current_log_size = le16_to_cpu(rsp_pl->current_log_size);
	ret->current_offset = le16_to_cpu(rsp_pl->current_offset);
	ret->more_data = le16_to_cpu(rsp_pl->more_data);

	log_size = ret->current_log_size > max_log_size ? max_log_size : ret->current_log_size;
	memcpy(ret->data, rsp_pl->data, log_size);
	ret->current_log_size = log_size;

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_dtb_version_info(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_dtb_version_info_req *in,
				    struct mrvl_cmd_get_dtb_version_info_rsp *ret,
					size_t max_log_size)
{
	int rc;
	ssize_t req_sz, rsp_sz, rsp_sz_min, log_size;
	struct mrvl_cmd_get_dtb_version_info_req *req_pl;
	struct mrvl_cmd_get_dtb_version_info_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), DRAM, GET_DTB_VERSION_INFO);
	req_pl = (struct mrvl_cmd_get_dtb_version_info_req *)req->payload;
	req_pl->offset = cpu_to_le16(in->offset);
	req_pl->dtb_type = in->dtb_type;

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl) + max_log_size;
	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_dtb_version_info_rsp *)rsp->payload;
	ret->total_log_size = le32_to_cpu(rsp_pl->total_log_size);
	ret->current_log_size = le16_to_cpu(rsp_pl->current_log_size);
	ret->current_offset = le16_to_cpu(rsp_pl->current_offset);
	ret->more_data = le16_to_cpu(rsp_pl->more_data);

	log_size = ret->current_log_size > max_log_size ? max_log_size : ret->current_log_size;
	memcpy(ret->data, rsp_pl->data, log_size);
	ret->current_log_size = log_size;

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_set_log_level(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_set_log_level_req *in)
{
	int rc;
	ssize_t req_sz;
	struct mrvl_cmd_set_log_level_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), LOGGING, SET_LOG_LEVEL);
	req_pl = (struct mrvl_cmd_set_log_level_req *)req->payload;
	req_pl->module_id = in->module_id;
	req_pl->log_level = in->log_level;

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));
	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_component_logs(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_get_component_logs_req *in,
				    struct mrvl_cmd_get_component_logs_rsp *ret,
				    size_t max_log_size)
{
	int rc;
	ssize_t req_sz, rsp_sz, rsp_sz_min;
	struct mrvl_cmd_get_component_logs_req *req_pl;
	struct mrvl_cmd_get_component_logs_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), LOGGING, GET_COMPONENT_LOGS);

	req_pl = (struct mrvl_cmd_get_component_logs_req *)req->payload;
	req_pl->component_id = in->component_id;

	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl) + max_log_size;
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_component_logs_rsp *)rsp->payload;
	ret->log_size = le16_to_cpu(rsp_pl->log_size);

	if (ret->log_size <= max_log_size)
	{
		memcpy(ret->data, rsp_pl->data, ret->log_size);
	}
	else
	{
		rc = -1; // invalid log length
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_config_hotpage(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_config_hotpage_req *in)
{
	int rc;
	ssize_t req_sz;
	struct mrvl_cmd_config_hotpage_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), LOGGING, CONFIG_HOTPAGE);

	req_pl = (struct mrvl_cmd_config_hotpage_req *)req->payload;
	req_pl->iova_addr = cpu_to_le64(in->iova_addr);
	req_pl->iova_region_size = cpu_to_le32(in->iova_region_size);
	req_pl->region = in->region;
	req_pl->hotlist_size = cpu_to_le32(in->hotlist_size);

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_log_level(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_log_level_rsp *ret)
{
	int i, rc;
	ssize_t rsp_sz, rsp_sz_min;
	struct mrvl_cmd_get_log_level_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, LOGGING, GET_LOG_LEVEL);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl) - sizeof(rsp_pl->modules); // command length can be variable
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_log_level_rsp *)rsp->payload;
	ret->module_count = rsp_pl->module_count;
	for (i = 0; i < ret->module_count; i++)
	{
		ret->modules[i].module_id = rsp_pl->modules[i].module_id;
		ret->modules[i].log_level = rsp_pl->modules[i].log_level;
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_keep_alive_counters(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_keep_alive_counters_rsp *ret)
{
	int i, rc;
	ssize_t rsp_sz, rsp_sz_min;
	struct mrvl_cmd_get_keep_alive_counters_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, LOGGING, GET_KEEP_ALIVE);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl) - sizeof(rsp_pl->counters); // command length can be variable
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_keep_alive_counters_rsp *)rsp->payload;
	ret->num_counters = rsp_pl->num_counters;
	for (i = 0; i < ret->num_counters; i++)
	{
		ret->counters[i].counter_id = rsp_pl->counters[i].counter_id;
		ret->counters[i].counter_value = le64_to_cpu(rsp_pl->counters[i].counter_value);
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_inject_memory_error(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_inject_memory_error_req *in)
{
	int rc;
	ssize_t req_sz;
	struct mrvl_cmd_inject_memory_error_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), ERROR_INJECTION, INJECT_MEMORY_ERROR);

	req_pl = (struct mrvl_cmd_inject_memory_error_req *)req->payload;
	req_pl->start_memory_addr = cpu_to_le64(in->start_memory_addr);
	req_pl->end_memory_addr = cpu_to_le64(in->end_memory_addr);
	req_pl->error_type = in->error_type;
	req_pl->error_subtype = in->error_subtype;
	req_pl->error_bit_mask_position = in->error_bit_mask_position;
	req_pl->first_byte_number = in->first_byte_number;
	req_pl->ca_parity_error_cmd_type = in->ca_parity_error_cmd_type;
	req_pl->ecc_target = in->ecc_target;

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));
	return rc;
}

CXLMI_EXPORT int mrvl_cmd_inject_core_error(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_inject_core_error_req *in)
{
	int rc;
	ssize_t req_sz;
	struct mrvl_cmd_inject_core_error_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), ERROR_INJECTION, INJECT_CORE_ERROR);

	req_pl = (struct mrvl_cmd_inject_core_error_req *)req->payload;
	req_pl->error_type = cpu_to_le32(in->error_type);
	req_pl->core_id = in->core_id;

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));
	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_debug_config(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_debug_config_req *in,
				    struct mrvl_cmd_get_debug_config_rsp *ret)
{
	int rc;
	ssize_t req_sz, req_pl_sz, rsp_sz, rsp_sz_min;
	struct mrvl_cmd_get_debug_config_req *req_pl;
	struct mrvl_cmd_get_debug_config_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_pl_sz = sizeof(*req_pl) + in->payload_length;
	req_sz = sizeof(*req) + req_pl_sz;
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, req_pl_sz, DEBUG, GET_DEBUG_CONFIG);
	req_pl = (struct mrvl_cmd_get_debug_config_req *)req->payload;
	req_pl->config_id = cpu_to_le16(in->config_id);
	req_pl->payload_length = cpu_to_le16(in->payload_length);
	memcpy(req_pl->data, in->data, in->payload_length);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp_sz_min = sizeof(*rsp) + sizeof(rsp_pl->ltssm_state); // smallest size in union
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_debug_config_rsp *)rsp->payload;
	switch (in->config_id) {
		case 1: // ltssm data
			ret->ltssm_state = le32_to_cpu(rsp_pl->ltssm_state);
			break;
		case 3: // rutils data
			ret->rutils_data = le64_to_cpu(rsp_pl->rutils_data);	
			break;
		case 5: // dss performance counters
			ret->dss_perf_counter_config.perf_counter_config_reg = le64_to_cpu(rsp_pl->dss_perf_counter_config.perf_counter_config_reg);
			ret->dss_perf_counter_config.perf_counter_config_continue_reg = le64_to_cpu(rsp_pl->dss_perf_counter_config.perf_counter_config_continue_reg);
			ret->dss_perf_counter_config.read_hit_config_reg = le64_to_cpu(rsp_pl->dss_perf_counter_config.read_hit_config_reg);
			ret->dss_perf_counter_config.read_command_config_reg = le64_to_cpu(rsp_pl->dss_perf_counter_config.read_command_config_reg);
			ret->dss_perf_counter_config.write_command_config_reg = le64_to_cpu(rsp_pl->dss_perf_counter_config.write_command_config_reg);
			break;
		default:
			rc = -1; // unsupported option 
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_set_debug_config(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_set_debug_config_req *in)
{
	int rc;
	ssize_t req_sz, req_pl_sz;
	struct mrvl_cmd_set_debug_config_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_pl_sz = sizeof(*req_pl) + in->payload_length;
	req_sz = sizeof(*req) + req_pl_sz;
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, req_pl_sz, DEBUG, SET_DEBUG_CONFIG);

	req_pl = (struct mrvl_cmd_set_debug_config_req *)req->payload;
	req_pl->config_id = cpu_to_le16(in->config_id);
	req_pl->payload_length = cpu_to_le16(in->payload_length);
	memcpy(req_pl->data, in->data, in->payload_length);

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));
	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_debug_traces(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_debug_traces_req *in,
				    struct mrvl_cmd_get_debug_traces_rsp *ret,
				    size_t max_data_size)
{
	int rc;
	ssize_t req_sz, rsp_sz, rsp_sz_min;
	struct mrvl_cmd_get_debug_traces_req *req_pl;
	struct mrvl_cmd_get_debug_traces_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), DEBUG, GET_DEBUG_TRACES);

	req_pl = (struct mrvl_cmd_get_debug_traces_req *)req->payload;
	req_pl->module_id = cpu_to_le16(in->module_id);
	req_pl->trace_offset = cpu_to_le16(in->trace_offset);

	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl) + max_data_size;
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_debug_traces_rsp *)rsp->payload;
	ret->module_id = le16_to_cpu(rsp_pl->module_id);
	ret->read_offset = le16_to_cpu(rsp_pl->read_offset);
	ret->trace_size = le16_to_cpu(rsp_pl->trace_size);
	ret->more_data = rsp_pl->more_data;

	if (ret->trace_size <= max_data_size)
	{
		memcpy(ret->trace_data, rsp_pl->trace_data, ret->trace_size);
	}
	else
	{
		rc = -1; // invalid data length
	}

	return rc;
}

int mrvl_cmd_get_dpa_decode_parameters(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_dpa_decode_parameters_rsp *ret)
{
	int i, rc;
	ssize_t rsp_sz;
	struct mrvl_cmd_get_dpa_decode_parameters_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, DEBUG, GET_DPA_DECODE_PARAMS);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_dpa_decode_parameters_rsp *)rsp->payload;
	ret->sam_cfg.sam_cfg_reg = le64_to_cpu(rsp_pl->sam_cfg.sam_cfg_reg);
	for (i = 0; i < ARRAY_SIZE(ret->sam_cfg.sam_hash); i++) {
		ret->sam_cfg.sam_hash[i] = le64_to_cpu(rsp_pl->sam_cfg.sam_hash[i]);
	}
	for (i = 0; i < ARRAY_SIZE(ret->sam_cfg.sam_inverse_hash); i++) {
		ret->sam_cfg.sam_inverse_hash[i] = le64_to_cpu(rsp_pl->sam_cfg.sam_inverse_hash[i]);
	}
	for (i = 0; i < ARRAY_SIZE(ret->dss_addr_map); i++) {
		ret->dss_addr_map[i] = le32_to_cpu(rsp_pl->dss_addr_map[i]);
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_bootcfg_query(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
					struct mrvl_cmd_bootcfg_query_req *in,
				    struct mrvl_cmd_bootcfg_query_rsp *ret)
{
	int rc;
	ssize_t req_sz, rsp_sz;
	struct mrvl_cmd_bootcfg_query_req *req_pl;
	struct mrvl_cmd_bootcfg_query_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), ADV_TEST_PPR, BOOTCFG_QUERY);

	req_pl = (struct mrvl_cmd_bootcfg_query_req *)req->payload;
	req_pl->config_type = in->config_type;

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_bootcfg_query_rsp *)rsp->payload;
	ret->seq = le32_to_cpu(rsp_pl->seq);
	ret->adv_test_mask = le32_to_cpu(rsp_pl->adv_test_mask);
	ret->ppr_mode = le16_to_cpu(rsp_pl->ppr_mode);
	ret->ppr_flow = le16_to_cpu(rsp_pl->ppr_flow);
	ret->rank_sparing_mask = le32_to_cpu(rsp_pl->rank_sparing_mask);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_bootcfg_enable_ppr(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_bootcfg_enable_ppr_req *in)
{
	int rc;
	ssize_t req_sz;
	struct mrvl_cmd_bootcfg_enable_ppr_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), ADV_TEST_PPR, BOOTCFG_ENABLE_PPR);

	req_pl = (struct mrvl_cmd_bootcfg_enable_ppr_req *)req->payload;
	req_pl->mode = cpu_to_le16(in->mode);
	req_pl->flow = cpu_to_le16(in->flow);

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_bootcfg_set_adv_tests(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_bootcfg_set_adv_tests_req *in)
{
	int rc;
	ssize_t req_sz;
	struct mrvl_cmd_bootcfg_set_adv_tests_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), ADV_TEST_PPR, BOOTCFG_SET_ADV_TESTS);
	req_pl = (struct mrvl_cmd_bootcfg_set_adv_tests_req *)req->payload;
	req_pl->mask = cpu_to_le32(in->mask);

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_bootcfg_clear(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_bootcfg_clear_req *in)
{
	int rc;
	ssize_t req_sz;
	struct mrvl_cmd_bootcfg_clear_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), ADV_TEST_PPR, BOOTCFG_CLEAR);
	req_pl = (struct mrvl_cmd_bootcfg_clear_req *)req->payload;
	req_pl->config_type = in->config_type;

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_ppr_status(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_ppr_status_rsp *ret)
{
	int rc;
	ssize_t rsp_sz;
	struct mrvl_cmd_get_ppr_status_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, ADV_TEST_PPR, GET_PPR_STATUS);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_ppr_status_rsp *)rsp->payload;
	ret->mode = le16_to_cpu(rsp_pl->mode);
	ret->status = le16_to_cpu(rsp_pl->status);
	ret->test_result = le16_to_cpu(rsp_pl->test_result);
	ret->num_records = le16_to_cpu(rsp_pl->num_records);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_adv_test_status(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_adv_test_status_rsp *ret)
{
	int rc;
	ssize_t rsp_sz;
	struct mrvl_cmd_get_adv_test_status_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, ADV_TEST_PPR, GET_ADV_TEST_STATUS);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_adv_test_status_rsp *)rsp->payload;
	ret->test_id = le16_to_cpu(rsp_pl->test_id);
	ret->state = le16_to_cpu(rsp_pl->state);
	ret->error_code = le16_to_cpu(rsp_pl->error_code);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_read_ppr_log(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
					struct mrvl_cmd_read_ppr_log_req *in,
				    struct mrvl_cmd_read_ppr_log_rsp *ret,
					size_t max_records)
{
	int i, rc, num_records;
	ssize_t req_sz, rsp_sz, rsp_sz_min;
	struct mrvl_cmd_read_ppr_log_req *req_pl;
	struct mrvl_cmd_read_ppr_log_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), ADV_TEST_PPR, READ_PPR_LOG);
	req_pl = (struct mrvl_cmd_read_ppr_log_req *)req->payload;
	req_pl->start_record_index = cpu_to_le16(in->start_record_index);

	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl) + max_records * sizeof(rsp_pl->records[0]);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_read_ppr_log_rsp *)rsp->payload;
	ret->num_records = le16_to_cpu(rsp_pl->num_records);

	num_records = ret->num_records > max_records ? max_records : ret->num_records;
	for (i = 0; i < num_records; i++) {
		ret->records[i] = le64_to_cpu(rsp_pl->records[i]);
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_read_adv_test_log(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_read_adv_test_log_rsp *ret,
					size_t max_log_size)
{
	int rc;
	ssize_t rsp_sz, rsp_sz_min;
	struct mrvl_cmd_read_adv_test_log_rsp *rsp_pl;
	struct cxlmi_cci_msg req;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	arm_cci_request(ep, &req, 0, ADV_TEST_PPR, READ_ADV_TEST_LOG);

	rsp_sz_min = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl) + max_log_size;
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, &req, sizeof(req), rsp, rsp_sz, rsp_sz_min);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_read_adv_test_log_rsp *)rsp->payload;
	ret->total_log_size = le32_to_cpu(rsp_pl->total_log_size);
	ret->log_offset = le32_to_cpu(rsp_pl->log_offset);
	ret->more_log_data = le16_to_cpu(rsp_pl->more_log_data);
	ret->log_size = le16_to_cpu(rsp_pl->log_size);

	if (ret->log_size <= max_log_size)
	{
		memcpy(ret->log_data, rsp_pl->log_data, ret->log_size);
	} else {
		rc = -1; // invalid log length
	}

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_bootcfg_set_rank_sparing(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
                    struct mrvl_cmd_bootcfg_set_rank_sparing_req *in)
{
	int rc;
	ssize_t req_sz;
	struct mrvl_cmd_bootcfg_set_rank_sparing_req *req_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	struct cxlmi_cci_msg rsp;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), ADV_TEST_PPR, BOOTCFG_SET_RANK_SPARING);
	req_pl = (struct mrvl_cmd_bootcfg_set_rank_sparing_req *)req->payload;
	req_pl->mask = cpu_to_le32(in->mask);

	rc = send_cmd_cci(ep, ti, req, req_sz, &rsp, sizeof(rsp), sizeof(rsp));
	return rc;
}

CXLMI_EXPORT int mrvl_cmd_load_subcore_image(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_load_subcore_image_req *in,
				    struct mrvl_cmd_load_subcore_image_rsp *ret)
{
	int rc;
	ssize_t req_sz, rsp_sz;
	struct mrvl_cmd_load_subcore_image_req *req_pl;
	struct mrvl_cmd_load_subcore_image_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), SUBCORE, LOAD_SUBCORE_IMG);
	req_pl = (struct mrvl_cmd_load_subcore_image_req *)req->payload;
	req_pl->img_addr_offset = cpu_to_le64(in->img_addr_offset);
	req_pl->img_info = cpu_to_le64(in->img_info);

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_load_subcore_image_rsp *)rsp->payload;
	ret->vendor_return_code = le16_to_cpu(rsp_pl->vendor_return_code);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_reset_subcore(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_reset_subcore_req *in,
				    struct mrvl_cmd_reset_subcore_rsp *ret)
{
	int rc;
	ssize_t req_sz, rsp_sz;
	struct mrvl_cmd_reset_subcore_req *req_pl;
	struct mrvl_cmd_reset_subcore_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), SUBCORE, RESET_SUBCORE);
	req_pl = (struct mrvl_cmd_reset_subcore_req *)req->payload;
	req_pl->core_mask = in->core_mask;

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_reset_subcore_rsp *)rsp->payload;
	ret->vendor_return_code = le16_to_cpu(rsp_pl->vendor_return_code);

	return rc;
}

CXLMI_EXPORT int mrvl_cmd_get_subcore_status(struct cxlmi_endpoint *ep,
				    struct cxlmi_tunnel_info *ti,
				    struct mrvl_cmd_get_subcore_status_req *in,
				    struct mrvl_cmd_get_subcore_status_rsp *ret)
{
	int rc;
	ssize_t req_sz, rsp_sz;
	struct mrvl_cmd_get_subcore_status_req *req_pl;
	struct mrvl_cmd_get_subcore_status_rsp *rsp_pl;
	_cleanup_free_ struct cxlmi_cci_msg *req = NULL;
	_cleanup_free_ struct cxlmi_cci_msg *rsp = NULL;

	req_sz = sizeof(*req) + sizeof(*req_pl);
	req = calloc(1, req_sz);
	if (!req)
		return -1;

	arm_cci_request(ep, req, sizeof(*req_pl), SUBCORE, GET_SUBCORE_STATUS);
	req_pl = (struct mrvl_cmd_get_subcore_status_req *)req->payload;
	req_pl->core_mask = in->core_mask;

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
	if (rc)
		return rc;

	rsp_pl = (struct mrvl_cmd_get_subcore_status_rsp *)rsp->payload;
	ret->core_mask = rsp_pl->core_mask;
	ret->core1_status = rsp_pl->core1_status;
	ret->core2_status = rsp_pl->core2_status;

	return rc;
}
