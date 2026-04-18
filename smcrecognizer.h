//
// Created by user on 05.03.2026.
//

#ifndef LAB1_SMCRECOGNIZER_H
#define LAB1_SMCRECOGNIZER_H

#include<string>
#include <map>
#include <memory>

#include"recognizer.h"
#include "../build/Recognizer_sm.h"


namespace SMC {
    class SMCRecognizer : public IRecognizer {
    private:
        friend class RecognizerContext;

        std::unique_ptr<RecognizerContext> _fsm;
        std::map<std::string, int> stats;

        std::string currentServer;
        char currentChar;
        int counter;

        void sendEvent(char c);

        bool _hasError = false;


    public:
        SMCRecognizer();
        ~SMCRecognizer() override = default;

        bool processString(const std::string &input) override;
        [[nodiscard]] std::map<std::string, int> getStatistics() const override;
        void resetStatistics() override;

        void incrementCounter() { counter++; }
        void resetCounter() { counter = 0; }
        void addToServerName(char c);

        [[nodiscard]] int getCounter() const { return counter;}
        [[nodiscard]] char getChar() const { return currentChar;}

        void setError() { _hasError = true; }
    };
}
#endif //LAB1_SMCRECOGNIZER_H