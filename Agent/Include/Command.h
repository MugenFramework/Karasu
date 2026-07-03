#ifndef COMMAND_H
#define COMMAND_H

#include <Karasu.h>
#include <Parser.h>

typedef struct {
    UINT32 ID;
    void (*Function)(PPARSER);
} KARASU_COMMAND;

void CommandDispatcher(void);
void CommandShell(PPARSER Parser);
void CommandUpload(PPARSER Parser);
void CommandDownload(PPARSER Parser);
void CommandExit(PPARSER Parser);

#endif
