#ifndef EXCEPTIONS_HPP
#define EXCEPTIONS_HPP
#include <exception>
#include <string>

class LudoException : public std::exception {
    protected:
        std::string message;

    public:
        explicit LudoException(const std::string& msg) : message(msg) {}
        ~LudoException() noexcept override = default;
        const char* what() const noexcept override {
            return message.c_str();
        }
};

class InvalidMoveException : public LudoException {
public:
    explicit InvalidMoveException(const std::string& msg)
        : LudoException("Invalid move: " + msg) {}
};

class InvalidInputException : public LudoException {
public:
    explicit InvalidInputException(const std::string& msg)
        : LudoException("Invalid input: " + msg) {}
};

class FileException : public LudoException {
public:
    explicit FileException(const std::string& msg)
        : LudoException("File error: " + msg) {}
};

#endif
