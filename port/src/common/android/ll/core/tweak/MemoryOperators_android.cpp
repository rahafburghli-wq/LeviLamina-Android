// Android's Bedrock::IMemoryAllocator is supplied by MemoryAllocator_android.cpp.
// Reuse that Bionic allocator for LeviLamina's global C++ allocation operators.
#define LL_MEMORY_OPERATORS
#include "ll/api/memory/MemoryOperators.h"
