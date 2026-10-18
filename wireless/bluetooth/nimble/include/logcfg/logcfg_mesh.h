/****************************************************************************
 * apps/wireless/bluetooth/nimble/include/logcfg/logcfg_mesh.h
 *
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.  The
 * ASF licenses this file to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance with the
 * License.  You may obtain a copy of the License at
 *
 *   http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.  See the
 * License for the specific language governing permissions and limitations
 * under the License.
 *
 ****************************************************************************/

/* Log macros of NimBLE's mesh modules (syscfg.logs in
 * nimble/host/mesh/syscfg.yml), routed like the host's.
 */

#ifndef __APPS_WIRELESS_BLUETOOTH_NIMBLE_INCLUDE_LOGCFG_LOGCFG_MESH_H
#define __APPS_WIRELESS_BLUETOOTH_NIMBLE_INCLUDE_LOGCFG_LOGCFG_MESH_H

#define BLE_MESH_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_ACCESS_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_ACCESS_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_ACCESS_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_ACCESS_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_ACCESS_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_ACCESS_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_ADV_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_ADV_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_ADV_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_ADV_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_ADV_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_ADV_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_BEACON_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_BEACON_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_BEACON_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_BEACON_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_BEACON_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_BEACON_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_CRYPTO_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_CRYPTO_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_CRYPTO_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_CRYPTO_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_CRYPTO_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_CRYPTO_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_FRIEND_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_FRIEND_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_FRIEND_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_FRIEND_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_FRIEND_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_FRIEND_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_LOW_POWER_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_LOW_POWER_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_LOW_POWER_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_LOW_POWER_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_LOW_POWER_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_LOW_POWER_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_MODEL_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_MODEL_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_MODEL_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_MODEL_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_MODEL_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_MODEL_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_NET_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_NET_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_NET_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_NET_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_NET_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_NET_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_PROV_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_PROV_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_PROV_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_PROV_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_PROV_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_PROV_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_PROXY_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_PROXY_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_PROXY_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_PROXY_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_PROXY_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_PROXY_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_SETTINGS_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_SETTINGS_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_SETTINGS_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_SETTINGS_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_SETTINGS_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_SETTINGS_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_RPL_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_RPL_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_RPL_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_RPL_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_RPL_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_RPL_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_TRANS_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_TRANS_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_TRANS_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_TRANS_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_TRANS_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_TRANS_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_NET_KEYS_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_NET_KEYS_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_NET_KEYS_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_NET_KEYS_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_NET_KEYS_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_NET_KEYS_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_PROV_DEVICE_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_PROV_DEVICE_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_PROV_DEVICE_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_PROV_DEVICE_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_PROV_DEVICE_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_PROV_DEVICE_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_PROVISIONER_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_PROVISIONER_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_PROVISIONER_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_PROVISIONER_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_PROVISIONER_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_PROVISIONER_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#define BLE_MESH_HEARTBEAT_LOG_DEBUG(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_HEARTBEAT_LOG_INFO(msg, ...) nimble_info(msg, ##__VA_ARGS__)
#define BLE_MESH_HEARTBEAT_LOG_WARN(msg, ...) nimble_warn(msg, ##__VA_ARGS__)
#define BLE_MESH_HEARTBEAT_LOG_ERROR(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_HEARTBEAT_LOG_CRITICAL(msg, ...) nimble_err(msg, ##__VA_ARGS__)
#define BLE_MESH_HEARTBEAT_LOG_DISABLED(msg, ...) nimble_err(msg, ##__VA_ARGS__)

#endif /* __APPS_WIRELESS_BLUETOOTH_NIMBLE_INCLUDE_LOGCFG_LOGCFG_MESH_H */
