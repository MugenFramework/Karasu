#include <Karasu.h>
#include <Package.h>
#include <Transport.h>
#include <Config.h>

static void Int32ToBuffer(BYTE* buf, UINT32 val) {
    buf[0] = (val >> 24) & 0xFF;
    buf[1] = (val >> 16) & 0xFF;
    buf[2] = (val >>  8) & 0xFF;
    buf[3] = (val      ) & 0xFF;
}

void PackageAddInt32(PPACKAGE pkg, UINT32 val) {
    pkg->Buffer  = realloc(pkg->Buffer, pkg->Length + 4);
    Int32ToBuffer(pkg->Buffer + pkg->Length, val);
    pkg->Size     = pkg->Length;
    pkg->Length  += 4;
}

void PackageAddBytes(PPACKAGE pkg, BYTE* data, SIZE_T size) {
    PackageAddInt32(pkg, (UINT32)size);
    pkg->Buffer  = realloc(pkg->Buffer, pkg->Length + size);
    memcpy(pkg->Buffer + pkg->Length, data, size);
    pkg->Size     = pkg->Length;
    pkg->Length  += size;
}

PPACKAGE PackageCreate(UINT32 CommandID) {
    PPACKAGE pkg     = calloc(1, sizeof(PACKAGE));
    pkg->Buffer      = calloc(1, 1);
    pkg->Length      = 0;
    pkg->CommandID   = CommandID;
    pkg->Encrypt     = FALSE;

    PackageAddInt32(pkg, 0);                       /* SIZE placeholder */
    PackageAddInt32(pkg, KARASU_MAGIC_VALUE);      /* MAGIC            */
    PackageAddInt32(pkg, Instance.Session.AgentID);/* AGENT_ID         */
    PackageAddInt32(pkg, CommandID);               /* COMMAND_ID       */

    return pkg;
}

void PackageDestroy(PPACKAGE pkg) {
    if (!pkg) return;
    if (pkg->Buffer) {
        memset(pkg->Buffer, 0, pkg->Length);
        free(pkg->Buffer);
        pkg->Buffer = NULL;
    }
    memset(pkg, 0, sizeof(PACKAGE));
    free(pkg);
}

BOOL PackageTransmit(PPACKAGE pkg, PVOID* Response, PSIZE_T Size) {
    BOOL success = FALSE;

    if (!pkg) return FALSE;

    /* write final size into the first 4 bytes (total - size field itself) */
    Int32ToBuffer(pkg->Buffer, (UINT32)(pkg->Length - 4));

    if (TransportSend(pkg->Buffer, pkg->Length, Response, Size))
        success = TRUE;

    PackageDestroy(pkg);
    return success;
}
