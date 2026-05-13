#include <catch2/catch_test_macros.hpp>

#include "ast/mod.h"

#include <memory>
#include <vector>
#include <utility>

using std::unique_ptr;
using std::vector;

TEST_CASE("ConstExpr and IdentExpr", "[ast]") {
    auto c = std::make_unique<ast::ConstExpr>(42);
    REQUIRE(c->get_value() == 42);

    auto id = std::make_unique<ast::IdentExpr>("x");
    REQUIRE(id->get_name() == "x");
}

TEST_CASE("BinaryExpr and UnaryExpr", "[ast]") {
    auto bin = std::make_unique<ast::BinaryExpr>(
        lexer::TokenType::Plus,
        std::make_unique<ast::ConstExpr>(1),
        std::make_unique<ast::ConstExpr>(2));
    REQUIRE(bin->get_op() == lexer::TokenType::Plus);

    auto un = std::make_unique<ast::UnaryExpr>(
        lexer::TokenType::Minus,
        std::make_unique<ast::ConstExpr>(1));
    REQUIRE(un->get_op() == lexer::TokenType::Minus);
}

TEST_CASE("CallExpr", "[ast]") {
    vector<unique_ptr<ast::Expr>> args;
    args.push_back(std::make_unique<ast::ConstExpr>(0));
    auto call = std::make_unique<ast::CallExpr>("println_int", std::move(args));
    REQUIRE(call->get_callee() == "println_int");
    REQUIRE(call->get_args().size() == 1);
}

TEST_CASE("VarDeclStmt", "[ast]") {
    vector<ast::VarDecl> decls;
    decls.push_back({"x", nullptr});
    decls.push_back({"y", std::make_unique<ast::ConstExpr>(10)});
    auto var_decl = std::make_unique<ast::VarDeclStmt>(std::move(decls));
    REQUIRE(var_decl->get_decls().size() == 2);
    REQUIRE(var_decl->get_decls()[0].init == nullptr);
    REQUIRE(var_decl->get_decls()[1].init != nullptr);
}

TEST_CASE("AssignStmt, ReturnStmt, ExprStmt", "[ast]") {
    auto assign = std::make_unique<ast::AssignStmt>(
        "a", std::make_unique<ast::ConstExpr>(1));
    REQUIRE(assign->get_target() == "a");

    auto ret = std::make_unique<ast::ReturnStmt>(
        std::make_unique<ast::ConstExpr>(0));

    auto expr_stmt = std::make_unique<ast::ExprStmt>(
        std::make_unique<ast::ConstExpr>(99));
}

TEST_CASE("IfStmt with and without else", "[ast]") {
    auto if_no_else = std::make_unique<ast::IfStmt>(
        std::make_unique<ast::ConstExpr>(1),
        std::make_unique<ast::BlockStmt>(
            vector<unique_ptr<ast::Stmt>>{}),
        nullptr);
    REQUIRE(if_no_else->get_else() == nullptr);

    auto if_with_else = std::make_unique<ast::IfStmt>(
        std::make_unique<ast::ConstExpr>(0),
        std::make_unique<ast::BlockStmt>(
            vector<unique_ptr<ast::Stmt>>{}),
        std::make_unique<ast::BlockStmt>(
            vector<unique_ptr<ast::Stmt>>{}));
    REQUIRE(if_with_else->get_else() != nullptr);
}

TEST_CASE("WhileStmt with BreakStmt and ContinueStmt", "[ast]") {
    auto brk = std::make_unique<ast::BreakStmt>();
    auto cont = std::make_unique<ast::ContinueStmt>();

    vector<unique_ptr<ast::Stmt>> body_stmts;
    body_stmts.push_back(std::move(brk));
    body_stmts.push_back(std::move(cont));

    auto while_stmt = std::make_unique<ast::WhileStmt>(
        std::make_unique<ast::ConstExpr>(1),
        std::make_unique<ast::BlockStmt>(std::move(body_stmts)));
}

TEST_CASE("FuncDef and Program", "[ast]") {
    vector<unique_ptr<ast::Stmt>> func_body;
    func_body.push_back(std::make_unique<ast::ReturnStmt>(
        std::make_unique<ast::ConstExpr>(0)));

    auto func = std::make_unique<ast::FuncDef>(
        "int", "main",
        vector<std::string>{},
        std::make_unique<ast::BlockStmt>(std::move(func_body)));
    REQUIRE(func->get_name() == "main");
    REQUIRE(func->get_params().empty());

    vector<unique_ptr<ast::FuncDef>> funcs;
    funcs.push_back(std::move(func));

    auto prog = std::make_unique<ast::Program>(std::move(funcs));
    REQUIRE(prog->get_functions().size() == 1);
}
