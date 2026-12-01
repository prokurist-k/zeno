set(CMAKE_AUTORCC ON)

get_filename_component(PROJECT_ROOT "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)

qt_add_executable(zeno
    ${PROJECT_ROOT}/editor/resources.qrc
    main.cpp
)

target_link_libraries(zeno
    PRIVATE
        ui
        Qt6::Widgets
)

set_target_properties(zeno PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
