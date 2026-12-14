#include <stdio.h>
#include "zbtc/version.h"

int main(void)
{
    (void)printf("ZBTC node foundation %s (not a blockchain node yet)\n",
                 zbtc_version());
    return 0;
}
