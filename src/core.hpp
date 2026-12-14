#pragma once

#define MACRO_PP_OPERATOR_HASH_STRINGER_X(x) #x
#define INCLUDE_INDEX(x) MACRO_PP_OPERATOR_HASH_STRINGER_X(x/index.hpp)

#include <cstddef>
#include <cstdint>
#include <vector>
#include <utility>
#include "results.hpp"

template <typename T, typename N>
constexpr T s_c(N&& v) noexcept {
    return static_cast<T>(std::forward<N>(v));
}
template <typename T, typename N>
constexpr T r_c(N&& v) noexcept {
    return reinterpret_cast<T>(std::forward<N>(v));
}
template <typename T, typename N>
constexpr T c_c(N&& v) noexcept {
    return const_cast<T>(std::forward<N>(v));
}
template <typename T, typename N>
constexpr T d_c(N&& v) noexcept {
    return dynamic_cast<T>(std::forward<N>(v));
}