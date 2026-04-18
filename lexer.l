%{
#include "lexrecognizer.h"
#include <cctype>

#undef YY_DECL
#define YY_DECL int MyFlexLexer::yylex()
%}

%option c++
%option yyclass="MyFlexLexer"
%option noyywrap
%option nounput
%option noinput
%option stack

%x SERVER_FIRST SERVER RESOURCE RESOURCE_DOLLAR PATH_START PATH

%%

<INITIAL>"\\\\" {
    BEGIN(SERVER_FIRST);
}

<INITIAL>.|\n {
    data.error = true;
    yyterminate();
}

<SERVER_FIRST>[A-Za-z] {
    data.serverName = (char)toupper((unsigned char)yytext[0]);
    BEGIN(SERVER);
}

<SERVER_FIRST>[0-9] {
    data.error = true;
    yyterminate();
}

<SERVER>[A-Za-z0-9] {
    if (data.serverName.length() < 15) {
        data.serverName += (char) toupper((unsigned char)yytext[0]);
    } else {
        data.error = true;
        yyterminate();
    }
}

<SERVER>"\\" {
    BEGIN(RESOURCE);
}

<SERVER>. {
    data.error = true;
    yyterminate();
}

<RESOURCE>[A-Za-z0-9] {
    if(yyleng <= 32)
        yymore();
    else {
        data.error = true;
        yyterminate();
    }
}

<RESOURCE>"$" {
    if (yyleng <=32){
        yymore();
        BEGIN(RESOURCE_DOLLAR);
    } else {
        data.error = true;
        yyterminate();
    }
}

<RESOURCE>"\\" {
    BEGIN(PATH_START);
}

<RESOURCE><<EOF>> {
    data.success = true;
    yyterminate();
}

<RESOURCE>. {
    data.error = true;
    yyterminate();
}


<RESOURCE_DOLLAR>"\\" {
    BEGIN(PATH_START);
}

<RESOURCE_DOLLAR><<EOF>> {
    data.success = true;
    yyterminate();
}

<RESOURCE_DOLLAR>. {
    data.error = true;
    yyterminate();
}


<PATH_START>[A-Za-z0-9] {
    yymore();
    BEGIN(PATH);
}

<PATH_START><<EOF>> {
    data.success = true;
    yyterminate();
}

<PATH_START>. {
    data.error = true;
    yyterminate();
}

<PATH>[A-Za-z0-9] {
    if(yyleng <=32)
        yymore();
    else{
        data.error = true;
        yyterminate();
    }
}

<PATH>"\\" {
    BEGIN(PATH_START);
}

<PATH><<EOF>> {
    data.success = true;
    yyterminate();
}

<PATH>. {
    data.error = true;
    yyterminate();
}

<*>.|\n {
    data.error = true;
    yyterminate();
}

%%

