#include <catch2/catch_test_macros.hpp>

#include "lexer/mod.h"

#include <stdexcept>
#include <string>
#include <vector>

using lexer::Token;
using lexer::TokenType;
using lexer::tokenize;

namespace {

auto single_token(const std::string& source) -> Token {
    auto tokens = tokenize(source);
    REQUIRE(tokens.size() >= 1);
    return tokens[0];
}

auto token_types(const std::string& source) -> std::vector<TokenType> {
    auto tokens = tokenize(source);
    std::vector<TokenType> types;
    types.reserve(tokens.size());
    for (const auto& t : tokens) {
        types.push_back(t.type);
    }
    return types;
}

void check_keyword(const std::string& word, TokenType expected) {
    auto tokens = tokenize(word);
    REQUIRE(tokens.size() == 2);
    REQUIRE(tokens[0].type == expected);
    REQUIRE(tokens[0].literal == word);
    REQUIRE(tokens[1].type == TokenType::Eof);
}

void check_single_op(const std::string& input, TokenType expected) {
    auto t = single_token(input);
    REQUIRE(t.type == expected);
    REQUIRE(t.literal == input);
}

}  // namespace

TEST_CASE("empty input produces only Eof", "[lexer]") {
    auto tokens = tokenize("");
    REQUIRE(tokens.size() == 1);
    REQUIRE(tokens[0].type == TokenType::Eof);
    REQUIRE(tokens[0].literal.empty());
}

TEST_CASE("keywords are recognized", "[lexer]") {
    check_keyword("int", TokenType::KeywordInt);
    check_keyword("void", TokenType::KeywordVoid);
    check_keyword("return", TokenType::KeywordReturn);
    check_keyword("if", TokenType::KeywordIf);
    check_keyword("else", TokenType::KeywordElse);
    check_keyword("while", TokenType::KeywordWhile);
    check_keyword("break", TokenType::KeywordBreak);
    check_keyword("continue", TokenType::KeywordContinue);
}

TEST_CASE("identifiers", "[lexer]") {
    SECTION("simple identifier") {
        auto t = single_token("foo");
        REQUIRE(t.type == TokenType::Identifier);
        REQUIRE(t.literal == "foo");
    }
    SECTION("with underscore") {
        auto t = single_token("_bar");
        REQUIRE(t.type == TokenType::Identifier);
        REQUIRE(t.literal == "_bar");
    }
    SECTION("with digits") {
        auto t = single_token("x1");
        REQUIRE(t.type == TokenType::Identifier);
        REQUIRE(t.literal == "x1");
    }
    SECTION("main is an identifier not a keyword") {
        auto t = single_token("main");
        REQUIRE(t.type == TokenType::Identifier);
        REQUIRE(t.literal == "main");
    }
    SECTION("println_int is an identifier") {
        auto t = single_token("println_int");
        REQUIRE(t.type == TokenType::Identifier);
        REQUIRE(t.literal == "println_int");
    }
}

TEST_CASE("integer constants", "[lexer]") {
    SECTION("zero") {
        auto t = single_token("0");
        REQUIRE(t.type == TokenType::IntConst);
        REQUIRE(t.literal == "0");
    }
    SECTION("positive") {
        auto t = single_token("12345");
        REQUIRE(t.type == TokenType::IntConst);
        REQUIRE(t.literal == "12345");
    }
    SECTION("large number") {
        auto t = single_token("114514");
        REQUIRE(t.type == TokenType::IntConst);
        REQUIRE(t.literal == "114514");
    }
}

TEST_CASE("two-character operators", "[lexer]") {
    check_single_op("<=", TokenType::Le);
    check_single_op(">=", TokenType::Ge);
    check_single_op("==", TokenType::Eq);
    check_single_op("!=", TokenType::Ne);
    check_single_op("&&", TokenType::And);
    check_single_op("||", TokenType::Or);
}

TEST_CASE("single-character operators and punctuation", "[lexer]") {
    check_single_op("=", TokenType::Assign);
    check_single_op("+", TokenType::Plus);
    check_single_op("-", TokenType::Minus);
    check_single_op("*", TokenType::Star);
    check_single_op("/", TokenType::Slash);
    check_single_op("%", TokenType::Percent);
    check_single_op("<", TokenType::Lt);
    check_single_op(">", TokenType::Gt);
    check_single_op("!", TokenType::Bang);
    check_single_op("&", TokenType::Amp);
    check_single_op("|", TokenType::Pipe);
    check_single_op("^", TokenType::Caret);
    check_single_op("~", TokenType::Tilde);
    check_single_op(";", TokenType::Semi);
    check_single_op(",", TokenType::Comma);
    check_single_op("{", TokenType::LBrace);
    check_single_op("}", TokenType::RBrace);
    check_single_op("(", TokenType::LParen);
    check_single_op(")", TokenType::RParen);
}

TEST_CASE("whitespace handling", "[lexer]") {
    SECTION("multiple spaces") {
        auto types = token_types("  int   a  ");
        std::vector<TokenType> expected = {
            TokenType::KeywordInt, TokenType::Identifier, TokenType::Eof,
        };
        REQUIRE(types == expected);
    }
    SECTION("tabs and newlines") {
        auto types = token_types("\tint\n\ta\n");
        std::vector<TokenType> expected = {
            TokenType::KeywordInt, TokenType::Identifier, TokenType::Eof,
        };
        REQUIRE(types == expected);
    }
    SECTION("mixed whitespace") {
        auto types = token_types("  \t\n  int\t \n a \t ");
        std::vector<TokenType> expected = {
            TokenType::KeywordInt, TokenType::Identifier, TokenType::Eof,
        };
        REQUIRE(types == expected);
    }
}

TEST_CASE("no whitespace between tokens", "[lexer]") {
    auto types = token_types("a=1+2;");
    std::vector<TokenType> expected = {
        TokenType::Identifier,
        TokenType::Assign,
        TokenType::IntConst,
        TokenType::Plus,
        TokenType::IntConst,
        TokenType::Semi,
        TokenType::Eof,
    };
    REQUIRE(types == expected);

    auto tokens = tokenize("a=1+2;");
    REQUIRE(tokens[0].literal == "a");
    REQUIRE(tokens[2].literal == "1");
    REQUIRE(tokens[4].literal == "2");
}

TEST_CASE("two-char vs single-char disambiguation", "[lexer]") {
    SECTION("<= not < and =") {
        auto types = token_types("<=");
        REQUIRE(types.size() == 2);
        REQUIRE(types[0] == TokenType::Le);
    }
    SECTION("< = are separate") {
        auto types = token_types("< =");
        REQUIRE(types.size() == 3);
        REQUIRE(types[0] == TokenType::Lt);
        REQUIRE(types[1] == TokenType::Assign);
    }
    SECTION("== not two =") {
        auto types = token_types("==");
        REQUIRE(types.size() == 2);
        REQUIRE(types[0] == TokenType::Eq);
    }
    SECTION("!= as Ne") {
        auto types = token_types("!=");
        REQUIRE(types.size() == 2);
        REQUIRE(types[0] == TokenType::Ne);
    }
    SECTION("! alone is Bang") {
        auto t = single_token("!");
        REQUIRE(t.type == TokenType::Bang);
    }
    SECTION("&& as And") {
        auto types = token_types("&&");
        REQUIRE(types.size() == 2);
        REQUIRE(types[0] == TokenType::And);
    }
    SECTION("& alone is Amp") {
        auto t = single_token("&");
        REQUIRE(t.type == TokenType::Amp);
    }
    SECTION("|| as Or") {
        auto types = token_types("||");
        REQUIRE(types.size() == 2);
        REQUIRE(types[0] == TokenType::Or);
    }
    SECTION("| alone is Pipe") {
        auto t = single_token("|");
        REQUIRE(t.type == TokenType::Pipe);
    }
}

TEST_CASE("complete program tokenization", "[lexer]") {
    auto tokens = tokenize(
        "int main() {\n"
        "    int a = 123, b = 431;\n"
        "    if (a <= b) {\n"
        "        println_int(a);\n"
        "    }\n"
        "    println_int(b);\n"
        "    return 0;\n"
        "}\n"
    );

    std::vector<TokenType> expected_types = {
        TokenType::KeywordInt,  TokenType::Identifier,
        TokenType::LParen,      TokenType::RParen,
        TokenType::LBrace,
        TokenType::KeywordInt,  TokenType::Identifier,
        TokenType::Assign,      TokenType::IntConst,
        TokenType::Comma,       TokenType::Identifier,
        TokenType::Assign,      TokenType::IntConst,
        TokenType::Semi,
        TokenType::KeywordIf,
        TokenType::LParen,      TokenType::Identifier,
        TokenType::Le,          TokenType::Identifier,
        TokenType::RParen,
        TokenType::LBrace,
        TokenType::Identifier,
        TokenType::LParen,      TokenType::Identifier,
        TokenType::RParen,      TokenType::Semi,
        TokenType::RBrace,
        TokenType::Identifier,
        TokenType::LParen,      TokenType::Identifier,
        TokenType::RParen,      TokenType::Semi,
        TokenType::KeywordReturn, TokenType::IntConst,
        TokenType::Semi,
        TokenType::RBrace,
        TokenType::Eof,
    };

    REQUIRE(tokens.size() == expected_types.size());
    for (std::size_t i = 0; i < tokens.size(); ++i) {
        REQUIRE(tokens[i].type == expected_types[i]);
    }

    REQUIRE(tokens[1].literal == "main");
    REQUIRE(tokens[8].literal == "123");
    REQUIRE(tokens[12].literal == "431");
    REQUIRE(tokens[17].literal == "<=");
    REQUIRE(tokens[21].literal == "println_int");
}

TEST_CASE("invalid character throws", "[lexer]") {
    REQUIRE_THROWS_AS(tokenize("@"), std::runtime_error);
    REQUIRE_THROWS_AS(tokenize("$"), std::runtime_error);
    REQUIRE_THROWS_AS(tokenize("int @"), std::runtime_error);
}

TEST_CASE("all operators used in expressions", "[lexer]") {
    auto types = token_types("a + b - c * d / e % f");
    std::vector<TokenType> expected = {
        TokenType::Identifier, TokenType::Plus,
        TokenType::Identifier, TokenType::Minus,
        TokenType::Identifier, TokenType::Star,
        TokenType::Identifier, TokenType::Slash,
        TokenType::Identifier, TokenType::Percent,
        TokenType::Identifier, TokenType::Eof,
    };
    REQUIRE(types == expected);

    types = token_types("a < b <= c > d >= e == f != g");
    expected = {
        TokenType::Identifier, TokenType::Lt,    TokenType::Identifier,
        TokenType::Le,         TokenType::Identifier,
        TokenType::Gt,         TokenType::Identifier,
        TokenType::Ge,         TokenType::Identifier,
        TokenType::Eq,         TokenType::Identifier,
        TokenType::Ne,         TokenType::Identifier,
        TokenType::Eof,
    };
    REQUIRE(types == expected);

    types = token_types("a & b | c ^ d && e || f");
    expected = {
        TokenType::Identifier, TokenType::Amp,   TokenType::Identifier,
        TokenType::Pipe,       TokenType::Identifier,
        TokenType::Caret,      TokenType::Identifier,
        TokenType::And,        TokenType::Identifier,
        TokenType::Or,         TokenType::Identifier,
        TokenType::Eof,
    };
    REQUIRE(types == expected);

    types = token_types("-a !b ~c");
    expected = {
        TokenType::Minus,      TokenType::Identifier,
        TokenType::Bang,       TokenType::Identifier,
        TokenType::Tilde,      TokenType::Identifier,
        TokenType::Eof,
    };
    REQUIRE(types == expected);
}
