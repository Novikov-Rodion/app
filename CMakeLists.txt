cmake_minimum_required(VERSION 3.16)
project(TrayApp)

set(CMAKE_CXX_STANDARD 17)

find_program(MIDL_EXECUTABLE midl.exe
    HINTS "C:/Program Files (x86)/Windows Kits/10/bin/10.0.22621.0/x64"
          "C:/Program Files (x86)/Windows Kits/10/bin/10.0.26100.0/x64"
)

set(IDL_FILE "${CMAKE_SOURCE_DIR}/control.idl")
set(IDL_OUT_DIR "${CMAKE_BINARY_DIR}/idl_generated")
file(MAKE_DIRECTORY ${IDL_OUT_DIR})

add_custom_command(
    OUTPUT
        "${IDL_OUT_DIR}/control_h.h"
        "${IDL_OUT_DIR}/control_c.c"
        "${IDL_OUT_DIR}/control_s.c"
    COMMAND ${MIDL_EXECUTABLE}
        /out "${IDL_OUT_DIR}"
        /header "control_h.h"
        /client stub
        /server stub
        "${IDL_FILE}"
    DEPENDS "${IDL_FILE}"
    COMMENT "Running MIDL compiler..."
)

add_custom_target(GenerateRPC DEPENDS
    "${IDL_OUT_DIR}/control_h.h"
    "${IDL_OUT_DIR}/control_c.c"
    "${IDL_OUT_DIR}/control_s.c"
)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(TrayApp WIN32
    src/main.cpp
    src/MainWindow.cpp
    src/TrayManager.cpp
    src/rpc_client.cpp
    "${IDL_OUT_DIR}/control_c.c"
    resources/resources.qrc
)

add_dependencies(TrayApp GenerateRPC)

target_include_directories(TrayApp PRIVATE
    "${IDL_OUT_DIR}"
    src
)

target_link_libraries(TrayApp PRIVATE
    Qt6::Widgets
    Rpcrt4.lib
)

add_executable(TrayService
    service/main.cpp
    service/Service.cpp
    service/SessionLauncher.cpp
    service/rpc_server.cpp
    "${IDL_OUT_DIR}/control_s.c"
)

add_dependencies(TrayService GenerateRPC)

target_include_directories(TrayService PRIVATE
    "${IDL_OUT_DIR}"
    service
)

target_link_libraries(TrayService PRIVATE
    Rpcrt4.lib
    wtsapi32.lib
    userenv.lib
)