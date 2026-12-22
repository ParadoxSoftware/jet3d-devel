cmake_minimum_required(VERSION 3.31)

set(DEPENDENCIES_PATH ${CMAKE_CURRENT_LIST_DIR}/dependencies)
set(JET_ROOT_DIR ${CMAKE_CURRENT_LIST_DIR})

project(Jet3D C CXX ASM_MASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_INSTALL_PREFIX ${JET_ROOT_DIR})

set(INSTALL_DOCS OFF)
set(INSTALL_PKG_CONFIG_MODULE OFF)
set(INSTALL_CMAKE_PACKAGE_MODULE OFF)
add_subdirectory(dependencies/ogg)

# Vorbis Build
add_subdirectory(dependencies/vorbis)

# ZLib build
set(ZLIB_BUILD_TESTING OFF)
add_subdirectory(dependencies/zlib)

# ZZip Build
add_subdirectory(dependencies/zziplib)

# wxWidgets Build
add_subdirectory(dependencies/wxWidgets)

add_subdirectory(source/Engine/JetEngine)
add_subdirectory(source/Objects/ActorObj)
add_subdirectory(source/Objects/AmbObject)
add_subdirectory(source/Objects/BoxObject)
add_subdirectory(source/Objects/CamObject)
add_subdirectory(source/Objects/Corona)
add_subdirectory(source/Objects/DynamicLight)
add_subdirectory(source/Objects/ModelObject)
add_subdirectory(source/Objects/PathObject)
add_subdirectory(source/Objects/Portals)
add_subdirectory(source/Objects/PulsingLight)
add_subdirectory(source/Objects/Spout)
add_subdirectory(source/Objects/Terrain)

add_subdirectory(source/Tools/ActorTools)