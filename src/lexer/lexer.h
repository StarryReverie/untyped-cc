#ifndef COMPILER_SRC_LEXER_LEXER_H_
#define COMPILER_SRC_LEXER_LEXER_H_

#include "lexer/token.h"

#include <string>
#include <vector>

namespace lexer {

auto tokenize(const std::string& source) -> std::vector<Token>;

}  // namespace lexer

#endif  // COMPILER_SRC_LEXER_LEXER_H_
