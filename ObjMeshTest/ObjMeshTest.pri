!OBJMESHTEST_PRI {
CONFIG += OBJMESHTEST_PRI
INCLUDEPATH *= $$clean_path($$PWD/../)
include($$PWD/../ObjReader/ObjReader.pri)
HEADERS += \
        $$PWD/objmeshtest.h
SOURCES += \
	$$PWD/objmeshtest.cpp
}
