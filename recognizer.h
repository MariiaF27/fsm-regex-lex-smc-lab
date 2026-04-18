//
// Created by user on 04.03.2026.
//

#ifndef LAB1_RECOGNIZER_H
#define LAB1_RECOGNIZER_H

#include <string>
#include <map>

class IRecognizer {
public:
    virtual ~IRecognizer() = default;

    virtual bool processString(const std::string& input) = 0;

    [[nodiscard]] virtual std::map<std::string, int> getStatistics() const = 0;

    virtual void resetStatistics() = 0;

};

#endif //LAB1_RECOGNIZER_H