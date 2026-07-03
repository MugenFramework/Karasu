#include <Karasu.h>
#include <Core.h>
#include <Config.h>

void KarasuInit(void) {
    Instance.Config.Transport.Host      = CONFIG_HOST;
    Instance.Config.Transport.Port      = CONFIG_PORT;
    Instance.Config.Transport.UserAgent = CONFIG_USER_AGENT;
    Instance.Config.Sleeping            = CONFIG_SLEEP;
    Instance.Session.AgentID            = RandomNumber32();
    Instance.Session.Connected          = FALSE;

    printf("[*] Karasu\n");
    printf("[*] AgentID     => %08x\n", Instance.Session.AgentID);
    printf("[*] Magic Value => %08x\n", KARASU_MAGIC_VALUE);
    printf("[*] Host        => %s:%d\n", CONFIG_HOST, CONFIG_PORT);
}

UINT32 RandomNumber32(void) {
    UINT32 value = 0;
    FILE*  f     = fopen("/dev/urandom", "rb");

    if (f) {
        if (fread(&value, sizeof(value), 1, f) != 1)
            value = 0;
        fclose(f);
    }

    if (value == 0)
        value = (UINT32)((unsigned long)getpid() ^ (unsigned long)time(NULL));

    return value;
}
