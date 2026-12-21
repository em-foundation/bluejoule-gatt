#ifndef _USER_CALLBACK_CONFIG_H_
#define _USER_CALLBACK_CONFIG_H_

#include "app_callback.h"
#include "app_default_handlers.h"
#include "app_entry_point.h"
#include "app_prf_types.h"

void bj_init(void);
void bj_start(void);
void bj_connected(uint8_t conidx, const struct gapc_connection_req_ind *param);
void bj_disconnected(const struct gapc_disconnect_ind *param);
void bj_adv_complete(uint8_t status);
void bj_profile_message(ke_msg_id_t msgid, const void *param,
                        ke_task_id_t dest_id, ke_task_id_t src_id);

static const struct app_callbacks user_app_callbacks = {
    .app_on_connection = bj_connected,
    .app_on_disconnect = bj_disconnected,
    .app_on_set_dev_config_complete = default_app_on_set_dev_config_complete,
    .app_on_adv_undirect_complete = bj_adv_complete,
    .app_on_db_init_complete = default_app_on_db_init_complete,
    .app_on_get_dev_name = default_app_on_get_dev_name,
    .app_on_get_dev_appearance = default_app_on_get_dev_appearance,
    .app_on_get_dev_slv_pref_params = default_app_on_get_dev_slv_pref_params,
    .app_on_set_dev_info = default_app_on_set_dev_info,
    .app_on_update_params_request = default_app_update_params_request,
};

#define app_process_catch_rest_cb bj_profile_message

static const struct arch_main_loop_callbacks user_app_main_loop_callbacks = {
    .app_on_init = bj_init,
};

static const struct default_app_operations user_default_app_operations = {
    .default_operation_adv = bj_start,
};

static const struct prf_func_callbacks user_prf_funcs[] = {
    {TASK_ID_INVALID, NULL, NULL},
};

#endif

