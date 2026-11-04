zephyr_library()

#zephyr_library_sources(
    #ig5a_driver.cpp
    #ig5a_api.cpp
    #iG5A.cpp
#)

zephyr_library_include_directories(
    .
    ${CMAKE_CURRENT_SOURCE_DIR}/../../include/drivers/inverter
)

zephyr_library_sources_ifdef(CONFIG_IG5A
    ig5a_api.cpp
    iG5A.cpp
    ig5a_driver.cpp
)