add_library(core STATIC
    pixelbuffer.cpp
    pixelbuffer.h
    actions/action.h
    actions/action.cpp
    actions/stroke_action.h
    actions/stroke_action.cpp
    documents/document.h
    documents/document.cpp
    io/image_io.h
    io/image_io.cpp
    logging/log.cpp
    logging/log.h
    logging/sink.cpp
    logging/sink.h
    math/color.cpp
    math/color.h
    math/line.cpp
    math/line.h
    math/point.cpp
    math/point.h
    platform/linux/platform_utils_linux.cpp
    platform/platform_utils.h
    tools/tool.h
    tools/eraser_tool.h
    tools/eraser_tool.cpp
    tools/pencil_tool.cpp
    tools/pencil_tool.h
    utils/paths.cpp
    utils/paths.h
)

target_include_directories(core
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(core SYSTEM PRIVATE
    ${CMAKE_SOURCE_DIR}/third_party/stb
)
