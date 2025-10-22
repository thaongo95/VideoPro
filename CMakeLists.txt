cmake_minimum_required(VERSION 3.16)

project(videoPro VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Quick)
find_package(OpenCV REQUIRED)

qt_standard_project_setup(REQUIRES 6.5)



set(SOURCES
    main.cpp
    videohandler.cpp
    imageprovider.cpp
    detector.cpp
)

set(HEADERS
    videohandler.h
    imageprovider.h
    detector.h
)
qt_add_executable(appvideoPro
    ${SOURCES}
    ${HEADERS}
)
qt_add_qml_module(appvideoPro
    URI videoPro
    VERSION 1.0
    QML_FILES
        Main.qml

)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appvideoPro PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appvideoPro
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)


target_include_directories(appvideoPro PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(appvideoPro
    PRIVATE Qt6::Quick ${OpenCV_LIBS}
)
include(GNUInstallDirs)
install(TARGETS appvideoPro
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
file(COPY ${CMAKE_SOURCE_DIR}/models DESTINATION ${CMAKE_BINARY_DIR})
