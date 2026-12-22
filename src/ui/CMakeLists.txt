add_library(ui STATIC
    canvaswidget.cpp
    canvaswidget.h
    editor.cpp
    editor.h
    mainwindow.cpp
    mainwindow.h
    uicommands.cpp
    uicommands.h
    color_picker/channel_field/channel_field.h
    color_picker/channel_field/channel_field.cpp
    color_picker/channel_field/channel_slider.h
    color_picker/channel_field/channel_slider.cpp
    color_picker/channel_field/channel_spin_box.h
    color_picker/channel_field/channel_spin_box.cpp
    color_picker/color_picker.cpp
    color_picker/color_picker.h
    color_picker/color_preview.h
    color_picker/color_preview.cpp
    color_picker/hue_slider.h
    color_picker/hue_slider.cpp
    color_picker/placeholder_widget.h
    color_picker/placeholder_widget.cpp
    dialogs/new_file_dialog.h
    dialogs/new_file_dialog.cpp
    logging/qtsink.h
    logging/qtsink.cpp
    panels/property_panel.cpp
    panels/property_panel.h
    panels/eraser_property_widget.h
    panels/eraser_property_widget.cpp
    panels/pencil_property_widget.h
    panels/pencil_property_widget.cpp
    panels/tool_panel.cpp
    panels/tool_panel.h
    panels/output_log_panel.h
    panels/output_log_panel.cpp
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
