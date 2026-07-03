#ifndef PARSER_H
#define PARSER_H

#include <Karasu.h>

typedef struct {
    BYTE*  Original;
    BYTE*  Buffer;
    SIZE_T Length;
    SIZE_T Size;
    BOOL   Endian;  /* 0 = little-endian (default), 1 = big-endian */
} PARSER, *PPARSER;

void  ParserNew(PPARSER parser, PVOID Buffer, UINT32 size);
INT32 ParserGetInt32(PPARSER parser);
PCHAR ParserGetBytes(PPARSER parser, UINT32* size);
void  ParserDestroy(PPARSER parser);

#endif
