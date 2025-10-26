#include "LexerWrapper.h"
#include "Token.h"

#include <string>
#include <vector>
#include <memory>
#include <sstream>

// *** CLAVE PARA EVITAR 'multiple definition of yywrap' ***
// Incluimos SOLO la declaración de yyFlexLexer aquí.
// La definición completa (incluye yywrap) queda en lexer.yy.cpp.
#define YY_FLEX_LEXER_DECL_ONLY 1
#include "FlexLexer.h"   // encontrado vía ${CMAKE_CURRENT_BINARY_DIR}

namespace FlexQt {

std::vector<Token>* g_token_sink = nullptr;

// Declaraciones 'extern' de los contadores definidos en lexer.l
extern int g_line;
extern int g_column;

std::vector<Token> LexerWrapper::scan(const std::string& input) {
    std::vector<Token> tokens;
    g_token_sink = &tokens;

    std::istringstream iss(input);
    yyFlexLexer scanner(&iss, nullptr);  // clase estándar del escáner C++

    // Reiniciar posición
    g_line = 1;
    g_column = 1;

    // Ejecutar
    scanner.yylex();

    g_token_sink = nullptr;
    return tokens;
}

} // namespace FlexQt
