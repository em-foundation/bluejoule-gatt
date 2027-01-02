#include "app.h"
#include "app_customs.h"
#include "app_easy_timer.h"
#include "attm_db_128.h"
#include "custs1_task.h"
#include "rf_531.h"
#include "user_callback_config.h"
#include "bluejoule_uuid.h"

enum {
    BJ_SERVICE,
    BJ_STATUS_DECL,
    BJ_STATUS,
    BJ_COMMAND_DECL,
    BJ_COMMAND,
    BJ_ATTRIBUTE_COUNT,
};

static const uint16_t primary_service = ATT_DECL_PRIMARY_SERVICE;
static const uint16_t characteristic = ATT_DECL_CHARACTERISTIC;
static const uint8_t service_uuid[ATT_UUID_128_LEN] = BJ_UUID("\x00");
static const uint8_t status_uuid[ATT_UUID_128_LEN] = BJ_UUID("\x01");
static const uint8_t command_uuid[ATT_UUID_128_LEN] = BJ_UUID("\x02");

const uint8_t custs1_services[] = {BJ_SERVICE, BJ_ATTRIBUTE_COUNT};
const uint8_t custs1_services_size = 1;
const uint16_t custs1_att_max_nb = BJ_ATTRIBUTE_COUNT;

const struct attm_desc_128 custs1_att_db[BJ_ATTRIBUTE_COUNT] = {
    [BJ_SERVICE] = {
        (const uint8_t *)&primary_service, ATT_UUID_128_LEN, PERM(RD, ENABLE),
        ATT_UUID_128_LEN, ATT_UUID_128_LEN, (uint8_t *)service_uuid,
    },
    [BJ_STATUS_DECL] = {
        (const uint8_t *)&characteristic, ATT_UUID_16_LEN, PERM(RD, ENABLE),
        0, 0, NULL,
    },
    [BJ_STATUS] = {
        status_uuid, ATT_UUID_128_LEN, PERM(RD, ENABLE),
        PERM(RI, ENABLE) | 1, 0, NULL,
    },
    [BJ_COMMAND_DECL] = {
        (const uint8_t *)&characteristic, ATT_UUID_16_LEN, PERM(RD, ENABLE),
        0, 0, NULL,
    },
    [BJ_COMMAND] = {
        command_uuid, ATT_UUID_128_LEN,
        PERM(WR, ENABLE) | PERM(WRITE_REQ, ENABLE) | PERM(WRITE_COMMAND, ENABLE),
        1, 0, NULL,
    },
};

const struct cust_prf_func_callbacks cust_prf_funcs[] = {
    {TASK_ID_CUSTS1, custs1_att_db, BJ_ATTRIBUTE_COUNT,
     app_custs1_create_db, NULL, NULL, NULL},
    {TASK_ID_INVALID, NULL, 0, NULL, NULL, NULL, NULL},
};

static uint8_t status_value __SECTION_ZERO("retention_mem_area0");
static bool advertising __SECTION_ZERO("retention_mem_area0");
static bool connected __SECTION_ZERO("retention_mem_area0");
static timer_hnd advertise_timer __SECTION_ZERO("retention_mem_area0");

void bj_init(void)
{
    status_value = 0x80;
    advertising = false;
    connected = false;
    advertise_timer = EASY_TIMER_INVALID_TIMER;
    default_app_on_init();
}

void bj_start(void)
{
    if (!connected && !advertising && advertise_timer == EASY_TIMER_INVALID_TIMER) {
        rf_pa_pwr_set(RF_TX_PWR_LVL_0d0);
        app_easy_gap_undirected_advertise_start();
        advertising = true;
    }
}

static void advertising_ready(void)
{
    advertise_timer = EASY_TIMER_INVALID_TIMER;
    bj_start();
}

void bj_adv_complete(uint8_t status)
{
    advertising = false;
    if (status != GAP_ERR_NO_ERROR && !connected &&
        advertise_timer == EASY_TIMER_INVALID_TIMER) {
        advertise_timer = app_easy_timer(MS_TO_TIMERUNITS(1000), advertising_ready);
    }
}

void bj_connected(uint8_t conidx, const struct gapc_connection_req_ind *param)
{
    advertising = false;
    connected = app_env[conidx].conidx != GAP_INVALID_CONIDX;
    if (connected) {
        if (advertise_timer != EASY_TIMER_INVALID_TIMER) {
            app_easy_timer_cancel(advertise_timer);
        }
        // Pace from the start of the connection, including the GATT transaction.
        advertise_timer = app_easy_timer(MS_TO_TIMERUNITS(1000), advertising_ready);
        default_app_on_connection(conidx, param);
    } else {
        bj_start();
    }
}

void bj_disconnected(const struct gapc_disconnect_ind *param)
{
    (void)param;
    connected = false;
    advertising = false;
    bj_start();
}

void bj_profile_message(ke_msg_id_t msgid, const void *param,
                        ke_task_id_t dest_id, ke_task_id_t src_id)
{
    switch (msgid) {
    case CUSTS1_VAL_WRITE_IND: {
        const struct custs1_val_write_ind *write = param;

        if (write->handle == BJ_COMMAND && write->length == 1) {
            status_value = write->value[0] | 0x80;
        }
        break;
    }
    case CUSTS1_VALUE_REQ_IND: {
        const struct custs1_value_req_ind *read = param;
        bool is_status = read->att_idx == BJ_STATUS;
        struct custs1_value_req_rsp *rsp = KE_MSG_ALLOC_DYN(
            CUSTS1_VALUE_REQ_RSP, src_id, dest_id, custs1_value_req_rsp, 1);

        rsp->conidx = app_env[read->conidx].conidx;
        rsp->att_idx = read->att_idx;
        rsp->status = is_status ? ATT_ERR_NO_ERROR : ATT_ERR_APP_ERROR;
        rsp->length = is_status ? 1 : 0;
        rsp->value[0] = status_value;
        KE_MSG_SEND(rsp);
        break;
    }
    case CUSTS1_ATT_INFO_REQ: {
        const struct custs1_att_info_req *request = param;
        struct custs1_att_info_rsp *rsp = KE_MSG_ALLOC(
            CUSTS1_ATT_INFO_RSP, src_id, dest_id, custs1_att_info_rsp);

        rsp->conidx = app_env[request->conidx].conidx;
        rsp->att_idx = request->att_idx;
        rsp->status = ATT_ERR_WRITE_NOT_PERMITTED;
        rsp->length = 0;
        KE_MSG_SEND(rsp);
        break;
    }
    default:
        break;
    }
}

