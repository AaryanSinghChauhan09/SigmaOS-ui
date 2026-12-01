#pragma once

#if defined(SIGMAOS_WIDGETS_BUILDING)
#define SIGMAOS_EXPORT __attribute__((visibility("default")))
#else
#define SIGMAOS_EXPORT
#endif
