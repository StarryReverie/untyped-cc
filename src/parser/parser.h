#ifndef COMPILER_SRC_PARSER_PARSER_H_
#define COMPILER_SRC_PARSER_PARSER_H_

#include "ast/mod.h"
#include "lexer/token.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace parser {

class ParseError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class Parser {
public:
    explicit Parser(std::vector<lexer::Token> tokens);

    auto parse() -> ast::Program;

private:
    std::vector<lexer::Token> tokens_;
    std::size_t pos_;

    auto peek() -> const lexer::Token&;
    auto advance() -> const lexer::Token&;
    auto expect(lexer::TokenType type) -> const lexer::Token&;
    auto match(lexer::TokenType type) -> bool;
    auto check(lexer::TokenType type) -> bool;

    auto parse_func_def() -> std::unique_ptr<ast::FuncDef>;
    auto parse_block() -> std::unique_ptr<ast::BlockStmt>;
    auto parse_statement() -> std::unique_ptr<ast::Stmt>;
    auto parse_var_decl() -> std::unique_ptr<ast::VarDeclStmt>;
    auto parse_if_stmt() -> std::unique_ptr<ast::IfStmt>;
    auto parse_while_stmt() -> std::unique_ptr<ast::WhileStmt>;
    auto parse_return_stmt() -> std::unique_ptr<ast::ReturnStmt>;

    auto parse_expression() -> std::unique_ptr<ast::Expr>;
    auto parse_logical_or() -> std::unique_ptr<ast::Expr>;
    auto parse_logical_and() -> std::unique_ptr<ast::Expr>;
    auto parse_bitwise_or() -> std::unique_ptr<ast::Expr>;
    auto parse_bitwise_xor() -> std::unique_ptr<ast::Expr>;
    auto parse_bitwise_and() -> std::unique_ptr<ast::Expr>;
    auto parse_equality() -> std::unique_ptr<ast::Expr>;
    auto parse_relational() -> std::unique_ptr<ast::Expr>;
    auto parse_additive() -> std::unique_ptr<ast::Expr>;
    auto parse_multiplicative() -> std::unique_ptr<ast::Expr>;
    auto parse_unary() -> std::unique_ptr<ast::Expr>;
    auto parse_primary() -> std::unique_ptr<ast::Expr>;
};

}  // namespace parser

#endif  // COMPILER_SRC_PARSER_PARSER_H_
