#include <Karasu.h>
#include <Parser.h>

void ParserNew(PPARSER parser, PVOID Buffer, UINT32 size) {
    if (!parser) return;

    parser->Original = malloc(size);
    memcpy(parser->Original, Buffer, size);
    parser->Buffer   = parser->Original;
    parser->Length   = size;
    parser->Size     = size;
    parser->Endian   = 0;  /* little-endian: teamserver sends LE */
}

INT32 ParserGetInt32(PPARSER parser) {
    INT32 val = 0;

    if (parser->Length < 4)
        return 0;

    memcpy(&val, parser->Buffer, 4);
    parser->Buffer += 4;
    parser->Length -= 4;

    if (parser->Endian)
        val = (INT32)__builtin_bswap32((UINT32)val);

    return val;
}

PCHAR ParserGetBytes(PPARSER parser, UINT32* size) {
    UINT32 length = 0;
    PCHAR  out    = NULL;

    if (parser->Length < 4)
        return NULL;

    memcpy(&length, parser->Buffer, 4);
    parser->Buffer += 4;

    if (parser->Endian)
        length = __builtin_bswap32(length);

    out             = (PCHAR)parser->Buffer;
    parser->Length -= 4;
    parser->Length -= length;
    parser->Buffer += length;

    if (size) *size = length;
    return out;
}

void ParserDestroy(PPARSER parser) {
    if (parser->Original) {
        memset(parser->Original, 0, parser->Size);
        free(parser->Original);
        parser->Original = NULL;
    }
}
