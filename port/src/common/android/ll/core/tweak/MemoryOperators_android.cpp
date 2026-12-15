// Android's Bedrock::IMemoryAllocator is supplied by MemoryAllocator_android.cpp.
// Reuse that Bionic allocator for LeviLamina's global C++ allocation operators.
// The upstream operator header assumes Windows' compiler-predefine path has
// already supplied LL_NOTHROW_ALLOCATOR and that the Bedrock precompiled
// header has already included GSL. Android needs both made explicit here.
#include <gsl/gsl>

#ifndef LL_NOTHROW_ALLOCATOR
#define LL_NOTHROW_ALLOCATOR
#endif

#define LL_MEMORY_OPERATORS
#include "ll/api/memory/MemoryOperators.h"
