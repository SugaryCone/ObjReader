!OBJREADER_PRI {
CONFIG += OBJREADER_PRI
INCLUDEPATH *= $$clean_path($$PWD/../)

HEADERS += \
	$$PWD/objmesh.h \
	$$PWD/objmeshtools.h
SOURCES += \
	$$PWD/objmesh.cpp \
	$$PWD/objmeshtools.cpp
}
