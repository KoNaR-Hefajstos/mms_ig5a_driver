#define DT_DRV_COMPAT ls_ig5a

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/init.h>
#include <errno.h>

#include "iG5A.h"
#include "ig5a.h"

struct ig5a_config {
    const struct device *uart;
    uint8_t slave_address;
};

struct ig5a_data {
    iG5A protocol;
};


static int ig5a_init_driver(const struct device *dev)
{
    const auto *config =
        static_cast<const ig5a_config *>(dev->config);

    auto *data = static_cast<ig5a_data *>(dev->data);

    if (!device_is_ready(config->uart)) {
        return -ENODEV;
    }

    iG5A_init(&data->protocol, config->slave_address);

    return 0;
}

static int ig5a_set_frequency_impl(
    const struct device *dev,
    float frequency)
{
    const auto *config =
        static_cast<const ig5a_config *>(dev->config);

    auto *data = static_cast<ig5a_data *>(dev->data);

    return set_frequency(config->uart, &data->protocol, frequency)
        ? 0 : -EIO;
}

static int ig5a_start_impl(
    const struct device *dev,
    bool reverse)
{
    const auto *config =
        static_cast<const ig5a_config *>(dev->config);

    auto *data = static_cast<ig5a_data *>(dev->data);

    return start(config->uart, &data->protocol, reverse)
        ? 0 : -EIO;
}

static int ig5a_stop_impl(const struct device *dev)
{
    const auto *config =
        static_cast<const ig5a_config *>(dev->config);

    auto *data = static_cast<ig5a_data *>(dev->data);

    return stop(config->uart, &data->protocol)
        ? 0 : -EIO;
}

static int ig5a_unlock_impl(const struct device *dev)
{
    const auto *config =
        static_cast<const ig5a_config *>(dev->config);
    auto *data =
        static_cast<ig5a_data *>(dev->data);

    return unlock(config->uart, &data->protocol) ? 0 : -EIO;
}




static const ig5a_driver_api ig5a_api = {
    .set_frequency = ig5a_set_frequency_impl,
    .start = ig5a_start_impl,
    .stop = ig5a_stop_impl,
    // Uzupełnij pozostałe metody:
    // .lock = ig5a_lock_impl,
    .unlock = ig5a_unlock_impl,
    // .is_locked = ig5a_is_locked_impl,
    // .is_running = ig5a_is_running_impl,
};

#define IG5A_DEFINE(inst)                                             \
    static ig5a_data ig5a_data_##inst;                               \
    static const ig5a_config ig5a_config_##inst = {                  \
        DEVICE_DT_GET(DT_INST_PHANDLE(inst, uart)),                  \
        DT_INST_PROP(inst, slave_address),                            \
    };                                                               \
    DEVICE_DT_INST_DEFINE(                                            \
        inst,                                                        \
        ig5a_init_driver,                                             \
        nullptr,                                                      \
        &ig5a_data_##inst,                                            \
        &ig5a_config_##inst,                                          \
        POST_KERNEL,                                                  \
        CONFIG_IG5A_INIT_PRIORITY,                           \
        &ig5a_api);

DT_INST_FOREACH_STATUS_OKAY(IG5A_DEFINE)