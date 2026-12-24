message(STATUS "ActBuild Tool build")

file(GLOB ASTUDIO_UTIL_SRC_FILES "${CMAKE_CURRENT_LIST_DIR}/AStudio/Util/*.cpp")
file(GLOB ATOOLS_COMMON_SRC_FILES "${CMAKE_CURRENT_LIST_DIR}/Common/*.cpp")
file(GLOB ATOOLS_MKACTOR_SRC_FILES "${CMAKE_CURRENT_LIST_DIR}/MKACTOR/*.cpp")
file(GLOB ATOOLS_MKBODY_SRC_FILES "${CMAKE_CURRENT_LIST_DIR}/MKBODY/*.cpp")
file(GLOB ATOOLS_MKMOTION_SRC_FILES "${CMAKE_CURRENT_LIST_DIR}/MKMOTION/*.cpp")
file(GLOB ATOOLS_MOP_SRC_FILES "${CMAKE_CURRENT_LIST_DIR}/MOP/*.cpp")

set(ACTBUILD actbuild)

add_executable(${ACTBUILD}
    "${CMAKE_CURRENT_LIST_DIR}/ActBuild/ActBuild.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/AStudio/AOptions.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/AStudio/AProject.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/AStudio/MAKE.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/AStudio/MXSCRIPT.cpp"
    ${ASTUDIO_UTIL_SRC_FILES}
    ${ATOOLS_COMMON_SRC_FILES}
    ${ATOOLS_MKACTOR_SRC_FILES}
    ${ATOOLS_MKBODY_SRC_FILES}
    ${ATOOLS_MKMOTION_SRC_FILES}
    ${ATOOLS_MOP_SRC_FILES}
)

# Use PRIVATE for executables since nothing links against actbuild
target_include_directories(${ACTBUILD} PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}"
    "${CMAKE_CURRENT_LIST_DIR}/ActBuild"
    "${CMAKE_CURRENT_LIST_DIR}/AStudio"
    "${CMAKE_CURRENT_LIST_DIR}/AStudio/Util"
    "${CMAKE_CURRENT_LIST_DIR}/Common"
    "${CMAKE_CURRENT_LIST_DIR}/FMTACTOR"
    "${CMAKE_CURRENT_LIST_DIR}/MKACTOR"
    "${CMAKE_CURRENT_LIST_DIR}/MKBODY"
    "${CMAKE_CURRENT_LIST_DIR}/MKMOTION"
    "${CMAKE_CURRENT_LIST_DIR}/MOP"
)

target_link_directories(${ACTBUILD} PRIVATE
    "${CMAKE_SOURCE_DIR}/lib"
)

# Shared definitions & libraries
target_compile_definitions(${ACTBUILD} PRIVATE
    ACTBUILD
)

target_link_libraries(${ACTBUILD} PRIVATE
    Jet3d
)

# Platform-specific settings
if(WIN32)
    target_compile_definitions(${ACTBUILD} PRIVATE
        _CRT_SECURE_NO_DEPRECATE
        _CRT_SECURE_NO_WARNINGS
    )
    target_link_libraries(${ACTBUILD} PRIVATE
        winmm
    )
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # Standard math/threading libraries often needed by older C++ engines on Linux
    target_link_libraries(${ACTBUILD} PRIVATE
        m
        pthread
    )
endif()

install(TARGETS ${ACTBUILD}
    RUNTIME DESTINATION "${CMAKE_INSTALL_PREFIX}/bin"
)
