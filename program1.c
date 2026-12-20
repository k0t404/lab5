#include "console.h"

#include <stddef.h>

int main(void)
{
    struct Contract contract = {GCF, Sort};
    return run_console(&contract, NULL);
}
