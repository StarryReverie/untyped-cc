#ifndef COMPILER_SRC_LEXER_TOKEN_H_
#define COMPILER_SRC_LEXER_TOKEN_H_

#include <string>

namespace lexer {

enum class TokenType {
    KeywordInt,
    KeywordVoid,
    KeywordReturn,
    KeywordIf,
    KeywordElse,
    KeywordWhile,
    KeywordBreak,
    KeywordContinue,

    Identifier,
    IntConst,

    Assign,
    Plus,
    Minus,
    Star,
    Slash,
    Percent,
    Lt,
    Le,
    Gt,
    Ge,
    Eq,
    Ne,
    Amp,
    Pipe,
    Caret,
    And,
    Or,
    Bang,
    Tilde,

    Semi,
    Comma,
    LBrace,
    RBrace,
    LParen,
    RParen,

    Eof,
};

struct Token {
    TokenType type;
    std::string literal;
};

}  // namespace lexer

#endif  // COMPILER_SRC_LEXER_TOKEN_H_
