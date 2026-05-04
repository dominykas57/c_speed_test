find_package(CURL REQUIRED)
add_executable(c_speed_test
    main.c
    network.c
    options.c
    hosts.c
    cJSON.c
    utils.c
    exec.c
)
target_include_directories(c_speed_test
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CURL_INCLUDE_DIRS}
)
target_link_libraries(c_speed_test PRIVATE ${CURL_LIBRARIES})
