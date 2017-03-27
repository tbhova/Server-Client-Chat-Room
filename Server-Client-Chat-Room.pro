TEMPLATE = subdirs

SUBDIRS += clientSrc
SUBDIRS += serverSrc

CONFIG(debug, debug|release) {
    SUBDIRS += tests
}

CONFIG += c++11
