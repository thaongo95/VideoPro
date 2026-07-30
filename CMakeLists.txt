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
        LeftTools.qml
        RightTools.qml
        RESOURCES assets/icons/almond.png assets/icons/ankh.png assets/icons/ant.png assets/icons/avocado.png assets/icons/axe.png assets/icons/axedown.png assets/icons/back-button.png assets/icons/bee.png assets/icons/beehive.png assets/icons/butterfly.png assets/icons/chinese-symbol.png assets/icons/christian.png assets/icons/circlePlus.png assets/icons/cow.png assets/icons/creek.png assets/icons/dog.png assets/icons/dowanlod.png assets/icons/enso.png assets/icons/falcon.png assets/icons/flamingo.png assets/icons/frog.png assets/icons/fruits.png assets/icons/gelt.png assets/icons/grape.png assets/icons/hamsa.png assets/icons/hand-saw.png assets/icons/horse.png assets/icons/iceberg.png assets/icons/infinite.png assets/icons/knife.png assets/icons/moon.png assets/icons/mountain.png assets/icons/next-button.png assets/icons/olive.png assets/icons/papaya.png assets/icons/parrot.png assets/icons/peace-symbol.png assets/icons/peace.png assets/icons/peacebol.png assets/icons/pelican.png assets/icons/perspective.png assets/icons/pineapple.png assets/icons/radiation.png assets/icons/repeat.png assets/icons/rhino.png assets/icons/right-arrowhead.png assets/icons/secateurs.png assets/icons/snowflake.png assets/icons/star.png assets/icons/strawberry.png assets/icons/sword.png assets/icons/symbol.png assets/icons/tomato.png assets/icons/tree.png assets/icons/triskelion.png assets/icons/trowel.png assets/icons/watermelon.png assets/icons/whale.png assets/icons/world.png assets/images/aerial.png assets/images/cards.jpg assets/images/clock.png assets/images/drone.png assets/images/generalized_hough_image.jpg assets/images/generalized_hough_mini_image.jpg assets/images/generalized_hough_mini_template.jpg assets/images/generalized_hough_template.jpg assets/images/home.png assets/images/lambo.png assets/images/letter-p.png assets/images/letter-r.png assets/images/letter-y.png assets/images/list-white.png assets/images/location-marker-white.png assets/images/log-file-white.png assets/images/measure-white.png assets/images/output.jpg assets/images/paper-plane-white.png assets/images/paper.jpg assets/images/placeholder.png assets/images/road.png assets/images/satellite.png assets/images/shape_.jpg assets/images/shapes.png assets/images/side.jpg assets/images/sodo.png assets/images/speed.png assets/images/sudoku.png assets/images/temperature.png assets/images/test.png assets/images/video-player-white.png
        QML_FILES left_tools/CutVideo.qml
        QML_FILES left_tools/MergeVideo.qml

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
