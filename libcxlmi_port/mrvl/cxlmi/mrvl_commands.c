/* SPDX-License-Identifier: LGPL-2.1-or-later
*
* Marvell extensions for libcxlmi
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
	ssize_t req_sz, rsp_sz;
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

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl);
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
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
	ssize_t req_sz, rsp_sz;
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

	rsp_sz = sizeof(*rsp) + sizeof(*rsp_pl) + (in->max_items * sizeof(uint64_t));
	rsp = calloc(1, rsp_sz);
	if (!rsp)
		return -1;

	rc = send_cmd_cci(ep, ti, req, req_sz, rsp, rsp_sz, rsp_sz);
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