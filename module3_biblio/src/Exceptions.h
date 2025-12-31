#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>

class BibliothequeException : public std::runtime_error {
public:
    explicit BibliothequeException(const std::string& message)
        : std::runtime_error(message) {}
};

class DonneeInvalideException : public BibliothequeException {
public:
    explicit DonneeInvalideException(const std::string& message)
        : BibliothequeException(message) {}
};

class CommandeInvalideException : public BibliothequeException {
public:
    explicit CommandeInvalideException(const std::string& message)
        : BibliothequeException(message) {}
};

#endif // EXCEPTIONS_H
