cmake_minimum_required(VERSION 3.20)
project(Cerberus C CXX)

string(REPLACE "/RTC1" "" CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG}")
string(REPLACE "/RTC1" "" CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG}")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

set(WDK_WINVER "0x0A00" CACHE STRING "")
set(WDK_NTDDI_VERSION "0x0A00000B" CACHE STRING "")
set(KMDF_VERSION "1.31" CACHE STRING "")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
find_package(WDK REQUIRED)

string(REPLACE "." ";" KMDF_PARTS "${KMDF_VERSION}")
list(GET KMDF_PARTS 0 KMDF_MAJOR)
list(GET KMDF_PARTS 1 KMDF_MINOR)

wdk_add_driver(Cerberus
    KMDF ${KMDF_VERSION}
    src/driver.c
)
target_include_directories(Cerberus PRIVATE include)
target_compile_options(Cerberus PRIVATE /W4 /WX)
target_compile_definitions(Cerberus PRIVATE
    KMDF_VERSION_MAJOR=${KMDF_MAJOR}
    KMDF_VERSION_MINOR=${KMDF_MINOR}
)

add_executable(CerberusTest test/test.c)
target_include_directories(CerberusTest PRIVATE include)
target_compile_definitions(CerberusTest PRIVATE UNICODE _UNICODE)
target_compile_options(CerberusTest PRIVATE /W4)

set(SIGN_CERT_NAME "" CACHE STRING "")
if(SIGN_CERT_NAME)
    add_custom_command(TARGET Cerberus POST_BUILD
        COMMAND signtool sign /fd SHA256 /s PrivateCertStore /n "${SIGN_CERT_NAME}" "$<TARGET_FILE:Cerberus>"
    )
endif()
