#include "lexer/lexer.h"

#include <cctype>
#include <stdexcept>
#include <unordered_map>

namespace lexer {
namespace {

auto is_space(char c) -> bool {
    return std::isspace(static_cast<unsigned char>(c)) != 0;
}

auto is_digit(char c) -> bool {
    return std::isdigit(static_cast<unsigned char>(c)) != 0;
}

auto is_ident_start(char c) -> bool {
    return std::isalpha(static_cast<unsigned char>(c)) != 0 || c == '_';
}

auto is_ident_char(char c) -> bool {
    return std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_';
}

auto match_two_char(char c, char next) -> TokenType {
    if (c == '<' && next == '=') return TokenType::Le;
    if (c == '>' && next == '=') return TokenType::Ge;
    if (c == '=' && next == '=') return TokenType::Eq;
    if (c == '!' && next == '=') return TokenType::Ne;
    if (c == '&' && next == '&') return TokenType::And;
    if (c == '|' && next == '|') return TokenType::Or;
    return TokenType::Eof;
}

auto match_single_char(char c) -> TokenType {
    switch (c) {
        case '=': return TokenType::Assign;
        case '<': return TokenType::Lt;
        case '>': return TokenType::Gt;
        case '!': return TokenType::Bang;
        case '+': return TokenType::Plus;
        case '-': return TokenType::Minus;
        case '*': return TokenType::Star;
        case '/': return TokenType::Slash;
        case '%': return TokenType::Percent;
        case '&': return TokenType::Amp;
        case '|': return TokenType::Pipe;
        case '^': return TokenType::Caret;
        case '~': return TokenType::Tilde;
        case ';': return TokenType::Semi;
        case ',': return TokenType::Comma;
        case '{': return TokenType::LBrace;
        case '}': return TokenType::RBrace;
        case '(': return TokenType::LParen;
        case ')': return TokenType::RParen;
        default:  return TokenType::Eof;
    }
}

auto lookup_keyword(const std::string& word) -> TokenType {
    static const std::unordered_map<std::string, TokenType> keywords = {
        {"int",      TokenType::KeywordInt},
        {"void",     TokenType::KeywordVoid},
        {"return",   TokenType::KeywordReturn},
        {"if",       TokenType::KeywordIf},
        {"else",     TokenType::KeywordElse},
        {"while",    TokenType::KeywordWhile},
        {"break",    TokenType::KeywordBreak},
        {"continue", TokenType::KeywordContinue},
    };
    auto it = keywords.find(word);
    if (it != keywords.end()) {
        return it->second;
    }
    return TokenType::Identifier;
}

}  // namespace

auto tokenize(const std::string& source) -> std::vector<Token> {
    std::vector<Token> tokens;
    std::size_t pos = 0;

    while (pos < source.size()) {
        char c = source[pos];

        if (is_space(c)) {
            ++pos;
            continue;
        }

        if (pos + 1 < source.size()) {
            TokenType tt = match_two_char(c, source[pos + 1]);
            if (tt != TokenType::Eof) {
                tokens.push_back({tt, source.substr(pos, 2)});
                pos += 2;
                continue;
            }
        }

        TokenType st = match_single_char(c);
        if (st != TokenType::Eof) {
            tokens.push_back({st, source.substr(pos, 1)});
            ++pos;
            continue;
        }

        if (is_digit(c)) {
            std::size_t start = pos;
            while (pos < source.size() && is_digit(source[pos])) {
                ++pos;
            }
            tokens.push_back({TokenType::IntConst, source.substr(start, pos - start)});
            continue;
        }

        if (is_ident_start(c)) {
            std::size_t start = pos;
            while (pos < source.size() && is_ident_char(source[pos])) {
                ++pos;
            }
            std::string word = source.substr(start, pos - start);
            tokens.push_back({lookup_keyword(word), word});
            continue;
        }

        throw std::runtime_error(
            std::string("lexer error: unexpected character '") + c + "'");
    }

    tokens.push_back({TokenType::Eof, ""});
    return tokens;
}

}  // namespace lexer
