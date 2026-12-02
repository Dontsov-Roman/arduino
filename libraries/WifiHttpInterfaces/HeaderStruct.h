#ifndef HEADER_STRUCT_H
#define HEADER_STRUCT_H

#if ARDUINO >= 100
#include <Arduino.h>
#else
#include <WProgram.h>
#endif

struct HeaderStruct
{
    const char *name;
    const char *value;
};
#endif
