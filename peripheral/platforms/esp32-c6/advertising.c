#include <zephyr/bluetooth/bluetooth.h>

int __real_bt_le_adv_start(const struct bt_le_adv_param *param,
                          const struct bt_data *ad, size_t ad_len,
                          const struct bt_data *sd, size_t sd_len);

int __wrap_bt_le_adv_start(const struct bt_le_adv_param *param,
                          const struct bt_data *ad, size_t ad_len,
                          const struct bt_data *sd, size_t sd_len)
{
    struct bt_le_adv_param fixed_param = *param;

    /* Request 30 ms for both bounds. The controller still adds its BLE delay. */
    fixed_param.interval_min = BT_GAP_ADV_FAST_INT_MIN_1;
    fixed_param.interval_max = BT_GAP_ADV_FAST_INT_MIN_1;

    return __real_bt_le_adv_start(&fixed_param, ad, ad_len, sd, sd_len);
}
