!VIEWPORT_PRI {
CONFIG += VIEWPORT_PRI
INCLUDEPATH *= $$clean_path($$PWD/../)
include($$PWD/../ObjReader/ObjReader.pri)
HEADERS += \
	$$PWD/viewport.h \	
	$$PWD/camera.h \
	$$PWD/drawableobject.h \
        $$PWD/drawablemesh.h
SOURCES += \
	$$PWD/viewport.cpp \	
	$$PWD/camera.cpp \
	$$PWD/drawableobject.cpp \
        $$PWD/drawablemesh.cpp
        
# DISTFILES += \
#     $$PWD/FragmentShader.frag \
#     $$PWD/VertexShader.vert \
#     $$PWD/WireframeShader/FragmentShader.frag \
#     $$PWD/WireframeShader/VertexShader.vert

# RESOURCES += \
#     $$PWD/Viewport.qrc
}



