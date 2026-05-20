#ifndef LR3_EXCEPTIONS_H
#define LR3_EXCEPTIONS_H

#include <stdexcept>
#include <string>

class LabException : public std::runtime_error {
public:
    explicit LabException(const std::string& message)
        : std::runtime_error(message) {}
};

class InvalidArgumentException : public std::invalid_argument {
public:
    explicit InvalidArgumentException(const std::string& message)
        : std::invalid_argument(message) {}
};

class IndexOutOfRangeException : public std::out_of_range {
public:
    explicit IndexOutOfRangeException(const std::string& message)
        : std::out_of_range(message) {}
};

class EmptyContainerException : public std::out_of_range {
public:
    explicit EmptyContainerException(const std::string& message)
        : std::out_of_range(message) {}
};

class DimensionMismatchException : public std::invalid_argument {
public:
    explicit DimensionMismatchException(const std::string& message)
        : std::invalid_argument(message) {}
};

#endif
