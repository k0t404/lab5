#ifndef CONSOLE_H
#define CONSOLE_H

#include "contracts.h"

struct Contract {
    GcfFunction gcf;
    SortFunction sort;
};

int run_console(struct Contract *contract, void (*switch_library)(struct Contract *));

#endif
