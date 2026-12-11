#pragma once

// GCC Optimization Prevention End
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC pop_options
#endif

// Clang Optimization Prevention End
#if !defined(__GNUC__) && defined(__clang__)
#pragma clang optimize on
#endif