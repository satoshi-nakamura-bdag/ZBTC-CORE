#include <stdio.h>
#include <string.h>

#include "zbtc/rpc/health_server.h"
#include "zbtc/version.h"

static void zbtc_print_usage(const char *program)
{
    (void)fprintf(stderr,
        "Usage: %s [--health-server [bind-address] [port] [allowed-origin]]\n",
        program);
}

int main(int argc, char **argv)
{
    if (argc >= 2 && strcmp(argv[1], "--health-server") == 0) {
        const char *bind_address = argc >= 3 ? argv[2] : "127.0.0.1";
        const char *port = argc >= 4 ? argv[3] : "18444";
        const char *allowed_origin = argc >= 5 ? argv[4] : NULL;

        if (argc > 5) {
            zbtc_print_usage(argv[0]);
            return 2;
        }
        (void)printf("ZBTC node foundation %s; chain state is not initialized.\n",
                     zbtc_version());
        if (!zbtc_health_server_run(bind_address, port, allowed_origin)) {
            return 1;
        }
        return 0;
    }

    if (argc != 1) {
        zbtc_print_usage(argv[0]);
        return 2;
    }

    (void)printf("ZBTC node foundation %s (not a blockchain node yet)\n",
                 zbtc_version());
    (void)printf("Read-only local health endpoint: zbtc-node --health-server\n");
    return 0;
}
