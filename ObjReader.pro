QT += gui widgets opengl testlib
CONFIG += c++17 cmdline

SOURCES += \
        main.cpp \
        objmesh.cpp \
        objmeshtools.cpp \
        objmeshtest.cpp \
        viewport/camera.cpp \
        viewport/drawablemesh.cpp \
        viewport/drawableobject.cpp \
        viewport/drawablewireframe.cpp \
        viewport/mainwindow.cpp \
        viewport/viewport.cpp


HEADERS += \
    objmesh.h \
    objmeshtools.h \
    objmeshtest.h \
    viewport/camera.h \
    viewport/drawablemesh.h \
    viewport/drawableobject.h \
    viewport/drawablewireframe.h \
    viewport/mainwindow.h \
    viewport/viewport.h

DISTFILES += \
    viewport/FragmentShader.frag \
    viewport/VertexShader.vert \
    viewport/WireframeShader/FragmentShader.frag \
    viewport/WireframeShader/VertexShader.vert

