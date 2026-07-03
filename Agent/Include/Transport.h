#ifndef TRANSPORT_H
#define TRANSPORT_H

#include <Karasu.h>

BOOL TransportInit(void);
BOOL TransportSend(PVOID Data, SIZE_T Size, PVOID* RecvData, PSIZE_T RecvSize);

#endif
