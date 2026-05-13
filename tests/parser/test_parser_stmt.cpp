#include "test_helpers.h"

TEST_CASE("var decl: single without init", "[parser][stmt]") {
    auto prog = parse_single_func("int a;");
    auto& decl = dynamic_cast<const ast::VarDeclStmt&>(get_first_stmt(prog));
    REQUIRE(decl.get_decls().size() == 1);
    REQUIRE(decl.get_decls()[0].name == "a");
    REQUIRE(decl.get_decls()[0].init == nullptr);
}

TEST_CASE("var decl: single with init", "[parser][stmt]") {
    auto prog = parse_single_func("int a = 42;");
    auto& decl = dynamic_cast<const ast::VarDeclStmt&>(get_first_stmt(prog));
    REQUIRE(decl.get_decls()[0].name == "a");
    auto& val = dynamic_cast<const ast::ConstExpr&>(*decl.get_decls()[0].init);
    REQUIRE(val.get_value() == 42);
}

TEST_CASE("var decl: multiple variables", "[parser][stmt]") {
    auto prog = parse_single_func("int a, b = 111, c = 1 + 3;");
    auto& decl = dynamic_cast<const ast::VarDeclStmt&>(get_first_stmt(prog));
    REQUIRE(decl.get_decls().size() == 3);
    REQUIRE(decl.get_decls()[0].name == "a");
    REQUIRE(decl.get_decls()[0].init == nullptr);
    REQUIRE(decl.get_decls()[1].name == "b");
    REQUIRE(decl.get_decls()[1].init != nullptr);
    REQUIRE(decl.get_decls()[2].name == "c");
    REQUIRE(decl.get_decls()[2].init != nullptr);
}

TEST_CASE("var decl: init with complex expression", "[parser][stmt]") {
    auto prog = parse_single_func("int x = a + b * c;");
    auto& decl = dynamic_cast<const ast::VarDeclStmt&>(get_first_stmt(prog));
    auto& init = dynamic_cast<const ast::BinaryExpr&>(*decl.get_decls()[0].init);
    REQUIRE(init.get_op() == lexer::TokenType::Plus);
}

TEST_CASE("var decl: init with function call", "[parser][stmt]") {
    auto prog = parse_single_func("int x = sum(3);");
    auto& decl = dynamic_cast<const ast::VarDeclStmt&>(get_first_stmt(prog));
    auto& call = dynamic_cast<const ast::CallExpr&>(*decl.get_decls()[0].init);
    REQUIRE(call.get_callee() == "sum");
}

TEST_CASE("assign: simple value", "[parser][stmt]") {
    auto prog = parse_single_func("a = 5;");
    auto& assign = dynamic_cast<const ast::AssignStmt&>(get_first_stmt(prog));
    REQUIRE(assign.get_target() == "a");
    auto& val = dynamic_cast<const ast::ConstExpr&>(assign.get_value());
    REQUIRE(val.get_value() == 5);
}

TEST_CASE("assign: complex expression", "[parser][stmt]") {
    auto prog = parse_single_func("i = i + 1;");
    auto& assign = dynamic_cast<const ast::AssignStmt&>(get_first_stmt(prog));
    REQUIRE(assign.get_target() == "i");
    auto& val = dynamic_cast<const ast::BinaryExpr&>(assign.get_value());
    REQUIRE(val.get_op() == lexer::TokenType::Plus);
}

TEST_CASE("assign: with function call rhs", "[parser][stmt]") {
    auto prog = parse_single_func("a = sum(b);");
    auto& assign = dynamic_cast<const ast::AssignStmt&>(get_first_stmt(prog));
    REQUIRE(assign.get_target() == "a");
    auto& call = dynamic_cast<const ast::CallExpr&>(assign.get_value());
    REQUIRE(call.get_callee() == "sum");
}

TEST_CASE("return: constant", "[parser][stmt]") {
    auto prog = parse_single_func("return 0;");
    auto& ret = dynamic_cast<const ast::ReturnStmt&>(get_first_stmt(prog));
    auto& val = dynamic_cast<const ast::ConstExpr&>(ret.get_value());
    REQUIRE(val.get_value() == 0);
}

TEST_CASE("return: identifier", "[parser][stmt]") {
    auto prog = parse_single_func("return n;");
    auto& ret = dynamic_cast<const ast::ReturnStmt&>(get_first_stmt(prog));
    auto& val = dynamic_cast<const ast::IdentExpr&>(ret.get_value());
    REQUIRE(val.get_name() == "n");
}

TEST_CASE("return: binary expression", "[parser][stmt]") {
    auto prog = parse_single_func("return n + sum(n - 1);");
    auto& ret = dynamic_cast<const ast::ReturnStmt&>(get_first_stmt(prog));
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(ret.get_value());
    REQUIRE(bin.get_op() == lexer::TokenType::Plus);
}

TEST_CASE("return: function call", "[parser][stmt]") {
    auto prog = parse_single_func("return sum(32);");
    auto& ret = dynamic_cast<const ast::ReturnStmt&>(get_first_stmt(prog));
    auto& call = dynamic_cast<const ast::CallExpr&>(ret.get_value());
    REQUIRE(call.get_callee() == "sum");
    REQUIRE(call.get_args().size() == 1);
}

TEST_CASE("if: condition is expression", "[parser][stmt]") {
    auto prog = parse_single_func("if (a % 2 == 0) { return 1; }");
    auto& if_stmt = dynamic_cast<const ast::IfStmt&>(get_first_stmt(prog));
    auto& eq = dynamic_cast<const ast::BinaryExpr&>(if_stmt.get_condition());
    REQUIRE(eq.get_op() == lexer::TokenType::Eq);
}

TEST_CASE("if: with block body", "[parser][stmt]") {
    auto prog = parse_single_func(
        "if (1) { int a = 1; return a; }");
    auto& if_stmt = dynamic_cast<const ast::IfStmt&>(get_first_stmt(prog));
    auto& then = dynamic_cast<const ast::BlockStmt&>(if_stmt.get_then());
    REQUIRE(then.get_stmts().size() == 2);
}

TEST_CASE("if: empty then block", "[parser][stmt]") {
    auto prog = parse_single_func("if (1) { }");
    auto& if_stmt = dynamic_cast<const ast::IfStmt&>(get_first_stmt(prog));
    auto& then = dynamic_cast<const ast::BlockStmt&>(if_stmt.get_then());
    REQUIRE(then.get_stmts().empty());
}

TEST_CASE("if: else with block", "[parser][stmt]") {
    auto prog = parse_single_func(
        "if (1) { } else { int b = 2; }");
    auto& if_stmt = dynamic_cast<const ast::IfStmt&>(get_first_stmt(prog));
    auto& else_block =
        dynamic_cast<const ast::BlockStmt&>(*if_stmt.get_else());
    REQUIRE(else_block.get_stmts().size() == 1);
}

TEST_CASE("if: else if chain", "[parser][stmt]") {
    auto prog = parse_single_func(
        "if (a) { return 1; } else if (b) { return 2; } else { return 3; }");
    auto& if1 = dynamic_cast<const ast::IfStmt&>(get_first_stmt(prog));
    REQUIRE(if1.get_else() != nullptr);

    auto& if2 = dynamic_cast<const ast::IfStmt&>(*if1.get_else());
    REQUIRE(if2.get_else() != nullptr);

    auto& else_block =
        dynamic_cast<const ast::BlockStmt&>(*if2.get_else());
    auto& ret =
        dynamic_cast<const ast::ReturnStmt&>(*else_block.get_stmts()[0]);
    auto& val = dynamic_cast<const ast::ConstExpr&>(ret.get_value());
    REQUIRE(val.get_value() == 3);
}

TEST_CASE("if: nested", "[parser][stmt]") {
    auto prog = parse_single_func(
        "if (a) { if (b) { return 1; } }");
    auto& outer = dynamic_cast<const ast::IfStmt&>(get_first_stmt(prog));
    auto& outer_then = dynamic_cast<const ast::BlockStmt&>(outer.get_then());
    REQUIRE(outer_then.get_stmts().size() == 1);
    auto& inner = dynamic_cast<const ast::IfStmt&>(*outer_then.get_stmts()[0]);
    REQUIRE(inner.get_else() == nullptr);
}

TEST_CASE("while: simple loop", "[parser][stmt]") {
    auto prog = parse_single_func("while (1) { }");
    auto& wh = dynamic_cast<const ast::WhileStmt&>(get_first_stmt(prog));
    auto& body = dynamic_cast<const ast::BlockStmt&>(wh.get_body());
    REQUIRE(body.get_stmts().empty());
}

TEST_CASE("while: with break", "[parser][stmt]") {
    auto prog = parse_single_func("while (1) { break; }");
    auto& wh = dynamic_cast<const ast::WhileStmt&>(get_first_stmt(prog));
    auto& body = dynamic_cast<const ast::BlockStmt&>(wh.get_body());
    REQUIRE(body.get_stmts().size() == 1);
    auto& brk = dynamic_cast<const ast::BreakStmt&>(*body.get_stmts()[0]);
    (void)brk;
}

TEST_CASE("while: with continue", "[parser][stmt]") {
    auto prog = parse_single_func("while (1) { continue; }");
    auto& wh = dynamic_cast<const ast::WhileStmt&>(get_first_stmt(prog));
    auto& body = dynamic_cast<const ast::BlockStmt&>(wh.get_body());
    auto& cont =
        dynamic_cast<const ast::ContinueStmt&>(*body.get_stmts()[0]);
    (void)cont;
}

TEST_CASE("while: break and continue together", "[parser][stmt]") {
    auto prog = parse_single_func(
        "while (i < 675) { if (i % 365 == 285) { break; } i = i + 1; }");
    auto& wh = dynamic_cast<const ast::WhileStmt&>(get_first_stmt(prog));
    auto& body = dynamic_cast<const ast::BlockStmt&>(wh.get_body());
    REQUIRE(body.get_stmts().size() == 2);

    auto& if_stmt = dynamic_cast<const ast::IfStmt&>(*body.get_stmts()[0]);
    auto& then = dynamic_cast<const ast::BlockStmt&>(if_stmt.get_then());
    REQUIRE(then.get_stmts().size() == 1);
    auto& brk = dynamic_cast<const ast::BreakStmt&>(*then.get_stmts()[0]);
    (void)brk;
}

TEST_CASE("while: nested loops", "[parser][stmt]") {
    auto prog = parse_single_func(
        "while (1) { while (2) { break; } continue; }");
    auto& outer = dynamic_cast<const ast::WhileStmt&>(get_first_stmt(prog));
    auto& outer_body =
        dynamic_cast<const ast::BlockStmt&>(outer.get_body());
    REQUIRE(outer_body.get_stmts().size() == 2);

    auto& inner =
        dynamic_cast<const ast::WhileStmt&>(*outer_body.get_stmts()[0]);
    auto& inner_body =
        dynamic_cast<const ast::BlockStmt&>(inner.get_body());
    REQUIRE(inner_body.get_stmts().size() == 1);

    auto& cont =
        dynamic_cast<const ast::ContinueStmt&>(*outer_body.get_stmts()[1]);
    (void)cont;
}

TEST_CASE("while: triple nested", "[parser][stmt]") {
    auto prog = parse_single_func(
        "while (1) { while (2) { while (3) { break; } } continue; }");
    auto& l1 = dynamic_cast<const ast::WhileStmt&>(get_first_stmt(prog));
    auto& l1_body = dynamic_cast<const ast::BlockStmt&>(l1.get_body());
    REQUIRE(l1_body.get_stmts().size() == 2);

    auto& l2 = dynamic_cast<const ast::WhileStmt&>(*l1_body.get_stmts()[0]);
    auto& l2_body = dynamic_cast<const ast::BlockStmt&>(l2.get_body());
    REQUIRE(l2_body.get_stmts().size() == 1);

    auto& l3 = dynamic_cast<const ast::WhileStmt&>(*l2_body.get_stmts()[0]);
    auto& l3_body = dynamic_cast<const ast::BlockStmt&>(l3.get_body());
    REQUIRE(l3_body.get_stmts().size() == 1);
}

TEST_CASE("expr stmt: function call", "[parser][stmt]") {
    auto prog = parse_single_func("println_int(42);");
    auto& es = dynamic_cast<const ast::ExprStmt&>(get_first_stmt(prog));
    auto& call = dynamic_cast<const ast::CallExpr&>(es.get_expr());
    REQUIRE(call.get_callee() == "println_int");
    REQUIRE(call.get_args().size() == 1);
}

TEST_CASE("expr stmt: call with expression arg", "[parser][stmt]") {
    auto prog = parse_single_func("println_int(a + b);");
    auto& es = dynamic_cast<const ast::ExprStmt&>(get_first_stmt(prog));
    auto& call = dynamic_cast<const ast::CallExpr&>(es.get_expr());
    auto& arg = dynamic_cast<const ast::BinaryExpr&>(*call.get_args()[0]);
    REQUIRE(arg.get_op() == lexer::TokenType::Plus);
}

TEST_CASE("block: empty block", "[parser][stmt]") {
    auto prog = parse_single_func("{ }");
    auto& block = dynamic_cast<const ast::BlockStmt&>(get_first_stmt(prog));
    REQUIRE(block.get_stmts().empty());
}

TEST_CASE("block: multiple statements", "[parser][stmt]") {
    auto prog = parse_single_func("int a = 1; int b = 2; return a;");
    auto& body = get_main_body(prog);
    REQUIRE(body.get_stmts().size() == 3);
}

TEST_CASE("block: nested blocks", "[parser][stmt]") {
    auto prog = parse_single_func("{ { return 1; } }");
    auto& outer = dynamic_cast<const ast::BlockStmt&>(get_first_stmt(prog));
    REQUIRE(outer.get_stmts().size() == 1);
    auto& inner =
        dynamic_cast<const ast::BlockStmt&>(*outer.get_stmts()[0]);
    REQUIRE(inner.get_stmts().size() == 1);
}

TEST_CASE("mixed: if inside while with var decl", "[parser][stmt]") {
    auto prog = parse_single_func(
        "while (i < 5) { if (i % 2 == 0) { println_int(i); } i = i + 1; }");
    auto& wh = dynamic_cast<const ast::WhileStmt&>(get_first_stmt(prog));
    auto& body = dynamic_cast<const ast::BlockStmt&>(wh.get_body());
    REQUIRE(body.get_stmts().size() == 2);

    auto& if_stmt = dynamic_cast<const ast::IfStmt&>(*body.get_stmts()[0]);
    auto& then = dynamic_cast<const ast::BlockStmt&>(if_stmt.get_then());
    REQUIRE(then.get_stmts().size() == 1);
}

TEST_CASE("mixed: multiple statements in sequence", "[parser][stmt]") {
    auto prog = parse_single_func(
        "int a = 1; int b = 2; a = a + b; println_int(a); return a;");
    auto& body = get_main_body(prog);
    REQUIRE(body.get_stmts().size() == 5);

    auto& d1 = dynamic_cast<const ast::VarDeclStmt&>(*body.get_stmts()[0]);
    REQUIRE(d1.get_decls()[0].name == "a");

    auto& d2 = dynamic_cast<const ast::VarDeclStmt&>(*body.get_stmts()[1]);
    REQUIRE(d2.get_decls()[0].name == "b");

    auto& asgn = dynamic_cast<const ast::AssignStmt&>(*body.get_stmts()[2]);
    REQUIRE(asgn.get_target() == "a");

    auto& es = dynamic_cast<const ast::ExprStmt&>(*body.get_stmts()[3]);
    auto& call = dynamic_cast<const ast::CallExpr&>(es.get_expr());
    REQUIRE(call.get_callee() == "println_int");

    auto& ret = dynamic_cast<const ast::ReturnStmt&>(*body.get_stmts()[4]);
    auto& val = dynamic_cast<const ast::IdentExpr&>(ret.get_value());
    REQUIRE(val.get_name() == "a");
}
