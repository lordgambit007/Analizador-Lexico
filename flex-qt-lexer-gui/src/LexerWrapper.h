#pragma once
#include <string>
#include <vector>
#include "Token.h"

namespace FlexQt {

class LexerWrapper {
public:
    // Scan a given string and return a vector of tokens (including whitespace and comments)
    static std::vector<Token> scan(const std::string& input);
};

// Global token sink for the Flex scanner to write into
extern std::vector<Token>* g_token_sink;

} // namespace FlexQt
