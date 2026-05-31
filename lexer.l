%{
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void appendLex(const char* type, const char* text);
%}

%option noyywrap
%option yylineno

DIGIT       [0-9]
LETTER      [a-zA-Z_]
ID          {LETTER}({LETTER}|{DIGIT})*
NUMBER      {DIGIT}+

%%

[ \t\r]+            ; 
\n                  ; 

"int"               { 
                        appendLex("KEYWORD", yytext); 
                        yylval.treeVal.code_str = strdup(yytext);
                        return INT; 
                    }
"float"             { 
                        appendLex("KEYWORD", yytext); 
                        yylval.treeVal.code_str = strdup(yytext);
                        return FLOAT; 
                    }
"char"              { 
                        appendLex("KEYWORD", yytext); 
                        yylval.treeVal.code_str = strdup(yytext);
                        return CHAR; 
                    }
"if"                { appendLex("KEYWORD", yytext); return IF; }
"else"              { appendLex("KEYWORD", yytext); return ELSE; }
"while"             { appendLex("KEYWORD", yytext); return WHILE; }
"for"               { appendLex("KEYWORD", yytext); return FOR; }
"return"            { appendLex("KEYWORD", yytext); return RETURN; }
"main"              { appendLex("KEYWORD", yytext); return MAIN; }

"="                 { appendLex("ASSIGN", yytext); return ASSIGN; }
"+"                 { appendLex("OPERATOR", yytext); return PLUS; }
"-"                 { appendLex("OPERATOR", yytext); return MINUS; }
"*"                 { appendLex("OPERATOR", yytext); return MUL; }
"/"                 { appendLex("OPERATOR", yytext); return DIV; }
"%"                 { appendLex("OPERATOR", yytext); return MOD; }

">"                 { appendLex("RELOP", yytext); return GT; }
"<"                 { appendLex("RELOP", yytext); return LT; }
">="                { appendLex("RELOP", yytext); return GE; }
"<="                { appendLex("RELOP", yytext); return LE; }
"=="                { appendLex("RELOP", yytext); return EQ; }
"!="                { appendLex("RELOP", yytext); return NE; }

";"                 { appendLex("SEMICOLON", yytext); return SEMICOLON; }
","                 { appendLex("COMMA", yytext); return COMMA; }
"("                 { appendLex("LPAREN", yytext); return LPAREN; }
")"                 { appendLex("RPAREN", yytext); return RPAREN; }
"{"                 { appendLex("LBRACE", yytext); return LBRACE; }
"}"                 { appendLex("RBRACE", yytext); return RBRACE; }

{NUMBER}            { 
                        yylval.intVal = atoi(yytext); 
                        appendLex("NUMBER", yytext); 
                        return NUMBER; 
                    }

{ID}                { 
                        yylval.strVal = strdup(yytext); 
                        appendLex("IDENTIFIER", yytext); 
                        return ID; 
                    }

"//".* ; 
"/*"([^*]|\*+[^*/])*\*+"/" ; 

.                   { printf("LEXICAL ERROR at line %d : Invalid token %s\n", yylineno, yytext); }

%%