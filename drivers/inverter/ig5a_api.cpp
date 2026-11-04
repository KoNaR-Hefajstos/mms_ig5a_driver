#include <errno.h>
#include "ig5a.h"

int ig5a_set_frequency(const struct device *dev, float frequency)
{
    if (dev == nullptr || !device_is_ready(dev)) {
        return -ENODEV;
    }

    const auto *api =
        static_cast<const ig5a_driver_api *>(dev->api);

    if (api == nullptr || api->set_frequency == nullptr) {
        return -ENOTSUP;
    }

    return api->set_frequency(dev, frequency);
}

int ig5a_start(const struct device *dev, bool reverse)
{
    if (dev == nullptr || !device_is_ready(dev)) {
        return -ENODEV;
    }

    const auto *api =
        static_cast<const ig5a_driver_api *>(dev->api);

    if (api == nullptr || api->start == nullptr) {
        return -ENOTSUP;
    }

    return api->start(dev, reverse);
}

int ig5a_stop(const struct device *dev)
{
    if (dev == nullptr || !device_is_ready(dev)) {
        return -ENODEV;
    }

    const auto *api =
        static_cast<const ig5a_driver_api *>(dev->api);

    if (api == nullptr || api->stop == nullptr) {
        return -ENOTSUP;
    }

    return api->stop(dev);
}


int ig5a_unlock(const struct device *dev)
{
    if (dev == nullptr || !device_is_ready(dev)) {
        return -ENODEV;
    }

    const auto *api =
        static_cast<const ig5a_driver_api *>(dev->api);

    if (api == nullptr || api->unlock == nullptr) {
        return -ENOTSUP;
    }

    return api->unlock(dev);
}