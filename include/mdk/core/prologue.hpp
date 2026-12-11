#pragma once

// GCC Optimization Prevention Begin
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC push_options
#pragma GCC optimize ("no-tree-loop-distribute-patterns")
#endif

// Clang Optimization Prevention Begin
#if !defined(__GNUC__)  && defined(__clang__)
#pragma clang optimize off
#endif