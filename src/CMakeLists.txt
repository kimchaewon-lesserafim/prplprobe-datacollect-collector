find_package(Protobuf CONFIG)
if (NOT Protobuf_FOUND)
  find_package(Protobuf REQUIRED)
endif()

set(SOURCES
    boot.cc
    )

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SOURCES})

# For test target we need to link boot-module objects extect main function because it would be run.
# To avoid that undesired behaviour, we create an object lib (boot_obj) which is linked with both boot-module and test_boot-module executables.
# boot-module will add main.cc in addition to SOURCES files to add main function.
add_library(boot_obj OBJECT ${SOURCES})
target_include_directories(boot_obj PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../include)
target_link_libraries(boot_obj PUBLIC protobuf::libprotobuf sahtrace prplprobe)
