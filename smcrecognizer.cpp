//
// Created by user on 05.03.2026.
//

#include "smcrecognizer.h"
#include <iostream>
namespace SMC {
    SMCRecognizer::SMCRecognizer() : counter(0), currentChar(0) {
        _fsm = std::make_unique<RecognizerContext>(*this);
    }

    bool SMCRecognizer::processString(const std::string &input) {
        if (input.length() > 100 || input.empty()) { return false; }
        //resetStatistics();

        _fsm = std::make_unique<RecognizerContext>(*this);
        _fsm->enterStartState();

        currentServer.clear();
        counter = 0;
       // currentChar = 0;
        _hasError = false;

        for (char c : input) {
            currentChar = c;
            sendEvent(c);

            if (_hasError) return false;
        }

        _fsm->EOS();

        std::string finalState = _fsm->getState().getName();
        if (finalState.find("Accept") != std::string::npos) {
            stats[currentServer]++;
            return true;
        }
        return false;
    }

    void SMCRecognizer::sendEvent(char c) {
        if (c=='\n' || c == '\r') return;
        if (c == '\\') {
            _fsm->Backslash();
        }else if (c == '$') {
            _fsm->Dollar();
        } else if (std::isalpha(static_cast<unsigned char>(c))) {
            _fsm->Letter();
        } else if (std::isdigit(static_cast<unsigned char>(c))){
            _fsm->Digit();
        } else {
            _fsm->Unknown();
        }
    }

    void SMCRecognizer::addToServerName(char c) {
        currentServer += static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }

    std::map<std::string, int> SMCRecognizer::getStatistics() const {
        return stats;
    }

    void SMCRecognizer::resetStatistics() {
        stats.clear();
    }
}
