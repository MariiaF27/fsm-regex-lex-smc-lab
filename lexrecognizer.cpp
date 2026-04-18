//
// Created by user on 09.03.2026.
//

#include "lexrecognizer.h"
#include "FlexLexer.h"
#include <sstream>

LexRecognizer::LexRecognizer() {
    lexer = new MyFlexLexer();
}

LexRecognizer::~LexRecognizer() {
    delete lexer;
}

bool LexRecognizer::processString(const std::string &input) {
    if (input.length() > 100 ) return false;

    delete lexer;
    lexer = new MyFlexLexer();
    lexer->data = { "", false, false };

    std::istringstream iss(input);

    lexer->yyrestart(&iss);

    lexer->yylex();

    if (!lexer->data.error && lexer->data.success) {
        stats[lexer->data.serverName]++;
        return true;
    }
    return false;
}

std::map<std::string, int> LexRecognizer::getStatistics() const {
    return stats;
}

void LexRecognizer::resetStatistics() {
    stats.clear();
}






