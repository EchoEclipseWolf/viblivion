// glibc's <malloc.h> on macOS: the allocation functions, and malloc_usable_size as malloc_size.
#ifndef PORT_MACOS_MALLOC_H
#define PORT_MACOS_MALLOC_H

#include <stdlib.h>
#include <malloc/malloc.h>

#define malloc_usable_size(p) malloc_size(p)

#endif
