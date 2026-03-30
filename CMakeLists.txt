cmake_minimum_required(VERSION 3.16)

project(OPC-UA VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_PREFIX_PATH "C:/Qt/6.10.1/mingw_64")

find_package(Qt6 REQUIRED COMPONENTS OpcUa Quick)

qt_standard_project_setup(REQUIRES 6.8)

qt_add_executable(appOPC-UA
    main.cpp
)

qt_add_qml_module(appOPC-UA
    URI OPCUA
    VERSION 1.0
    QML_FILES
        Main.qml
        SOURCES
        opcuaclient.h opcuaclient.cpp
        nodebrowser.h nodebrowser.cpp
        nodereader.h nodereader.cpp
        SOURCES opcuaclient.h opcuaclient.cpp
        SOURCES nodebrowser.h nodebrowser.cpp
        SOURCES nodereader.h nodereader.cpp
        SOURCES sessionmanager.h sessionmanager.cpp
        SOURCES opcuamanager.h opcuamanager.cpp
        SOURCES nodewriter.h nodewriter.cpp
        SOURCES nodemonitor.h nodemonitor.cpp
        SOURCES treenode.h treenode.cpp
        SOURCES treenodemodel.h treenodemodel.cpp
        SOURCES flattreemodel.h flattreemodel.cpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appOPC-UA PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appOPC-UA
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appOPC-UA
    PRIVATE Qt6::Quick Qt6::OpcUa
)

include(GNUInstallDirs)
install(TARGETS appOPC-UA
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
