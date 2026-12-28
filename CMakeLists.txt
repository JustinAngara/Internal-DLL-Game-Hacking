cmake_minimum_required(VERSION 3.20)
project(ProcessHooker LANGUAGES C CXX ASM_MASM)

set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
             PROPERTY VS_STARTUP_PROJECT Loader)

# --- per-arch ntdll import library (used by several targets) ---------------
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(NTDLL_LIB "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/ext/reserved_windows/ntdll/ntdll_x64.lib")
else()
    set(NTDLL_LIB "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/ext/reserved_windows/ntdll/ntdll_x86.lib")
endif()

# --- DETOURS (static) ------------------------------------------------------
set(DETOURS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/ext/detours)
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
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/ext/reserved_windows/ntdll/NtDllHandler.cpp"
)
target_compile_features(ntdll_handler PUBLIC cxx_std_17)
target_include_directories(ntdll_handler PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src")
target_compile_definitions(ntdll_handler PUBLIC WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(ntdll_handler PUBLIC ${NTDLL_LIB})

# --- ProcessHooker (injectable DLL) : unchanged behavior ------------------
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/*.asm"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/CounterStrike/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/CounterStrike/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/CounterStrike/*.asm"
)
list(FILTER SOURCES EXCLUDE REGEX ".*/ext/detours/.*")
list(FILTER SOURCES EXCLUDE REGEX ".*/Driver/.*")
message(STATUS "DLL sources found: ${SOURCES}")

file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/*.inl"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/CounterStrike/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/CounterStrike/*.inl"
)
list(FILTER HEADERS EXCLUDE REGEX ".*/ext/detours/.*")

add_library(ProcessHooker SHARED ${SOURCES} ${HEADERS})
target_compile_features(ProcessHooker PRIVATE cxx_std_17)
target_include_directories(ProcessHooker PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src")
target_compile_options(ProcessHooker PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/Y->)
target_compile_definitions(ProcessHooker PRIVATE WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(ProcessHooker PRIVATE detours ${NTDLL_LIB})
target_compile_options(ProcessHooker PRIVATE $<$<COMPILE_LANGUAGE:C,CXX>:/FIwindows.h>)

# --- Loader : static lib + thin exe ---------------------------------------
file(GLOB_RECURSE LOADER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Hermes-Loader/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Hermes-Loader/*.c")
set(LOADER_LIB_SOURCES ${LOADER_SOURCES})
list(FILTER LOADER_LIB_SOURCES EXCLUDE REGEX ".*/Loader/Main\\.cpp$")
message(STATUS "Loader sources found: ${LOADER_SOURCES}")

add_library(LoaderLib STATIC ${LOADER_LIB_SOURCES})
target_compile_features(LoaderLib PUBLIC cxx_std_17)
target_include_directories(LoaderLib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Hermes-Loader"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src")
target_compile_definitions(LoaderLib PUBLIC WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(LoaderLib PUBLIC ntdll_handler)
# Mercury's headers emit #pragma comment(lib, "ext/Injectorv2.lib") with a path
# relative to a link search dir. Expose Mercury's folder (PUBLIC so it propagates
# to every consumer -- Loader and TestSuite) so that relative path resolves.
target_link_directories(LoaderLib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/Hermes-Loader/Mercury")

add_executable(Loader "${CMAKE_CURRENT_SOURCE_DIR}/Hermes-Loader/Main.cpp")
target_link_libraries(Loader PRIVATE LoaderLib)
add_dependencies(Loader ProcessHooker)
# The manual mapper copies the compiled Shellcode() function byte-for-byte into the
# target. With incremental linking (MSVC Debug default) that address is an ILT jump
# thunk, so the copy is garbage and manual mapping fails. Match the reference
# tutorial's project and link non-incrementally.
target_link_options(Loader PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/INCREMENTAL:NO>)

# --- AntiCheatTester : static lib + thin exe ------------------------------
file(GLOB_RECURSE TESTER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Argus-AntiCheat/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Argus-AntiCheat/*.c")
set(TESTER_LIB_SOURCES ${TESTER_SOURCES})
list(FILTER TESTER_LIB_SOURCES EXCLUDE REGEX ".*/Argus-AntiCheat/Main\\.cpp$")
message(STATUS "Tester sources found: ${TESTER_SOURCES}")

add_library(AntiCheatLib STATIC ${TESTER_LIB_SOURCES})
target_compile_features(AntiCheatLib PUBLIC cxx_std_17)
target_include_directories(AntiCheatLib PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Argus-AntiCheat"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src")
target_compile_definitions(AntiCheatLib PUBLIC WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
target_link_libraries(AntiCheatLib PUBLIC ntdll_handler d3d11 dxgi d3dcompiler ws2_32)
target_compile_options(AntiCheatLib PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/Od /Ob0 /Zi>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-O0 -g>)

add_executable(AntiCheatTester "${CMAKE_CURRENT_SOURCE_DIR}/Argus-AntiCheat/Main.cpp")
target_link_libraries(AntiCheatTester PRIVATE AntiCheatLib)
target_link_options(AntiCheatTester PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/DEBUG /DYNAMICBASE:NO>)
add_dependencies(AntiCheatTester ProcessHooker)

# --- CheatBaseSdk : self-contained ProcessHooker SDK units, testable ------
# The cheat base ships as ProcessHooker.dll, so its SDK symbols are not
# linkable on their own. This static lib exposes the pure, side-effect-free
# SDK (math, memory, pattern scan, string helpers, logger) so the suite can
# exercise it directly. It is a separate compile of those units from the DLL,
# so the two targets never clash.
add_library(CheatBaseSdk STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/sdk/Memory/Memory.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/sdk/Memory/PatternScan.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/sdk/Utils/Helper.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/sdk/Logger/Logger.cpp")
target_compile_features(CheatBaseSdk PUBLIC cxx_std_17)
target_include_directories(CheatBaseSdk PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src")
target_compile_definitions(CheatBaseSdk PUBLIC WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
target_link_libraries(CheatBaseSdk PUBLIC psapi)

# --- CheatBaseObf : ProcessHooker obfuscation subsystem, testable ----------
# Return-address spoofing (+ its MASM stub), the polymorphic engine, and the
# in-tree Test helpers (IsInValidMemoryRegion, mutation harness). Linked into
# the suite so the obfuscation can be exercised and asserted in-process.
add_library(CheatBaseObf STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/Obfuscation/SpoofReturnAddress/SpoofRet.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/Obfuscation/SpoofReturnAddress/spoofer.asm"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/Obfuscation/Polymorphism/Polymorphic.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/Obfuscation/Polymorphism/Primitives.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/Obfuscation/Polymorphism/Junk.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/Obfuscation/Polymorphism/Helpers/Helper.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/Obfuscation/Polymorphism/Mutators/Mutate.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/sdk/Test/Test.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src/ext/minhook/hde/hde64.c")  # HDE disassembler used by the polymorphic engine
target_compile_features(CheatBaseObf PUBLIC cxx_std_17)
target_include_directories(CheatBaseObf PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Neoptolemus-Hack/src")
target_compile_definitions(CheatBaseObf PUBLIC WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)

# --- ThemisService : validation / delivery service (standalone exe) --------
# Server-side trust root for the Hermes / Neoptolemus delivery pipeline. Kept in
# the monolithic build for consistency with the other components. Its only deps
# are header-only (cpp-httplib, nlohmann/json) under Themis-Service/ext, exposed
# via include dirs; httplib needs ws2_32 on Windows.
file(GLOB_RECURSE THEMIS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Themis-Service/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Themis-Service/*.c")
message(STATUS "Themis sources found: ${THEMIS_SOURCES}")

add_executable(ThemisService ${THEMIS_SOURCES})
target_compile_features(ThemisService PRIVATE cxx_std_17)
target_include_directories(ThemisService PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Themis-Service"
    "${CMAKE_CURRENT_SOURCE_DIR}/Themis-Service/ext/http"
    "${CMAKE_CURRENT_SOURCE_DIR}/Themis-Service/ext/json")
target_compile_definitions(ThemisService PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
target_link_libraries(ThemisService PRIVATE ws2_32)

# --- AegisClient : client-side connector to the Themis service (standalone) -
# Mirrors ThemisService: a self-contained executable kept in the monolithic
# build for consistency. Aegis is the client that talks to Themis and bridges
# the Hermes / Neoptolemus pieces. Networking is plain Winsock, so it only needs
# ws2_32 on Windows.
file(GLOB_RECURSE AEGIS_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Aegis-Client/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Aegis-Client/*.c")
message(STATUS "Aegis sources found: ${AEGIS_SOURCES}")

add_executable(AegisClient ${AEGIS_SOURCES})
target_compile_features(AegisClient PRIVATE cxx_std_17)
target_include_directories(AegisClient PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Aegis-Client")
target_compile_definitions(AegisClient PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX UNICODE _UNICODE)
target_link_libraries(AegisClient PRIVATE ws2_32)

# --- TestingSuite : links the module libraries ----------------------------
file(GLOB_RECURSE SUITE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Hygieia-TestingSuite/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/Hygieia-TestingSuite/*.c")
message(STATUS "Suite sources found: ${SUITE_SOURCES}")

add_executable(TestSuite ${SUITE_SOURCES})
target_compile_features(TestSuite PRIVATE cxx_std_17)
target_include_directories(TestSuite PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Hygieia-TestingSuite")
target_link_libraries(TestSuite PRIVATE
    AntiCheatLib        # all AntiCheatTester code (minus its main)
    LoaderLib           # all Loader code (minus its main)
    CheatBaseSdk        # pure ProcessHooker SDK units
    CheatBaseObf)       # ProcessHooker obfuscation subsystem
# The real-binary e2e test cases drive the actual artifacts next to TestSuite.exe,
# so they must all be built before the suite runs.
add_dependencies(TestSuite ProcessHooker AntiCheatTester Loader)
# The suite's manual-map TC copies the compiled Shellcode() into the target; link
# non-incrementally so that is the real function, not an ILT thunk (see Loader).
target_link_options(TestSuite PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/INCREMENTAL:NO>)