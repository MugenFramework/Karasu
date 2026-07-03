#ifndef PACKAGE_H
#define PACKAGE_H

#include <Karasu.h>

typedef struct {
    BYTE*  Buffer;
    SIZE_T Length;
    SIZE_T Size;
    UINT32 CommandID;
    BOOL   Encrypt;
} PACKAGE, *PPACKAGE;

PPACKAGE PackageCreate(UINT32 CommandID);
void     PackageAddInt32(PPACKAGE Package, UINT32 value);
void     PackageAddBytes(PPACKAGE Package, BYTE* Data, SIZE_T Size);
void     PackageDestroy(PPACKAGE Package);
BOOL     PackageTransmit(PPACKAGE Package, PVOID* Response, PSIZE_T Size);

#endif
