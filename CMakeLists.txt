cmake_minimum_required(VERSION 3.20)

# AgesGT Offline: Sega GT Online (Xbox, 2004), statically recompiled with xboxrecomp. The toolkit sits next to this folder
# (../xboxrecomp), and the game's code is lifted into src/recomp/gen/ by
# lift.sh from your own copy. That folder is never committed.

project(agesgt_offline C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_compile_definitions(WIN32_LEAN_AND_MEAN NOMINMAX)

set(XBOXRECOMP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../xboxrecomp" CACHE PATH
    "Path to the xboxrecomp toolkit (v0.19.0 plus this project's segagt branch)")
add_subdirectory(${XBOXRECOMP_DIR} ${CMAKE_BINARY_DIR}/xboxrecomp)

# CONFIGURE_DEPENDS so a re-lift that adds or removes a file is picked up
# without re-running cmake by hand.
file(GLOB RECOMP_GEN_SOURCES CONFIGURE_DEPENDS "src/recomp/gen/*.c")

add_executable(${PROJECT_NAME} WIN32
    src/main.c
    src/recomp_manual.c          # hand-written replacements for game functions
    src/game_check.c             # is this the supported default.xbe?
    src/game_import.c            # first-run setup from a disc image or folder
    src/xiso.c                   # Xbox disc image reader
    src/prof_sampler.c           # sampling profiler, off unless RECOMP_PROF=1
    ${RECOMP_GEN_SOURCES}
)
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/recomp
    ${XBOXRECOMP_DIR}/include
    # recomp_types.h, which the lifted code includes: a fresh lift
    # writes none, so a build from build.bat takes the toolkit's.
    ${XBOXRECOMP_DIR}/templates/runtime
)
target_link_libraries(${PROJECT_NAME} PRIVATE
    xboxrecomp
    d3d11 dxgi dxguid xinput winmm
    bcrypt                       # SHA-1 for the game check
    dbghelp                      # crash reports name the guest function that faulted
)
if(MSVC)
    # The generated files are huge: /bigobj for their section count.
    target_compile_options(${PROJECT_NAME} PRIVATE /bigobj /MP8)
    target_link_options(${PROJECT_NAME} PRIVATE /LARGEADDRESSAWARE /MAP)
endif()

# Window title prefix and settings file name (agesgtoffline.ini).
target_compile_definitions(xbox_video PRIVATE RECOMP_APP_NAME="AgesGTOffline")

option(AGT_RELEASE "Build for a downloadable release" OFF)
if(AGT_RELEASE)
    target_compile_definitions(${PROJECT_NAME} PRIVATE AGT_RELEASE=1)
else()
    file(TO_NATIVE_PATH "${XBOXRECOMP_DIR}/game_files" AGT_FALLBACK_GAME_DIR_NATIVE)
    string(REPLACE "\\" "\\\\" AGT_FALLBACK_GAME_DIR_C "${AGT_FALLBACK_GAME_DIR_NATIVE}")
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        AGT_FALLBACK_GAME_DIR="${AGT_FALLBACK_GAME_DIR_C}")
endif()

set(AGT_VERSION "dev" CACHE STRING "Version shown on the launcher")
target_compile_definitions(${PROJECT_NAME} PRIVATE AGT_VERSION="${AGT_VERSION}")

# The exe's icon, the F10 overlay's logo and the launcher's title card, from
# assets/ (src/agesgt.rc.in). Absolute paths, so rc.exe finds them from any
# folder. The version in the four numbers a VERSIONINFO takes: "dev" is 0,0,0,0.
set(AGT_ICON "${CMAKE_CURRENT_SOURCE_DIR}/assets/agesgt-offline.ico")
set(AGT_LOGO "${CMAKE_CURRENT_SOURCE_DIR}/assets/agesgt-offline-logo.png")
set(AGT_TITLE "${CMAKE_CURRENT_SOURCE_DIR}/assets/agesgt-offline-wordmark.png")
set(AGT_TITLE_MARK "${CMAKE_CURRENT_SOURCE_DIR}/assets/asukaneo-mark.png")
set(AGT_THEME "${CMAKE_CURRENT_SOURCE_DIR}/assets/agesgt-offline-theme.txt")
set(AGT_VERSION_RC "0,0,0,0")
if(AGT_VERSION MATCHES "([0-9]+)\\.([0-9]+)\\.([0-9]+)")
    set(AGT_VERSION_RC "${CMAKE_MATCH_1},${CMAKE_MATCH_2},${CMAKE_MATCH_3},0")
endif()
configure_file(src/agesgt.rc.in ${CMAKE_CURRENT_BINARY_DIR}/agesgt.rc @ONLY)
target_sources(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/agesgt.rc)
