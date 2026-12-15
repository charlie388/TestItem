#ifndef FACTORY_FORMAT_H
#define FACTORY_FORMAT_H

#include <QtGlobal>
// #include <cstdint>

#define MAJOR_VERSION  0 // 0 debug 1 release
#define MINOR_VERSION  1
#define BUILD_VERSION  0

typedef enum{
    E_NONE     = 0,
    E_PASS     = 1,
    E_NG
}TEST_RESULT;

typedef enum{
    E_MANUAL,
    E_AUTO
}TEST_WAY;

#endif // FACTORY_FORMAT_H