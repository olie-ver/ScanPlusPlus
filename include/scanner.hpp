#pragma once

#ifndef SCANPP_SCANNER_H
#define SCANPP_SCANNER_H

#include "internal/base.hpp"

namespace scanpp {
    template <typename T>
    concept scanner = std::derived_from<std::remove_cvref_t<T>,
        internal::scanner_base<std::remove_cvref_t<T>>
    >;
}

#endif