#include <Karasu.h>
#include <Core.h>
#include <Transport.h>
#include <Command.h>

INSTANCE Instance = {0};

int main(void) {
    KarasuInit();

    do {
        if (!Instance.Session.Connected) {
            if (TransportInit())
                CommandDispatcher();
        }
        sleep((unsigned int)Instance.Config.Sleeping);
    } while (1);

    return 0;
}
