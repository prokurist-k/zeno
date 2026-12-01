add_library(ui STATIC
    canvaswidget.cpp
    canvaswidget.h
    editor.cpp
    editor.h
    mainwindow.cpp
    mainwindow.h
    uicommands.cpp
    uicommands.h
    color_picker/color_picker.cpp
    color_picker/color_picker.h
    panels/property_panel.cpp
    panels/property_panel.h
    panels/tool_panel.cpp
    panels/tool_panel.h
    theme/theme_manager.cpp
    theme/theme_manager.h
)

target_link_libraries(ui
    PUBLIC Qt6::Widgets
    PRIVATE core
)

target_include_directories(ui
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)
