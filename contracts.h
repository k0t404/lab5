#ifndef CONTRACTS_H
#define CONTRACTS_H

#if defined(_WIN32) && defined(BUILD_LIBRARY)
#define CONTRACT_API __declspec(dllexport)
#elif defined(_WIN32) && defined(LINK_LIBRARY)
#define CONTRACT_API __declspec(dllimport)
#else
#define CONTRACT_API
#endif

CONTRACT_API int GCF(int A, int B);
CONTRACT_API int *Sort(int *array);

typedef int (*GcfFunction)(int, int);
typedef int *(*SortFunction)(int *);

#endif
