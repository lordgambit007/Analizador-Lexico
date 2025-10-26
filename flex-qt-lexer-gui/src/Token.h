#pragma once
#include <string>

namespace FlexQt {

enum TokenType {
    T_WHITESPACE = 0,
    T_IDENTIFIER,
    T_INT,
    T_FLOAT,
    T_STRING,
    T_CHAR,
    T_KW_IF, T_KW_ELSE, T_KW_WHILE, T_KW_FOR, T_KW_RETURN,
    T_KW_INT, T_KW_FLOAT, T_KW_BOOL, T_KW_VOID,
    T_OP_PLUS, T_OP_MINUS, T_OP_MUL, T_OP_DIV, T_OP_MOD,
    T_OP_ASSIGN, T_OP_EQ, T_OP_NEQ, T_OP_LT, T_OP_GT, T_OP_LE, T_OP_GE,
    T_OP_AND, T_OP_OR, T_OP_NOT,
    T_LPAREN, T_RPAREN, T_LBRACE, T_RBRACE, T_LBRACKET, T_RBRACKET,
    T_COMMA, T_SEMI, T_DOT,
    T_COMMENT_LINE, T_COMMENT_BLOCK,
    T_UNKNOWN, T_EOF
};

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;
};

inline const char* tokenTypeName(TokenType t) {
    switch (t) {
        case T_WHITESPACE: return "WHITESPACE";
        case T_IDENTIFIER: return "IDENTIFIER";
        case T_INT: return "INT";
        case T_FLOAT: return "FLOAT";
        case T_STRING: return "STRING";
        case T_CHAR: return "CHAR";
        case T_KW_IF: return "KW_IF";
        case T_KW_ELSE: return "KW_ELSE";
        case T_KW_WHILE: return "KW_WHILE";
        case T_KW_FOR: return "KW_FOR";
        case T_KW_RETURN: return "KW_RETURN";
        case T_KW_INT: return "KW_INT";
        case T_KW_FLOAT: return "KW_FLOAT";
        case T_KW_BOOL: return "KW_BOOL";
        case T_KW_VOID: return "KW_VOID";
        case T_OP_PLUS: return "PLUS";
        case T_OP_MINUS: return "MINUS";
        case T_OP_MUL: return "MUL";
        case T_OP_DIV: return "DIV";
        case T_OP_MOD: return "MOD";
        case T_OP_ASSIGN: return "ASSIGN";
        case T_OP_EQ: return "EQ";
        case T_OP_NEQ: return "NEQ";
        case T_OP_LT: return "LT";
        case T_OP_GT: return "GT";
        case T_OP_LE: return "LE";
        case T_OP_GE: return "GE";
        case T_OP_AND: return "AND";
        case T_OP_OR: return "OR";
        case T_OP_NOT: return "NOT";
        case T_LPAREN: return "LPAREN";
        case T_RPAREN: return "RPAREN";
        case T_LBRACE: return "LBRACE";
        case T_RBRACE: return "RBRACE";
        case T_LBRACKET: return "LBRACKET";
        case T_RBRACKET: return "RBRACKET";
        case T_COMMA: return "COMMA";
        case T_SEMI: return "SEMI";
        case T_DOT: return "DOT";
        case T_COMMENT_LINE: return "COMMENT_LINE";
        case T_COMMENT_BLOCK: return "COMMENT_BLOCK";
        case T_UNKNOWN: return "UNKNOWN";
        case T_EOF: return "EOF";
        default: return "?";
    }
}

} // namespace FlexQt
