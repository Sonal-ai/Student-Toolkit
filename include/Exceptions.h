// Exceptions.h
#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H
#include <stdexcept>
#include <string>
using namespace std;

struct TimetableException : public runtime_error {
    using runtime_error::runtime_error;
};

struct ConflictException : public TimetableException {
    using TimetableException::TimetableException;
};

struct FileException : public TimetableException {
    using TimetableException::TimetableException;
};

#endif
