#include "test_helpers.h"

TEST_CASE("e01: basic if", "[parser][program]") {
    auto source =
        "int main() {\n"
        "    int a = 123, b = 431;\n"
        "    if (a <= b) {\n"
        "        println_int(a);\n"
        "    }\n"
        "    println_int(b);\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    REQUIRE(prog.get_functions().size() == 1);
    auto& body = get_main_body(prog);
    REQUIRE(body.get_stmts().size() == 4);

    auto& decl = dynamic_cast<const ast::VarDeclStmt&>(*body.get_stmts()[0]);
    REQUIRE(decl.get_decls().size() == 2);
    REQUIRE(decl.get_decls()[0].name == "a");
    REQUIRE(decl.get_decls()[1].name == "b");

    auto& if_stmt = dynamic_cast<const ast::IfStmt&>(*body.get_stmts()[1]);
    REQUIRE(if_stmt.get_else() == nullptr);

    auto& call = dynamic_cast<const ast::ExprStmt&>(*body.get_stmts()[2]);
    auto& ci = dynamic_cast<const ast::CallExpr&>(call.get_expr());
    REQUIRE(ci.get_callee() == "println_int");

    auto& ret = dynamic_cast<const ast::ReturnStmt&>(*body.get_stmts()[3]);
    auto& val = dynamic_cast<const ast::ConstExpr&>(ret.get_value());
    REQUIRE(val.get_value() == 0);
}

TEST_CASE("e02: simple while loop", "[parser][program]") {
    auto source =
        "int main() {\n"
        "    int i = 8;\n"
        "    while (i < 64) {\n"
        "        println_int(i+1);\n"
        "        i = i + 7;\n"
        "    }\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    auto& body = get_main_body(prog);
    REQUIRE(body.get_stmts().size() == 3);

    auto& wh = dynamic_cast<const ast::WhileStmt&>(*body.get_stmts()[1]);
    auto& wh_body = dynamic_cast<const ast::BlockStmt&>(wh.get_body());
    REQUIRE(wh_body.get_stmts().size() == 2);
}

TEST_CASE("e03: recursion", "[parser][program]") {
    auto source =
        "int sum(int n) {\n"
        "    if (n == 0) {\n"
        "        return 0;\n"
        "    } else {\n"
        "        return n + sum(n - 1);\n"
        "    }\n"
        "}\n"
        "int main() {\n"
        "    println_int(sum(32));\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    REQUIRE(prog.get_functions().size() == 2);

    auto& sum_fn = prog.get_functions()[0];
    REQUIRE(sum_fn->get_name() == "sum");
    REQUIRE(sum_fn->get_params().size() == 1);
    REQUIRE(sum_fn->get_params()[0] == "n");

    auto& sum_body = sum_fn->get_body();
    REQUIRE(sum_body.get_stmts().size() == 1);
    auto& if_stmt =
        dynamic_cast<const ast::IfStmt&>(*sum_body.get_stmts()[0]);
    REQUIRE(if_stmt.get_else() != nullptr);

    auto& main_fn = prog.get_functions()[1];
    REQUIRE(main_fn->get_name() == "main");
    auto& main_body = main_fn->get_body();
    REQUIRE(main_body.get_stmts().size() == 2);

    auto& call_es =
        dynamic_cast<const ast::ExprStmt&>(*main_body.get_stmts()[0]);
    auto& call = dynamic_cast<const ast::CallExpr&>(call_es.get_expr());
    REQUIRE(call.get_callee() == "println_int");
    auto& inner = dynamic_cast<const ast::CallExpr&>(*call.get_args()[0]);
    REQUIRE(inner.get_callee() == "sum");
}

TEST_CASE("e04: if-else with modulo", "[parser][program]") {
    auto source =
        "int main() {\n"
        "    int a = 6421, b = 20;\n"
        "    if (a % b == 1) {\n"
        "        println_int(a);\n"
        "    } else {\n"
        "        println_int(b);\n"
        "    }\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    auto& body = get_main_body(prog);
    REQUIRE(body.get_stmts().size() == 3);

    auto& if_stmt = dynamic_cast<const ast::IfStmt&>(*body.get_stmts()[1]);
    REQUIRE(if_stmt.get_else() != nullptr);

    auto& cond =
        dynamic_cast<const ast::BinaryExpr&>(if_stmt.get_condition());
    REQUIRE(cond.get_op() == lexer::TokenType::Eq);
    auto& mod = dynamic_cast<const ast::BinaryExpr&>(cond.get_left());
    REQUIRE(mod.get_op() == lexer::TokenType::Percent);
}

TEST_CASE("e05: nested while loops", "[parser][program]") {
    auto source =
        "int main() {\n"
        "    int i = 0;\n"
        "    while (i < 7) {\n"
        "        int j = 0;\n"
        "        while (j < 8) {\n"
        "            println_int(i * 3 + j);\n"
        "            j = j + 1;\n"
        "        }\n"
        "        i = i + 1;\n"
        "    }\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    auto& body = get_main_body(prog);
    REQUIRE(body.get_stmts().size() == 3);

    auto& outer = dynamic_cast<const ast::WhileStmt&>(*body.get_stmts()[1]);
    auto& outer_body =
        dynamic_cast<const ast::BlockStmt&>(outer.get_body());
    REQUIRE(outer_body.get_stmts().size() == 3);

    auto& decl =
        dynamic_cast<const ast::VarDeclStmt&>(*outer_body.get_stmts()[0]);
    REQUIRE(decl.get_decls()[0].name == "j");

    auto& inner =
        dynamic_cast<const ast::WhileStmt&>(*outer_body.get_stmts()[1]);
    auto& inner_body =
        dynamic_cast<const ast::BlockStmt&>(inner.get_body());
    REQUIRE(inner_body.get_stmts().size() == 2);
}

TEST_CASE("e06: while with break", "[parser][program]") {
    auto source =
        "int main() {\n"
        "    int i = 65;\n"
        "    while (i < 675) {\n"
        "        if (i % 365 == 285) {\n"
        "            println_int(i);\n"
        "            break;\n"
        "        }\n"
        "        if (i % 32 == 0) {\n"
        "            println_int(i);\n"
        "        }\n"
        "        i = i + 1;\n"
        "    }\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    auto& body = get_main_body(prog);
    REQUIRE(body.get_stmts().size() == 3);

    auto& wh = dynamic_cast<const ast::WhileStmt&>(*body.get_stmts()[1]);
    auto& wh_body = dynamic_cast<const ast::BlockStmt&>(wh.get_body());
    REQUIRE(wh_body.get_stmts().size() == 3);

    auto& if1 = dynamic_cast<const ast::IfStmt&>(*wh_body.get_stmts()[0]);
    auto& then1 = dynamic_cast<const ast::BlockStmt&>(if1.get_then());
    REQUIRE(then1.get_stmts().size() == 2);
    auto& brk = dynamic_cast<const ast::BreakStmt&>(*then1.get_stmts()[1]);
    (void)brk;

    auto& if2 = dynamic_cast<const ast::IfStmt&>(*wh_body.get_stmts()[1]);
    REQUIRE(if2.get_else() == nullptr);
}

TEST_CASE("e07: while with continue", "[parser][program]") {
    auto source =
        "int main() {\n"
        "    int i = 65;\n"
        "    while (i < 675) {\n"
        "        if (i % 23 == 0) {\n"
        "            i = i + 2;\n"
        "            println_int(i);\n"
        "            continue;\n"
        "        }\n"
        "        if (i % 32 == 0) {\n"
        "            println_int(i);\n"
        "        }\n"
        "        i = i + 1;\n"
        "    }\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    auto& body = get_main_body(prog);

    auto& wh = dynamic_cast<const ast::WhileStmt&>(*body.get_stmts()[1]);
    auto& wh_body = dynamic_cast<const ast::BlockStmt&>(wh.get_body());
    REQUIRE(wh_body.get_stmts().size() == 3);

    auto& if1 = dynamic_cast<const ast::IfStmt&>(*wh_body.get_stmts()[0]);
    auto& then1 = dynamic_cast<const ast::BlockStmt&>(if1.get_then());
    REQUIRE(then1.get_stmts().size() == 3);

    auto& cont =
        dynamic_cast<const ast::ContinueStmt&>(*then1.get_stmts()[2]);
    (void)cont;
}

TEST_CASE("e08: factorial with recursion", "[parser][program]") {
    auto source =
        "int factorial(int n) {\n"
        "    if (n <= 1) {\n"
        "        return 1;\n"
        "    } else {\n"
        "        return n * factorial(n - 1);\n"
        "    }\n"
        "}\n"
        "int main() {\n"
        "    int i = 3;\n"
        "    while (i <= 15) {\n"
        "        if (i % 2 == 0) {\n"
        "            println_int(factorial(i));\n"
        "        }\n"
        "        i = i + 1;\n"
        "    }\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    REQUIRE(prog.get_functions().size() == 2);

    auto& fact = prog.get_functions()[0];
    REQUIRE(fact->get_name() == "factorial");
    REQUIRE(fact->get_params().size() == 1);

    auto& fact_body = fact->get_body();
    auto& if_stmt =
        dynamic_cast<const ast::IfStmt&>(*fact_body.get_stmts()[0]);
    REQUIRE(if_stmt.get_else() != nullptr);

    auto& else_block =
        dynamic_cast<const ast::BlockStmt&>(*if_stmt.get_else());
    auto& ret =
        dynamic_cast<const ast::ReturnStmt&>(*else_block.get_stmts()[0]);
    auto& mul = dynamic_cast<const ast::BinaryExpr&>(ret.get_value());
    REQUIRE(mul.get_op() == lexer::TokenType::Star);
    auto& call = dynamic_cast<const ast::CallExpr&>(mul.get_right());
    REQUIRE(call.get_callee() == "factorial");

    auto& main_fn = prog.get_functions()[1];
    auto& main_body = main_fn->get_body();
    auto& wh =
        dynamic_cast<const ast::WhileStmt&>(*main_body.get_stmts()[1]);
    auto& wh_body = dynamic_cast<const ast::BlockStmt&>(wh.get_body());
    REQUIRE(wh_body.get_stmts().size() == 2);
}

TEST_CASE("program: three functions", "[parser][program]") {
    auto source =
        "int a() { return 1; }\n"
        "int b() { return 2; }\n"
        "int main() { return a() + b(); }\n";
    auto prog = parse_program(source);
    REQUIRE(prog.get_functions().size() == 3);
    REQUIRE(prog.get_functions()[0]->get_name() == "a");
    REQUIRE(prog.get_functions()[1]->get_name() == "b");
    REQUIRE(prog.get_functions()[2]->get_name() == "main");
}

TEST_CASE("program: void function and int function", "[parser][program]") {
    auto source =
        "void helper() { return 0; }\n"
        "int main() { helper(); return 0; }\n";
    auto prog = parse_program(source);
    REQUIRE(prog.get_functions().size() == 2);
    REQUIRE(prog.get_functions()[0]->get_return_type() == "void");
    REQUIRE(prog.get_functions()[1]->get_return_type() == "int");
}

TEST_CASE("program: function with 3 params", "[parser][program]") {
    auto source = "int f(int a, int b, int c) { return a; }\n";
    auto prog = parse_program(source);
    REQUIRE(prog.get_functions()[0]->get_params().size() == 3);
    REQUIRE(prog.get_functions()[0]->get_params()[0] == "a");
    REQUIRE(prog.get_functions()[0]->get_params()[1] == "b");
    REQUIRE(prog.get_functions()[0]->get_params()[2] == "c");
}

TEST_CASE("program: mutual-style multi-function", "[parser][program]") {
    auto source =
        "int is_even(int n) {\n"
        "    if (n == 0) { return 1; }\n"
        "    return is_even(n - 1);\n"
        "}\n"
        "int main() {\n"
        "    println_int(is_even(4));\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    REQUIRE(prog.get_functions().size() == 2);
    auto& body = prog.get_functions()[0]->get_body();
    REQUIRE(body.get_stmts().size() == 2);
}

TEST_CASE("program: deeply nested control flow", "[parser][program]") {
    auto source =
        "int main() {\n"
        "    int i = 0;\n"
        "    while (i < 3) {\n"
        "        int j = 0;\n"
        "        while (j < 3) {\n"
        "            if (i == j) {\n"
        "                println_int(i);\n"
        "            } else {\n"
        "                println_int(0);\n"
        "            }\n"
        "            j = j + 1;\n"
        "        }\n"
        "        i = i + 1;\n"
        "    }\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    auto& body = get_main_body(prog);
    auto& outer = dynamic_cast<const ast::WhileStmt&>(*body.get_stmts()[1]);
    auto& outer_body =
        dynamic_cast<const ast::BlockStmt&>(outer.get_body());
    auto& inner =
        dynamic_cast<const ast::WhileStmt&>(*outer_body.get_stmts()[1]);
    auto& inner_body =
        dynamic_cast<const ast::BlockStmt&>(inner.get_body());
    REQUIRE(inner_body.get_stmts().size() == 2);

    auto& if_stmt =
        dynamic_cast<const ast::IfStmt&>(*inner_body.get_stmts()[0]);
    REQUIRE(if_stmt.get_else() != nullptr);
}

TEST_CASE("error: invalid start token", "[parser][program][error]") {
    REQUIRE_THROWS_AS(parse_program("{ }"), ParseError);
}

TEST_CASE("error: missing closing paren", "[parser][program][error]") {
    REQUIRE_THROWS_AS(parse_program("int main( { }"), ParseError);
}

TEST_CASE("error: missing semicolon after return", "[parser][program][error]") {
    REQUIRE_THROWS_AS(
        parse_program("int main() { return 0 }"),
        ParseError);
}

TEST_CASE("error: missing opening brace", "[parser][program][error]") {
    REQUIRE_THROWS_AS(
        parse_program("int main() return 0; }"),
        ParseError);
}

TEST_CASE("error: missing expression after return", "[parser][program][error]") {
    REQUIRE_THROWS_AS(
        parse_program("int main() { return ; }"),
        ParseError);
}

TEST_CASE("error: unexpected token in expression", "[parser][program][error]") {
    REQUIRE_THROWS_AS(
        parse_program("int main() { return !; }"),
        ParseError);
}

TEST_CASE("error: missing closing brace", "[parser][program][error]") {
    REQUIRE_THROWS_AS(
        parse_program("int main() { return 0;"),
        ParseError);
}
