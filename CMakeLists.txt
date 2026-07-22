# Define generated files directory - used by both ESP-IDF and standalone builds
set(GENERATED_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/generated/include")
set(GENERATED_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/generated/src")

# Common source files across all builds
set(TESLABLE_SRCS
    "src/client.cpp"
    "src/crypto_context.cpp"
    "src/errors.cpp"
    "src/message_builders.cpp"
    "src/message_processor.cpp"
    "src/peer.cpp"
    "src/tb_logging.cpp"
    "src/tb_utils.cpp"
    "src/vehicle.cpp"
    "src/vin_utils.cpp"
    "src/logging_bridge.cpp"
)

# Protobuf generated source files
set(TESLABLE_PROTO_SRCS
    "${GENERATED_SRC_DIR}/car_server.pb.c"
    "${GENERATED_SRC_DIR}/common.pb.c"
    "${GENERATED_SRC_DIR}/errors.pb.c"
    "${GENERATED_SRC_DIR}/google/protobuf/timestamp.pb.c"
    "${GENERATED_SRC_DIR}/keys.pb.c"
    "${GENERATED_SRC_DIR}/managed_charging.pb.c"
    "${GENERATED_SRC_DIR}/signatures.pb.c"
    "${GENERATED_SRC_DIR}/universal_message.pb.c"
    "${GENERATED_SRC_DIR}/vcsec.pb.c"
    "${GENERATED_SRC_DIR}/vehicle.pb.c"
)

# Public headers
set(TESLABLE_PUBLIC_HEADERS
    include/client.h
    include/adapters.h
    include/errors.h
    include/message_processor.h
    include/peer.h
    include/tb_logging.h
    include/tb_utils.h
    include/vehicle.h
    include/vin_utils.h
)

# Detect if we're being used as an ESP-IDF component
# ESP-IDF sets IDF_PATH and includes component.cmake before processing CMakeLists.txt
if(DEFINED ENV{IDF_PATH} AND COMMAND idf_component_register)
    # ============================================================================
    # ESP-IDF Component Mode
    # ============================================================================
    # Register using ONLY paths relative to the component root. PlatformIO's
    # ESP-IDF managed-component integration silently drops INCLUDE_DIRS/SRCS that
    # are absolute or derived from ${CMAKE_CURRENT_SOURCE_DIR}/FetchContent (that
    # is why "include" resolved but "${GENERATED_INCLUDE_DIR}" did not, breaking
    # the build with "car_server.pb.h: No such file or directory"). nanopb is
    # vendored under third_party/nanopb so no external fetch is needed.
    idf_component_register(
        SRCS
            "src/client.cpp"
            "src/crypto_context.cpp"
            "src/errors.cpp"
            "src/message_builders.cpp"
            "src/message_processor.cpp"
            "src/peer.cpp"
            "src/tb_logging.cpp"
            "src/tb_utils.cpp"
            "src/vehicle.cpp"
            "src/vin_utils.cpp"
            "src/logging_bridge.cpp"
            "generated/src/car_server.pb.c"
            "generated/src/common.pb.c"
            "generated/src/errors.pb.c"
            "generated/src/google/protobuf/timestamp.pb.c"
            "generated/src/keys.pb.c"
            "generated/src/managed_charging.pb.c"
            "generated/src/signatures.pb.c"
            "generated/src/universal_message.pb.c"
            "generated/src/vcsec.pb.c"
            "generated/src/vehicle.pb.c"
            "third_party/nanopb/pb_common.c"
            "third_party/nanopb/pb_encode.c"
            "third_party/nanopb/pb_decode.c"
        INCLUDE_DIRS
            "include"
            "generated/include"
            "third_party/nanopb"
        REQUIRES
            mbedtls
    )

else()
    # ============================================================================
    # Standalone CMake Build Mode
    # ============================================================================
    
    cmake_minimum_required(VERSION 3.22)

    include(FetchContent)
    file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" TESLABLE_VERSION)
    string(STRIP "${TESLABLE_VERSION}" TESLABLE_VERSION)
    project(TeslaBLE
            VERSION ${TESLABLE_VERSION}
            DESCRIPTION "CPP Tesla BLE Library"
            LANGUAGES CXX C
    )
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
    set(CMAKE_CXX_STANDARD 23)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_CXX_EXTENSIONS OFF)
    
    # Enable strict standard compliance
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(-pedantic -Werror=vla)
    endif()
    
    # Disable mbedtls tests/programs/examples
    set(MBEDTLS_AS_SUBPROJECT ON)
    set(ENABLE_PROGRAMS OFF CACHE BOOL "" FORCE)
    set(ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(MBEDTLS_INSTALL OFF CACHE BOOL "" FORCE)
    
    FetchContent_Declare(
        nanopb
        GIT_REPOSITORY https://github.com/nanopb/nanopb.git
        GIT_TAG 0.4.9.1
        GIT_SHALLOW TRUE
    )
    FetchContent_Declare(
        mbedtls
        GIT_REPOSITORY https://github.com/espressif/mbedtls.git
        GIT_TAG mbedtls-3.6.5-idf
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(nanopb mbedtls)

    set(CMAKE_MODULE_PATH ${nanopb_SOURCE_DIR}/extra)
    find_package(Nanopb REQUIRED)

    # Nanopb library sources (must be defined after nanopb is available)
    set(TESLABLE_NANOPB_SRCS
        "${nanopb_SOURCE_DIR}/pb_common.c"
        "${nanopb_SOURCE_DIR}/pb_decode.c"
        "${nanopb_SOURCE_DIR}/pb_encode.c"
    )

    add_library(TeslaBLE STATIC
        ${TESLABLE_SRCS}
        ${TESLABLE_PROTO_SRCS}
        ${TESLABLE_NANOPB_SRCS}
    )

    target_include_directories(TeslaBLE
        PRIVATE
             src/
             ${GENERATED_INCLUDE_DIR}
             ${GENERATED_SRC_DIR}
             ${NANOPB_INCLUDE_DIRS}
             ${nanopb_SOURCE_DIR}
        PUBLIC
             include/
             ${GENERATED_INCLUDE_DIR}
             ${NANOPB_INCLUDE_DIRS}
     )
    
    target_link_libraries(TeslaBLE PUBLIC mbedcrypto mbedtls mbedx509)

    set_target_properties(TeslaBLE PROPERTIES PUBLIC_HEADER "${TESLABLE_PUBLIC_HEADERS}")
    
    # Only build tests if this is the main project
    if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
        # Enable testing
        enable_testing()
        
        # Add tests subdirectory
        add_subdirectory(tests)
    endif()
endif()
