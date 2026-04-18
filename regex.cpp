//
// Created by user on 04.03.2026.
//

#include "regex.h"

namespace Regex {
    bool RegexRecognizer::processString(const std::string &input) {
        if (input.length() > 100) return false;

        std::smatch matches;
        if (std::regex_match(input, matches, pattern)) {
            std::string serverName = matches[1].str();

            for (char &c : serverName) c = std::toupper(c);

            stats[serverName]++;
            return true;
        }
        return false;
    }

    std::map<std::string, int> RegexRecognizer::getStatistics() const {
        return stats;
    }

    void RegexRecognizer::resetStatistics() {
        stats.clear();
    }
}