//
// Created by user on 04.03.2026.
//

#ifndef LAB1_REGEX_H
#define LAB1_REGEX_H

#include <iostream>
#include "recognizer.h"
#include <regex>
namespace Regex {
    class RegexRecognizer : public IRecognizer{
    private:
        std::map<std::string, int> stats;
        const std::regex pattern{
            R"(^\\\\([A-Za-z][A-Za-z0-9]{0,14})\\([A-Za-z0-9]{1,32}|[A-Za-z0-9]{0,31}\$)(?:\\[A-Za-z0-9]{1,32})*\\?$)",
            std::regex_constants::optimize
        };
    public:
        bool processString(const std::string &input) override;

        std::map<std::string, int> getStatistics() const override;

        void resetStatistics() override;

    };
}

#endif //LAB1_REGEX_H