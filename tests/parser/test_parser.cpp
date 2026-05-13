#include "test_helpers.h"

TEST_CASE("parse simple main function", "[parser][smoke]") {
    auto prog = parse_program("int main() { return 0; }");

    REQUIRE(prog.get_functions().size() == 1);
    auto& func = prog.get_functions()[0];
    REQUIRE(func->get_name() == "main");
    REQUIRE(func->get_return_type() == "int");
    REQUIRE(func->get_params().empty());

    auto& body = func->get_body();
    REQUIRE(body.get_stmts().size() == 1);
}

TEST_CASE("parse void function", "[parser][smoke]") {
    auto prog = parse_program("void foo() { return 0; }");

    REQUIRE(prog.get_functions().size() == 1);
    auto& func = prog.get_functions()[0];
    REQUIRE(func->get_name() == "foo");
    REQUIRE(func->get_return_type() == "void");
}

TEST_CASE("parse function with params", "[parser][smoke]") {
    auto prog = parse_program("int sum(int n) { return n; }");

    auto& func = prog.get_functions()[0];
    REQUIRE(func->get_params().size() == 1);
    REQUIRE(func->get_params()[0] == "n");
}

TEST_CASE("parse function with multiple params", "[parser][smoke]") {
    auto prog = parse_program("int add(int a, int b) { return a; }");

    auto& func = prog.get_functions()[0];
    REQUIRE(func->get_params().size() == 2);
    REQUIRE(func->get_params()[0] == "a");
    REQUIRE(func->get_params()[1] == "b");
}

TEST_CASE("parse multiple functions", "[parser][smoke]") {
    auto source =
        "int sum(int n) { return n; }\n"
        "int main() { return 0; }\n";
    auto prog = parse_program(source);
    REQUIRE(prog.get_functions().size() == 2);
    REQUIRE(prog.get_functions()[0]->get_name() == "sum");
    REQUIRE(prog.get_functions()[1]->get_name() == "main");
}

TEST_CASE("parse const expression", "[parser][smoke]") {
    auto prog = parse_single_func("return 42;");
    auto& val = dynamic_cast<const ast::ConstExpr&>(get_return_value(prog));
    REQUIRE(val.get_value() == 42);
}

TEST_CASE("parse identifier expression", "[parser][smoke]") {
    auto prog = parse_single_func("return x;");
    auto& val = dynamic_cast<const ast::IdentExpr&>(get_return_value(prog));
    REQUIRE(val.get_name() == "x");
}

TEST_CASE("parse var decl without init", "[parser][smoke]") {
    auto prog = parse_single_func("int a;");
    auto& decl = dynamic_cast<const ast::VarDeclStmt&>(get_first_stmt(prog));
    REQUIRE(decl.get_decls().size() == 1);
    REQUIRE(decl.get_decls()[0].name == "a");
    REQUIRE(decl.get_decls()[0].init == nullptr);
}

TEST_CASE("parse assignment", "[parser][smoke]") {
    auto prog = parse_single_func("a = 5;");
    auto& assign = dynamic_cast<const ast::AssignStmt&>(get_first_stmt(prog));
    REQUIRE(assign.get_target() == "a");
    auto& val = dynamic_cast<const ast::ConstExpr&>(assign.get_value());
    REQUIRE(val.get_value() == 5);
}

TEST_CASE("parse if without else", "[parser][smoke]") {
    auto prog = parse_single_func("if (a) { return 1; }");
    auto& if_stmt = dynamic_cast<const ast::IfStmt&>(get_first_stmt(prog));
    REQUIRE(if_stmt.get_else() == nullptr);
}

TEST_CASE("parse if with else", "[parser][smoke]") {
    auto prog = parse_single_func(
        "if (a) { return 1; } else { return 0; }");
    auto& if_stmt = dynamic_cast<const ast::IfStmt&>(get_first_stmt(prog));
    REQUIRE(if_stmt.get_else() != nullptr);
}

TEST_CASE("parse while", "[parser][smoke]") {
    auto prog = parse_single_func("while (i < 10) { i = i + 1; }");
    auto& wh = dynamic_cast<const ast::WhileStmt&>(get_first_stmt(prog));
    auto& cond = dynamic_cast<const ast::BinaryExpr&>(wh.get_condition());
    REQUIRE(cond.get_op() == lexer::TokenType::Lt);
}

TEST_CASE("parse break and continue", "[parser][smoke]") {
    auto prog = parse_single_func("while (1) { break; continue; }");
    auto& wh = dynamic_cast<const ast::WhileStmt&>(get_first_stmt(prog));
    auto& body = dynamic_cast<const ast::BlockStmt&>(wh.get_body());
    REQUIRE(body.get_stmts().size() == 2);
    auto& brk = dynamic_cast<const ast::BreakStmt&>(*body.get_stmts()[0]);
    (void)brk;
    auto& cont = dynamic_cast<const ast::ContinueStmt&>(
        *body.get_stmts()[1]);
    (void)cont;
}
