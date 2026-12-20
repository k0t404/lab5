#include "console.h"

#include <stdio.h>
#include <stdlib.h>

typedef void (*Symbol)(void);

#ifdef _WIN32
#include <windows.h>
typedef HMODULE Library;

static const char *const paths[] = {".\\liblab5_impl1.dll", ".\\liblab5_impl2.dll"};

static Library open_library(const char *path)
{
    return LoadLibraryA(path);
}

static Symbol find_symbol(Library library, const char *name)
{
    return (Symbol)GetProcAddress(library, name);
}

static int close_library(Library library)
{
    if (!FreeLibrary(library)) {
        fprintf(stderr, "FreeLibrary failed: %lu\n", GetLastError());
        return 0;
    }
    return 1;
}
#else
#include <dlfcn.h>
#include <string.h>
typedef void *Library;

static const char *const paths[] = {"./liblab5_impl1.so", "./liblab5_impl2.so"};

static Library open_library(const char *path)
{
    return dlopen(path, RTLD_NOW | RTLD_LOCAL);
}

static Symbol find_symbol(Library library, const char *name)
{
    void *address = dlsym(library, name);
    Symbol symbol;
    memcpy(&symbol, &address, sizeof(symbol));
    return symbol;
}

static int close_library(Library library)
{
    if (dlclose(library) != 0) {
        fprintf(stderr, "dlclose: %s\n", dlerror());
        return 0;
    }
    return 1;
}
#endif

static Library active_library;
static int active_index;

static int load_implementation(int index, struct Contract *contract)
{
    Library library = open_library(paths[index]);
    if (!library) {
        fprintf(stderr, "Cannot load library: %s\n", paths[index]);
        return 0;
    }

    GcfFunction gcf = (GcfFunction)find_symbol(library, "GCF");
    SortFunction sort = (SortFunction)find_symbol(library, "Sort");
    if (!gcf || !sort) {
        fprintf(stderr, "GCF or Sort is missing in %s\n", paths[index]);
        close_library(library);
        return 0;
    }

    if (active_library && !close_library(active_library)) {
        close_library(library);
        return 0;
    }
    active_library = library;
    active_index = index;
    *contract = (struct Contract){gcf, sort};
    return 1;
}

static void switch_library(struct Contract *contract)
{
    if (load_implementation(1 - active_index, contract)) {
        printf("Implementation %d\n", active_index + 1);
    }
}

int main(void)
{
    struct Contract contract;
    if (!load_implementation(0, &contract)) {
        return EXIT_FAILURE;
    }

    int result = run_console(&contract, switch_library);
    return close_library(active_library) ? result : EXIT_FAILURE;
}
