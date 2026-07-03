#ifndef KARASU_H
#define KARASU_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <time.h>

typedef uint8_t   BYTE;
typedef uint8_t*  PBYTE;
typedef uint16_t  UINT16;
typedef uint32_t  UINT32;
typedef int32_t   INT32;
typedef uint64_t  UINT64;
typedef uint8_t   BOOL;
typedef void*     PVOID;
typedef void**    PPVOID;
typedef char*     PCHAR;
typedef size_t    SIZE_T;
typedef size_t*   PSIZE_T;
typedef ssize_t   SSIZE_T;

#define TRUE  1
#define FALSE 0

#define COMMAND_REGISTER  0x100
#define COMMAND_GET_JOB   0x101
#define COMMAND_NO_JOB    0x102
#define COMMAND_SHELL     0x152
#define COMMAND_UPLOAD    0x153
#define COMMAND_DOWNLOAD  0x154
#define COMMAND_EXIT      0x155
#define COMMAND_OUTPUT    0x200

typedef struct {
    struct {
        char* Host;
        int   Port;
        char* UserAgent;
    } Transport;
    int Sleeping;
} CONFIG;

typedef struct {
    UINT32 AgentID;
    BOOL   Connected;
} SESSION;

typedef struct {
    CONFIG  Config;
    SESSION Session;
} INSTANCE;

extern INSTANCE Instance;

#endif
