add_library(dreamsky_engine STATIC
    core/src/Log.cpp
    math/src/Vec.cpp
    math/src/Mat.cpp
    platform/src/HeadlessWindow.cpp
    rhi/src/NullDevice.cpp
    rhi/src/GLDevice.cpp
    rhi/src/gl33/Loader.cpp
)

set(DREAMSKY_MODULE_INCLUDE_DIRS
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
    ${CMAKE_CURRENT_SOURCE_DIR}/math/include
    ${CMAKE_CURRENT_SOURCE_DIR}/platform/include
    ${CMAKE_CURRENT_SOURCE_DIR}/rhi/include
)

target_include_directories(dreamsky_engine PUBLIC ${DREAMSKY_MODULE_INCLUDE_DIRS})
