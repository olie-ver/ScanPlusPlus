#pragma once

#ifndef SCANPP_SSCANNER_H
#define SCANPP_SSCANNER_H

#include "internal/base.hpp"

#include <string>

namespace scanpp {
    class sscanner : public internal::scanner_base<sscanner> {
        friend class internal::scanner_base<sscanner>;

        public:
            inline explicit sscanner(std::string_view view) : buffer(view) { reset(); };
            inline explicit sscanner() { reset(); }

            inline void swap(std::string_view view) {
                buffer = view;
                reset();
            }

            inline size_t size() const { return buffer.size(); }

        private:
            inline char charAt(size_t pos) { return buffer[pos]; }
            inline std::string stringFrom(size_t begin, size_t end) { return std::string(buffer.begin() + begin, buffer.begin() + end); }
            std::string buffer;
    };
}

#endif