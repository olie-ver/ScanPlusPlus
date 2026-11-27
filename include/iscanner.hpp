#pragma once

#ifndef SCANPP_INPUT_SCANNER
#define SCANPP_INPUT_SCANNER

#include "internal/data_structs.hpp"
#include "internal/check_type.hpp"

#include <iostream>

#include <istream>
#include <ios>
#include <string>

namespace scanpp {
    class iscanner {
        public:
            iscanner(std::istream& stream);

            void seekg(long long pos, std::ios::seekdir dir = std::ios::cur);

            size_t tellg();

            size_t size();

            void clear();

            //Doesn't make sense to have a swap method since this should only be used with std::cin
            // void swap(std::istream& stream);

            bool hasNext();
            bool hasPrev();

            //Doesn't make sense to have hasNext/PrevLine methods because every input is separated by the new line character
            //  so ergo, having a next or prev by definition means that you have a next or previous line
            // bool hasNextLine();
            // bool hasPrevLine();

            std::string getFirstLine();
            std::string getNextLine();
            std::string getPrevLine();
            std::string getLastLine();

            template <typename T>
            requires requires (T val) { std::is_fundamental_v<T>; } 
            bool nextIs(size_t base = 0) {
                if (!hasNext()) {
                    return false;
                }

                if (next.empty()) {
                    next = findNext(curPos);
                }

                return internal::getAs<T>(next.token, base).has_value();
            }

            template <typename T>
            requires requires (T val) { std::is_fundamental_v<T>; } 
            bool prevIs(size_t base = 0) {
                if (!hasPrev()) {
                    return false;
                }

                if (prev.empty()) {
                    prev = findPrev(curPos);
                }

                return internal::getAs<T>(prev.token, base).has_value();
            }

            template <typename T>
            requires requires (T val) { std::is_fundamental_v<T>; } 
            std::optional<T> getNextAs(size_t base = 0) {
                if (!hasNext()) {
                    return false;
                }

                if (next.empty()) {
                    next = findNext(curPos);
                }

                curPos = next.tokenEnd;
                tokenEnd = next.tokenEnd;
                tokenStart = next.tokenStart;

                std::optional<T> val = internal::getAs<T>(next.token, base);

                next.clear();
                prev.clear();
                
                return val;
            }

            template <typename T>
            requires requires (T val) { std::is_fundamental_v<T>; } 
            std::optional<T> getPrevAs(size_t base = 0) {
                if (!hasPrev()) {
                    return false;
                }

                if (prev.empty()) {
                    prev = findPrev(curPos);
                }

                curPos = prev.tokenStart;
                tokenStart = prev.tokenStart;
                tokenEnd = prev.tokenEnd;

                std::optional<T> val = internal::getAs<T>(prev.token, base);

                // std::cout << "VAL HAS VALUE: " << val.has_value() << std::endl;
                // std::cout << "VAL: " << *val << std::endl;

                next.clear();
                prev.clear();

                return val;
            }

            bool hasFirstChar();
            bool hasNextChar();
            bool hasPrevChar();
            bool hasLastChar();

            std::optional<char> getFirstChar();
            std::optional<char> getNextChar();
            std::optional<char> getPrevChar();
            std::optional<char> getLastChar();

            bool hasFirstUChar();
            bool hasNextUChar();
            bool hasPrevUChar();
            bool hasLastUChar();

            std::optional<unsigned char> getFirstUChar();
            std::optional<unsigned char> getNextUChar();
            std::optional<unsigned char> getPrevUChar();
            std::optional<unsigned char> getLastUChar();

            // bool hasNextBool();
            // bool hasPrevBool();

            // std::optional<bool> getNextBool();
            // std::optional<bool> getPrevBool();

            // bool hasNextShort(int base = 0);
            // bool hasPrevShort(int base = 0);

            // std::optional<short> getNextShort(int base = 0);
            // std::optional<short> getPrevShort(int base = 0);

            // bool hasNextUShort(int base = 0);
            // bool hasPrevUShort(int base = 0);

            // std::optional<unsigned short> getNextUShort(int base = 0);
            // std::optional<unsigned short> getPrevUShort(int base = 0);

            // bool hasNextInt(int base = 0);
            // bool hasPrevInt(int base = 0);

            // std::optional<int> getNextInt(int base = 0);
            // std::optional<int> getPrevInt(int base = 0);

            // bool hasNextUInt(int base = 0);
            // bool hasPrevUInt(int base = 0);

            // std::optional<unsigned int> getNextUInt(int base = 0);
            // std::optional<unsigned int> getPrevUInt(int base = 0);

            // bool hasNextLong(int base = 0);
            // bool hasPrevLong(int base = 0);

            // std::optional<long> getNextLong(int base = 0);
            // std::optional<long> getPrevLong(int base = 0);

            // bool hasNextULong(int base = 0);
            // bool hasPrevULong(int base = 0);

            // std::optional<unsigned long> getNextULong(int base = 0);
            // std::optional<unsigned long> getPrevULong(int base = 0);

            // bool hasNextLongLong(int base = 0);
            // bool hasPrevLongLong(int base = 0);

            // std::optional<long long> getNextLongLong(int base = 0);
            // std::optional<long long> getPrevLongLong(int base = 0);

            // bool hasNextULongLong(int base = 0);
            // bool hasPrevULongLong(int base = 0);

            // std::optional<unsigned long long> getNextULongLong(int base = 0);
            // std::optional<unsigned long long> getPrevULongLong(int base = 0);

            // bool hasNextFloat();
            // bool hasPrevFloat();

            // std::optional<float> getNextFloat();
            // std::optional<float> getPrevFloat();

            // bool hasNextDouble();
            // bool hasPrevDouble();

            // std::optional<double> getNextDouble();
            // std::optional<double> getPrevDouble();

            // bool hasNextLongDouble();
            // bool hasPrevLongDouble();

            // std::optional<long double> getNextLongDouble();
            // std::optional<long double> getPrevLongDouble();

            std::string getFirst();

            std::string peekFirst();

            std::string getNext();

            std::string peekNext();

            std::string getLast();

            std::string peekLast();

            std::string getPrev();

            std::string peekPrev();

        private:
            internal::Token findNext(long long from);
            internal::Token findPrev(long long from);

            std::reference_wrapper<std::istream> stream;
            std::string buffer;

            bool readForward = true;

            size_t tokenStart = 0;
            size_t tokenEnd = 0;

            long long curPos;

            internal::Token next;
            internal::Token prev;
    };
}

#endif