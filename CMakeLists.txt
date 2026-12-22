cmake_minimum_required(VERSION 3.10)

project(RetroEngine)

set(DECOMP_VERSION 1.3.3)

option(RETRO_FORCE_CASE_INSENSITIVE "Forces case insensivity." OFF)
option(RETRO_MOD_LOADER "Enables or disables the mod loader." ON)
option(RETRO_DISCORD_RPC "Enables Discord Rich Presence on desktop platforms." ON)
option(RETRO_USE_HW_RENDER "Enables usage of Hardware Render as an option." ON)
option(RETRO_DISABLE_PLUS "Disables Plus. Should be set on for any public releases." OFF)
option(RETRO_ORIGINAL_CODE "Removes any change that differs from the original code, a playable game can't be built this way." OFF)

set(RETRO_SDL_VERSION 2 CACHE STRING "select between SDL2 and SDL1, defaults to SDL2")

if(RETRO_ORIGINAL_CODE)
    set(RETRO_MOD_LOADER OFF)
endif()

set(RETRO_NAME "RSDKv3")

set(RETRO_OUTPUT_NAME ${RETRO_NAME} CACHE STRING "The exported name of the executable.")

set(RETRO_FILES
    dependencies/all/tinyxml2/tinyxml2.cpp
    dependencies/all/theoraplay/theoraplay.c
    RSDKv3/Animation.cpp
    RSDKv3/Audio.cpp
    RSDKv3/Collision.cpp
    RSDKv3/Debug.cpp
    RSDKv3/Drawing.cpp
    RSDKv3/Ini.cpp
    RSDKv3/Input.cpp
    RSDKv3/fcaseopen.c
    RSDKv3/main.cpp
    RSDKv3/Math.cpp
    RSDKv3/ModAPI.cpp
    RSDKv3/Object.cpp
    RSDKv3/Palette.cpp
    RSDKv3/Player.cpp
    RSDKv3/Reader.cpp
    RSDKv3/RetroEngine.cpp
    RSDKv3/Scene.cpp
    RSDKv3/Scene3D.cpp
    RSDKv3/Script.cpp
    RSDKv3/Sprite.cpp
    RSDKv3/String.cpp
    RSDKv3/Text.cpp
    RSDKv3/Userdata.cpp
    RSDKv3/Video.cpp
)

if(NOT PLATFORM)
    if(WIN32) # THIS ASSUMES VCPKG OR SOURCES !!!!!!!
        set(PLATFORM "Windows" CACHE STRING "The platform to compile for.")
    elseif(ANDROID)
        set(PLATFORM "Android" CACHE STRING "The platform to compile for.")
    else()
        set(PLATFORM ${CMAKE_SYSTEM_NAME} CACHE STRING "The platform to compile for.")
    endif()
endif()

include(platforms/${PLATFORM}.cmake)

set_target_properties(RetroEngine PROPERTIES OUTPUT_NAME ${RETRO_OUTPUT_NAME})

if(COMPILE_OGG)
    set(OGG_DIR dependencies/${DEP_PATH}/libogg)
    add_library(
        libogg
        STATIC
        ${OGG_DIR}/src/bitwise.c
        ${OGG_DIR}/src/framing.c
    )

    target_compile_options(libogg PRIVATE ${OGG_FLAGS})

    target_include_directories(libogg PRIVATE ${OGG_DIR}/include)
    target_include_directories(RetroEngine PRIVATE ${OGG_DIR}/include)
    target_link_libraries(RetroEngine libogg)
endif()

if(COMPILE_VORBIS)
    set(VORBIS_DIR dependencies/${DEP_PATH}/libvorbis)
    set(OGG_DIR dependencies/${DEP_PATH}/libogg)
    add_library(libvorbis STATIC
        ${VORBIS_DIR}/lib/analysis.c
        ${VORBIS_DIR}/lib/barkmel.c
        ${VORBIS_DIR}/lib/bitrate.c
        ${VORBIS_DIR}/lib/block.c
        ${VORBIS_DIR}/lib/codebook.c
        ${VORBIS_DIR}/lib/envelope.c
        ${VORBIS_DIR}/lib/floor0.c
        ${VORBIS_DIR}/lib/floor1.c
        ${VORBIS_DIR}/lib/info.c
        ${VORBIS_DIR}/lib/lookup.c
        ${VORBIS_DIR}/lib/lpc.c
        ${VORBIS_DIR}/lib/lsp.c
        ${VORBIS_DIR}/lib/mapping0.c
        ${VORBIS_DIR}/lib/mdct.c
        ${VORBIS_DIR}/lib/psy.c
        ${VORBIS_DIR}/lib/registry.c
        ${VORBIS_DIR}/lib/res0.c
        ${VORBIS_DIR}/lib/sharedbook.c
        ${VORBIS_DIR}/lib/smallft.c
        ${VORBIS_DIR}/lib/synthesis.c
        ${VORBIS_DIR}/lib/tone.c
        ${VORBIS_DIR}/lib/vorbisenc.c
        ${VORBIS_DIR}/lib/vorbisfile.c
        ${VORBIS_DIR}/lib/window.c
    )

    target_compile_options(libvorbis PRIVATE ${VORBIS_FLAGS})

    target_include_directories(libvorbis
    PRIVATE
    ${VORBIS_DIR}/include
    ${VORBIS_DIR}/lib
    ${OGG_DIR}/include
    )
    target_include_directories(RetroEngine PRIVATE ${VORBIS_DIR}/include)
    target_link_libraries(RetroEngine libvorbis libogg)
endif()

if(COMPILE_THEORA)
    set(THEORA_DIR dependencies/${DEP_PATH}/libtheora)

    if(NOT EXISTS ${THEORA_DIR}/lib)
        message(FATAL_ERROR
            "libtheora sources not found in ${THEORA_DIR}.\n"
            "Either install a Theora package (e.g. 'vcpkg install theora' / libtheora-dev),\n"
            "or download libtheora from https://xiph.org/downloads/ and unpack it into\n"
            "'${THEORA_DIR}' as described in dependencies/windows/dependencies.txt.")
    endif()

    # decoder-only sources (the engine never encodes video). encoder_disabled.c
    # only exists in the libtheora source tree, so it is added when present.
    set(THEORA_SOURCES
        ${THEORA_DIR}/lib/apiwrapper.c
        ${THEORA_DIR}/lib/bitpack.c
        ${THEORA_DIR}/lib/cpu.c
        ${THEORA_DIR}/lib/decapiwrapper.c
        ${THEORA_DIR}/lib/decinfo.c
        ${THEORA_DIR}/lib/decode.c
        ${THEORA_DIR}/lib/dequant.c
        ${THEORA_DIR}/lib/fragment.c
        ${THEORA_DIR}/lib/huffdec.c
        ${THEORA_DIR}/lib/idct.c
        ${THEORA_DIR}/lib/info.c
        ${THEORA_DIR}/lib/internal.c
        ${THEORA_DIR}/lib/mathops.c
        ${THEORA_DIR}/lib/quant.c
        ${THEORA_DIR}/lib/rate.c
        ${THEORA_DIR}/lib/state.c
        ${THEORA_DIR}/lib/tokenize.c
    )

    if(EXISTS ${THEORA_DIR}/lib/encoder_disabled.c)
        list(APPEND THEORA_SOURCES ${THEORA_DIR}/lib/encoder_disabled.c)
    else()
        foreach(_theora_enc encapiwrapper encfrag encinfo encode enquant mcenc)
            if(EXISTS ${THEORA_DIR}/lib/${_theora_enc}.c)
                list(APPEND THEORA_SOURCES ${THEORA_DIR}/lib/${_theora_enc}.c)
            endif()
        endforeach()
    endif()

    add_library(libtheora STATIC ${THEORA_SOURCES})

    target_compile_options(libtheora PRIVATE ${THEORA_FLAGS})

    target_include_directories(libtheora PRIVATE ${THEORA_DIR}/include ${OGG_DIR}/include)
    target_include_directories(RetroEngine PRIVATE ${THEORA_DIR}/include)
    target_link_libraries(RetroEngine libtheora)
endif()

target_include_directories(RetroEngine PRIVATE
    RSDKv3/
    dependencies/all/theoraplay/
    dependencies/all/tinyxml2/
)

if(DEFINED DEP_PATH)
    target_include_directories(RetroEngine PRIVATE
        dependencies/${DEP_PATH}/
    )
endif()


target_compile_definitions(RetroEngine PRIVATE
    RETRO_USE_MOD_LOADER=$<BOOL:${RETRO_MOD_LOADER}>
    RETRO_USING_OPENGL=$<BOOL:${RETRO_USE_HW_RENDER}>
    RETRO_USE_SDL${RETRO_SDL_VERSION}=1
    FORCE_CASE_INSENSITIVE=$<BOOL:${RETRO_FORCE_CASE_INSENSITIVE}>
    RETRO_USE_ORIGINAL_CODE=$<BOOL:${RETRO_ORIGINAL_CODE}>
    
    RSDK_AUTOBUILD=$<BOOL:${RETRO_DISABLE_PLUS}>
    
    RETRO_DEV_EXTRA="${PLATFORM} - ${CMAKE_CXX_COMPILER_ID}"
    DECOMP_VERSION="${DECOMP_VERSION}"
)

if(RETRO_DISCORD_RPC AND NOT RETRO_ORIGINAL_CODE AND (PLATFORM STREQUAL "Windows" OR PLATFORM STREQUAL "Linux"))
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/all/discord-rpc/src/discord_rpc.cpp")
        message(FATAL_ERROR "Discord RPC submodule is missing. Run: git submodule update --init --recursive")
    endif()

    if(PLATFORM STREQUAL "Windows")
        set(DISCORD_RPC_PLATFORM_SOURCES
            dependencies/all/discord-rpc/src/connection_win.cpp
            dependencies/all/discord-rpc/src/discord_register_win.cpp
        )
        set(DISCORD_RPC_PLATFORM_DEFINITIONS DISCORD_WINDOWS)
    elseif(PLATFORM STREQUAL "Linux")
        set(DISCORD_RPC_PLATFORM_SOURCES
            dependencies/all/discord-rpc/src/connection_unix.cpp
            dependencies/all/discord-rpc/src/discord_register_linux.cpp
        )
        set(DISCORD_RPC_PLATFORM_DEFINITIONS DISCORD_LINUX)
    endif()

    if(DISCORD_RPC_PLATFORM_SOURCES)
        add_library(discord-rpc STATIC
            dependencies/all/discord-rpc/src/discord_rpc.cpp
            dependencies/all/discord-rpc/src/rpc_connection.cpp
            dependencies/all/discord-rpc/src/serialization.cpp
            ${DISCORD_RPC_PLATFORM_SOURCES}
        )
        target_include_directories(discord-rpc PRIVATE
            dependencies/all/discord-rpc/include
            dependencies/all/discord-rpc/src
            dependencies/all/rapidjson/include
        )
        set_target_properties(discord-rpc PROPERTIES
            CXX_STANDARD 14
            CXX_STANDARD_REQUIRED ON
        )
        target_compile_definitions(discord-rpc PRIVATE ${DISCORD_RPC_PLATFORM_DEFINITIONS})

        if(PLATFORM STREQUAL "Windows")
            target_link_libraries(discord-rpc PRIVATE psapi advapi32)
        else()
            find_package(Threads REQUIRED)
            target_link_libraries(discord-rpc PRIVATE Threads::Threads)
        endif()

        target_sources(RetroEngine PRIVATE RSDKv3/DiscordPresence.cpp)
        target_include_directories(RetroEngine PRIVATE dependencies/all/discord-rpc/include)
        target_compile_definitions(RetroEngine PRIVATE RETRO_DISCORD_RPC=1)
        target_link_libraries(RetroEngine discord-rpc)
    endif()
endif()
