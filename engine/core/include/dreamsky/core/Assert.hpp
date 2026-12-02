#pragma once

#include "dreamsky/core/Log.hpp"

#define DREAMSKY_STRINGIFY_IMPL(x) #x
#define DREAMSKY_STRINGIFY(x) DREAMSKY_STRINGIFY_IMPL(x)

#define DREAMSKY_ASSERT(cond)                                                   \
    do {                                                                        \
        if (!(cond)) {                                                          \
            ::dreamsky::log_error("Assertion failed: ", #cond, " at ",          \
                                  __FILE__, ":", DREAMSKY_STRINGIFY(__LINE__)); \
            ::abort();                                                          \
        }                                                                       \
    } while (0)
