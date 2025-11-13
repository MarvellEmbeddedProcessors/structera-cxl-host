/* SPDX-License-Identifier: LGPL-2.1-or-later
*
* Marvell extensions for libcxlmi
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

#ifdef __cplusplus
}
#endif
#endif // __LIBCXLMI_MRVL_H__
