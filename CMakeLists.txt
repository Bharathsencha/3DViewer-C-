cmake_minimum_required(VERSION 3.20)
project(3DViewer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    OpenGL
    OpenGLWidgets
)

# Find OpenGL
find_package(OpenGL REQUIRED)

# Add OpenNURBS subdirectory
add_subdirectory(lib/opennurbs)

# Source files
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp

    # Resources
    resources/resources.qrc

    # Library
    src/library/libraryitem.cpp
    src/library/librarymanager.cpp

    # Dashboard
    src/dashboard/dashboardwidget.cpp
    src/dashboard/flowlayout.cpp

    # Viewer
    src/viewer/mesh.cpp
    src/viewer/camera.cpp
    src/viewer/glviewport.cpp
    src/viewer/toolbar.cpp
    src/viewer/viewerwidget.cpp

    # Sidebar
    src/sidebar/filetreemodel.cpp
    src/sidebar/sidebarwidget.cpp

    # UI Components
    src/ui/breadcrumb.cpp
    src/ui/confirmdialog.cpp
    src/ui/inputdialog.cpp

    # Model Loaders
    src/models/stlloader.cpp
    src/models/3dmloader.cpp
)

set(HEADERS
    src/mainwindow.h

    src/library/libraryitem.h
    src/library/librarymanager.h

    src/dashboard/dashboardwidget.h

    src/viewer/mesh.h
    src/viewer/camera.h
    src/viewer/glviewport.h
    src/viewer/toolbar.h
    src/viewer/viewerwidget.h

    src/sidebar/filetreemodel.h
    src/sidebar/sidebarwidget.h

    src/ui/breadcrumb.h
    src/ui/confirmdialog.h

    src/models/modelloader.h
    src/models/stlloader.h
    src/models/3dmloader.h
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/opennurbs
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    OpenGL::GL
    OpenGL::GLU
    OpenNURBS
)

# Install
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)
