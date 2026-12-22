# JetEngine
file(GLOB_RECURSE JETENGINE_SRC_FILES "${CMAKE_CURRENT_LIST_DIR}/*.cpp")

set(JETDLL Jet3d)

add_library(${JETDLL} SHARED
    ${JETENGINE_SRC_FILES}
)

# 1. Shared Include Directories (Used by both Windows and Linux)
target_include_directories(${JETDLL} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/source/Tools/Editor
    ${DEPENDENCIES_PATH}/vorbis/include
    ${DEPENDENCIES_PATH}/ogg/include
    ${DEPENDENCIES_PATH}/zziplib
    World
    Engine
    Particle
    Engine/Drivers
    Actor
    BSP
    Math
    Support
    Physics
    VFile
    Bitmap
    Bitmap/Compression
    guWorld
)

# 2. Shared Definitions & Libraries
target_compile_definitions(${JETDLL} PUBLIC
    JETENGINE_EXPORTS
    JET_VERSION_2
)

target_link_directories(${JETDLL} PUBLIC
    ${CMAKE_SOURCE_DIR}/lib
)

target_link_libraries(${JETDLL} PUBLIC
    vorbis
    vorbisfile
    ogg
    # FreeImage
)

# 3. Platform-Specific Settings
if(WIN32)
    target_include_directories(${JETDLL} PUBLIC
        ${DEPENDENCIES_PATH}/DXSDK_81/include
        Mp3Mgr
    )

    target_compile_definitions(${JETDLL} PUBLIC
        _CRT_SECURE_NO_DEPRECATE
        _CRT_SECURE_NO_WARNINGS
    )

    target_link_directories(${JETDLL} PUBLIC
        ${DEPENDENCIES_PATH}/DXSDK_81/lib
    )

    target_link_libraries(${JETDLL} PUBLIC
        amstrmid
        oldnames
        urlmon
        winmm
        quartz
        dxguid
        ddraw
        dsound
        libzzip
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # On Linux, zziplib is usually linked as 'zzip' instead of 'libzzip'
    target_link_libraries(${JETDLL} PUBLIC
        zzip
        pthread
        dl
    )
endif()

install(TARGETS ${JETDLL}
    RUNTIME DESTINATION "${JET_ROOT_DIR}/bin"
    LIBRARY DESTINATION "${JET_ROOT_DIR}/bin"
    ARCHIVE DESTINATION "${JET_ROOT_DIR}/lib"
)
