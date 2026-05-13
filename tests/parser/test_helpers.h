#ifndef COMPILER_TESTS_PARSER_TEST_HELPERS_H_
#define COMPILER_TESTS_PARSER_TEST_HELPERS_H_

#include <catch2/catch_test_macros.hpp>

#include "lexer/mod.h"
#include "parser/mod.h"

#include <memory>
#include <string>
#include <utility>
#include <vector>

using lexer::tokenize;
using parser::ParseError;
using parser::Parser;

inline auto parse_program(const std::string& source) -> ast::Program {
    auto tokens = tokenize(source);
    return Parser(std::move(tokens)).parse();
}

inline auto parse_single_func(const std::string& body) -> ast::Program {
    auto source = "int main() { " + body + " }";
    return parse_program(source);
}

inline auto get_main_body(const ast::Program& prog)
    -> const ast::BlockStmt& {
    REQUIRE(prog.get_functions().size() >= 1);
    return prog.get_functions()[0]->get_body();
}

inline auto get_first_stmt(const ast::Program& prog)
    -> const ast::Stmt& {
    auto& body = get_main_body(prog);
    REQUIRE(body.get_stmts().size() >= 1);
    return *body.get_stmts()[0];
}

inline auto get_return_value(const ast::Program& prog)
    -> const ast::Expr& {
    auto& stmt = get_first_stmt(prog);
    auto& ret = dynamic_cast<const ast::ReturnStmt&>(stmt);
    return ret.get_value();
}

#endif  // COMPILER_TESTS_PARSER_TEST_HELPERS_H_
