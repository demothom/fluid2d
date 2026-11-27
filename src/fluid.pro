#-------------------------------------------------
#
# Project created by QtCreator 2012-06-27T11:15:41
#
#-------------------------------------------------

QT       += core gui opengl

TARGET = fluid
TEMPLATE = app


SOURCES += main.cpp\
        mainwindow.cpp \
    glwidget.cpp

HEADERS  += mainwindow.h \
    glwidget.h

RESOURCES += \
    fluid.qrc

OTHER_FILES += \
    display.frag \
    advection.frag \
    force.frag \
    jacobi.frag \
    divergence.frag \
    subtractgradient.frag \
    boundary.frag \
    velocity.frag \
    velocity.vert \
    quad.vert

LIBS += glew32.lib
