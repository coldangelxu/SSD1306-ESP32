#pragma once
#include <stdexcept>
#include <string>
namespace js{
    class OledException : public std::runtime_error {
        public:
        explicit OledException(const std::string& message) : std::runtime_error(message){}
    };
    class OledInitException : public OledException {
        public:
        explicit OledInitException(const std::string& message) : OledException(message){}
    };
    class OledNotInitializedException : public OledException {
        public:
        explicit OledNotInitializedException(const std::string& message) : OledException(message){}
    };
    class OledOutOfBoundsException : public OledException {
        public:
        explicit OledOutOfBoundsException(const std::string& message) : OledException(message) {}
    };
    class OledInvalidArgumentException : public OledException {
        public:
        OledInvalidArgumentException(const std::string& message) : OledException(message) {}
    };
}
