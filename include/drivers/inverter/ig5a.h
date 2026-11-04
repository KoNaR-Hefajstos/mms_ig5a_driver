#ifndef ZEPHYR_DRIVERS_IG5A_H
#define ZEPHYR_DRIVERS_IG5A_H

#include <zephyr/device.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

struct ig5a_driver_api {
    int (*set_frequency)(const struct device *dev, float frequency);
    int (*start)(const struct device *dev, bool reverse);
    int (*stop)(const struct device *dev);
    int (*lock)(const struct device *dev);
    int (*unlock)(const struct device *dev);
    int (*is_locked)(const struct device *dev, bool *locked);
    int (*is_running)(const struct device *dev, bool *running);
};

int ig5a_set_frequency(const struct device *dev, float frequency);
int ig5a_start(const struct device *dev, bool reverse);
int ig5a_stop(const struct device *dev);
int ig5a_lock(const struct device *dev);
int ig5a_unlock(const struct device *dev);
int ig5a_is_locked(const struct device *dev, bool *locked);
int ig5a_is_running(const struct device *dev, bool *running);

#ifdef __cplusplus
}
#endif

#endif