QT += gui widgets opengl testlib
CONFIG += c++17 cmdline
include($$PWD/ObjReader/ObjReader.pri)
include($$PWD/ObjMeshTest/ObjMeshTest.pri)
include($$PWD/Viewport/Viewport.pri)
SOURCES += \
        main.cpp \
        mainwindow.cpp


HEADERS += \
    mainwindow.h

DISTFILES += \
    $$PWD/Viewport/FragmentShader.frag \
    $$PWD/Viewport/VertexShader.vert \
    $$PWD/Viewport/WireframeShader/FragmentShader.frag \
    $$PWD/Viewport/WireframeShader/VertexShader.vert

