cmake_minimum_required(VERSION 3.20)
project(ProcessHooker LANGUAGES C CXX ASM_MASM)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
             PROPERTY VS_STARTUP_PROJECT Loader)

# --- per-arch ntdll import library (used by several targets) ---------------
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(NTDLL_LIB "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src/ext/reserved_windows/ntdll/ntdll_x64.lib")
else()
    set(NTDLL_LIB "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src/ext/reserved_windows/ntdll/ntdll_x86.lib")
endif()

# --- DETOURS (static) ------------------------------------------------------
set(DETOURS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src/ext/detours)
add_library(detours STATIC
    ${DETOURS_DIR}/detours.cpp
    ${DETOURS_DIR}/modules.cpp
    ${DETOURS_DIR}/disasm.cpp
    ${DETOURS_DIR}/image.cpp
    ${DETOURS_DIR}/creatwth.cpp
    ${DETOURS_DIR}/disolx86.cpp
    ${DETOURS_DIR}/disolx64.cpp
    ${DETOURS_DIR}/disolia64.cpp
    ${DETOURS_DIR}/disolarm.cpp
    ${DETOURS_DIR}/disolarm64.cpp
)
target_include_directories(detours PUBLIC ${DETOURS_DIR})
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    target_compile_definitions(detours PUBLIC _AMD64_)
else()
    target_compile_definitions(detours PUBLIC _X86_)
endif()
target_compile_options(detours PRIVATE /FIwindows.h)

# --- NtDll handler (static) : shared so it compiles ONCE -------------------
add_library(ntdll_handler STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src/ext/reserved_windows/ntdll/NtDllHandler.cpp"
)
target_compile_features(ntdll_handler PUBLIC cxx_std_17)
target_include_directories(ntdll_handler PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src")
target_compile_definitions(ntdll_handler PUBLIC WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(ntdll_handler PUBLIC ${NTDLL_LIB})

# --- ProcessHooker (injectable DLL) : unchanged behavior ------------------
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src/*.asm"
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/CounterStrike/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/CounterStrike/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/CounterStrike/*.asm"
)
list(FILTER SOURCES EXCLUDE REGEX ".*/ext/detours/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/Driver/.*")
message(STATUS "DLL sources found: ${SOURCES}")

file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src/*.inl"
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/CounterStrike/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/CounterStrike/*.inl"
)
list(FILTER HEADERS EXCLUDE REGEX ".*/ext/detours/.*")

add_library(ProcessHooker SHARED ${SOURCES} ${HEADERS})
target_compile_features(ProcessHooker PRIVATE cxx_std_17)
target_include_directories(ProcessHooker PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src")
target_compile_options(ProcessHooker PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/Y->)
target_compile_definitions(ProcessHooker PRIVATE WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(ProcessHooker PRIVATE detours ${NTDLL_LIB})
target_compile_options(ProcessHooker PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/FIwindows.h>)

# --- Loader : static lib + thin exe ---------------------------------------
file(GLOB_RECURSE LOADER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Loader/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Loader/*.c")
set(LOADER_LIB_SOURCES ${LOADER_SOURCES})
list(FILTER LOADER_LIB_SOURCES EXCLUDE REGEX ".*/Loader/Main\\.cpp$")
message(STATUS "Loader sources found: ${LOADER_SOURCES}")

add_library(LoaderLib STATIC ${LOADER_LIB_SOURCES})
target_compile_features(LoaderLib PUBLIC cxx_std_17)
target_include_directories(LoaderLib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Loader"
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src")
target_compile_definitions(LoaderLib PUBLIC WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(LoaderLib PUBLIC ntdll_handler)

add_executable(Loader "${CMAKE_CURRENT_SOURCE_DIR}/Loader/Main.cpp")
target_link_libraries(Loader PRIVATE LoaderLib)
add_dependencies(Loader ProcessHooker)

# --- AntiCheatTester : static lib + thin exe ------------------------------
file(GLOB_RECURSE TESTER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/AntiCheatTester/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/AntiCheatTester/*.c")
set(TESTER_LIB_SOURCES ${TESTER_SOURCES})
list(FILTER TESTER_LIB_SOURCES EXCLUDE REGEX ".*/AntiCheatTester/Main\\.cpp$")
message(STATUS "Tester sources found: ${TESTER_SOURCES}")

add_library(AntiCheatLib STATIC ${TESTER_LIB_SOURCES})
target_compile_features(AntiCheatLib PUBLIC cxx_std_17)
target_include_directories(AntiCheatLib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/AntiCheatTester"
    "${CMAKE_CURRENT_SOURCE_DIR}/CheatCodeBase/src")
target_compile_definitions(AntiCheatLib PUBLIC WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(AntiCheatLib PUBLIC ntdll_handler d3d11 dxgi d3dcompiler ws2_32)
target_compile_options(AntiCheatLib PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/Od /Ob0 /Zi>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-O0 -g>)

add_executable(AntiCheatTester "${CMAKE_CURRENT_SOURCE_DIR}/AntiCheatTester/Main.cpp")
target_link_libraries(AntiCheatTester PRIVATE AntiCheatLib)
target_link_options(AntiCheatTester PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/DEBUG /DYNAMICBASE:NO>)
add_dependencies(AntiCheatTester ProcessHooker)

# --- TestingSuite : links the module libraries ----------------------------
file(GLOB_RECURSE SUITE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/TestingSuite/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/TestingSuite/*.c")
message(STATUS "Suite sources found: ${SUITE_SOURCES}")

add_executable(TestSuite ${SUITE_SOURCES})
target_compile_features(TestSuite PRIVATE cxx_std_17)
target_include_directories(TestSuite PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/TestingSuite")
target_link_libraries(TestSuite PRIVATE
    AntiCheatLib        # all AntiCheatTester code (minus its main)
    LoaderLib)          # all Loader code (minus its main)
add_dependencies(TestSuite ProcessHooker)