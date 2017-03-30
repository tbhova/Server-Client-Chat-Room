TEMPLATE = subdirs

SUBDIRS += clientSrc
SUBDIRS += serverSrc

CONFIG(debug, debug|release) {
    SUBDIRS += tests
}

CONFIG(release) {
    CONFIG += static
}

CONFIG += c++11
