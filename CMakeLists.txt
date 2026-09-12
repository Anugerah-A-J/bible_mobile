set(CMAKE_EXPORT_COMPILE_COMMANDS 1)
cmake_minimum_required(VERSION 3.19)
project(bible_mobile LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Sql)

qt_standard_project_setup()

set(CMAKE_AUTORCC ON)

qt_add_executable(bible_mobile
    WIN32 MACOSX_BUNDLE
    application.qrc
    main.cpp
    bible.h bible.cpp
    rich_text_button.h rich_text_button.cpp
    book_widget.h book_widget.cpp
    numpad_widget.h numpad_widget.cpp
    chapter_widget.h chapter_widget.cpp
    verse_widget.h verse_widget.cpp
    # word_widget.h word_widget.cpp
    loader.h loader.cpp
)

target_link_libraries(bible_mobile
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt6::Sql
)

install(TARGETS bible_mobile
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET bible_mobile
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
