//
// Created by user on 09.03.2026.
//

#ifndef LAB1_LEXRECOGNIZER_H
#define LAB1_LEXRECOGNIZER_H

#include "recognizer.h"
#include <map>
#include <string>

#ifndef __FLEX_LEXER_H
#include <FlexLexer.h>
#endif

struct LexerData {
    std::string serverName;
    bool error = false;
    bool success = false;
};

class MyFlexLexer : public yyFlexLexer {
    public:
    LexerData data;
    MyFlexLexer() : yyFlexLexer() {}
    virtual int yylex() override;
};

class LexRecognizer : public IRecognizer {
private:
    std::map<std::string, int> stats;
    MyFlexLexer* lexer = nullptr;
public:
    LexRecognizer();
    ~LexRecognizer() override;

    bool processString(const std::string &input) override;
    [[nodiscard]] std::map<std::string, int> getStatistics() const override;
    void resetStatistics() override;
};


#endif //LAB1_LEXRECOGNIZER_H