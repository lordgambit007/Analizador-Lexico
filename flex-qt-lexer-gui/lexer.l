%option c++
%option noyywrap
%option nodefault

%{
#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include "Token.h"

/* --- Alinear símbolos con el wrapper --- */
namespace FlexQt {
  // Definiciones reales (con storage) en el namespace correcto
  int g_line   = 1;
  int g_column = 1;
  // g_token_sink NO se define aquí: solo se declara; su definición está en LexerWrapper.cpp
  extern std::vector<Token>* g_token_sink;
}

// Para escribir EMIT(T_*) y usar g_* sin calificar en este .l
using namespace FlexQt;

/* Helper para emitir tokens y avanzar columna */
static void push_token(TokenType t, const std::string& lexeme) {
  if (g_token_sink) g_token_sink->push_back(Token{t, lexeme, g_line, g_column});
  g_column += (int)lexeme.size();
}
#define EMIT(tok) do { push_token(tok, YYText()); } while(0)
%}

/* Macros */
BLANK    [ \t\r]+
DIGIT    [0-9]
IDSTART  [A-Za-z_]
IDCONT   [A-Za-z0-9_]
INT      {DIGIT}+
EXP      ([eE][+-]?{DIGIT}+)
FLOAT    ({DIGIT}+"."{DIGIT}*|{DIGIT}*"."{DIGIT}+){EXP}?
STRING   \"([^\\\n]|\\.)*\"
CHAR     \'([^\\\n]|\\.)\'
CMTLINE  \/\/[^\n]*
CMTBLK   \/\*([^*]|\*+[^*/])*\*+\/

%%

{BLANK}               { EMIT(T_WHITESPACE); }
\n    { EMIT(T_WHITESPACE); g_line++; g_column = 1; }

"if"                  { EMIT(T_KW_IF); }
"else"                { EMIT(T_KW_ELSE); }
"while"               { EMIT(T_KW_WHILE); }
"for"                 { EMIT(T_KW_FOR); }
"return"              { EMIT(T_KW_RETURN); }
"int"                 { EMIT(T_KW_INT); }
"float"               { EMIT(T_KW_FLOAT); }
"bool"                { EMIT(T_KW_BOOL); }
"void"                { EMIT(T_KW_VOID); }

"=="                  { EMIT(T_OP_EQ); }
"!="                  { EMIT(T_OP_NEQ); }
"<="                  { EMIT(T_OP_LE); }
">="                  { EMIT(T_OP_GE); }
"&&"                  { EMIT(T_OP_AND); }
"||"                  { EMIT(T_OP_OR); }
"!"                   { EMIT(T_OP_NOT); }
"="                   { EMIT(T_OP_ASSIGN); }
"<"                   { EMIT(T_OP_LT); }
">"                   { EMIT(T_OP_GT); }
"+"                   { EMIT(T_OP_PLUS); }
"-"                   { EMIT(T_OP_MINUS); }
"*"                   { EMIT(T_OP_MUL); }
"/"                   { EMIT(T_OP_DIV); }
"%"                   { EMIT(T_OP_MOD); }

"("                   { EMIT(T_LPAREN); }
")"                   { EMIT(T_RPAREN); }
"{"                   { EMIT(T_LBRACE); }
"}"                   { EMIT(T_RBRACE); }
"["                   { EMIT(T_LBRACKET); }
"]"                   { EMIT(T_RBRACKET); }
","                   { EMIT(T_COMMA); }
";"                   { EMIT(T_SEMI); }
"."                   { EMIT(T_DOT); }

{CMTLINE}             { EMIT(T_COMMENT_LINE); }
{CMTBLK}              { EMIT(T_COMMENT_BLOCK); }

{FLOAT}               { EMIT(T_FLOAT); }
{INT}                 { EMIT(T_INT); }
{STRING}              { EMIT(T_STRING); }
{CHAR}                { EMIT(T_CHAR); }
{IDSTART}{IDCONT}*    { EMIT(T_IDENTIFIER); }

.                     { EMIT(T_UNKNOWN); }

<<EOF>>               { EMIT(T_EOF); return 0; }

%%
