#include "test_helpers.h"

TEST_CASE("binary: add", "[parser][expr]") {
    auto prog = parse_single_func("return 1 + 2;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Plus);
    auto& l = dynamic_cast<const ast::ConstExpr&>(bin.get_left());
    REQUIRE(l.get_value() == 1);
    auto& r = dynamic_cast<const ast::ConstExpr&>(bin.get_right());
    REQUIRE(r.get_value() == 2);
}

TEST_CASE("binary: subtract", "[parser][expr]") {
    auto prog = parse_single_func("return 10 - 3;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Minus);
}

TEST_CASE("binary: multiply", "[parser][expr]") {
    auto prog = parse_single_func("return 3 * 4;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Star);
}

TEST_CASE("binary: divide", "[parser][expr]") {
    auto prog = parse_single_func("return 10 / 3;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Slash);
}

TEST_CASE("binary: modulo", "[parser][expr]") {
    auto prog = parse_single_func("return 10 % 3;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Percent);
}

TEST_CASE("binary: less than", "[parser][expr]") {
    auto prog = parse_single_func("return a < b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Lt);
}

TEST_CASE("binary: less equal", "[parser][expr]") {
    auto prog = parse_single_func("return a <= b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Le);
}

TEST_CASE("binary: greater than", "[parser][expr]") {
    auto prog = parse_single_func("return a > b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Gt);
}

TEST_CASE("binary: greater equal", "[parser][expr]") {
    auto prog = parse_single_func("return a >= b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Ge);
}

TEST_CASE("binary: equal", "[parser][expr]") {
    auto prog = parse_single_func("return a == b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Eq);
}

TEST_CASE("binary: not equal", "[parser][expr]") {
    auto prog = parse_single_func("return a != b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Ne);
}

TEST_CASE("binary: bitwise and", "[parser][expr]") {
    auto prog = parse_single_func("return a & b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Amp);
}

TEST_CASE("binary: bitwise or", "[parser][expr]") {
    auto prog = parse_single_func("return a | b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Pipe);
}

TEST_CASE("binary: bitwise xor", "[parser][expr]") {
    auto prog = parse_single_func("return a ^ b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Caret);
}

TEST_CASE("binary: logical and", "[parser][expr]") {
    auto prog = parse_single_func("return a && b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::And);
}

TEST_CASE("binary: logical or", "[parser][expr]") {
    auto prog = parse_single_func("return a || b;");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Or);
}

TEST_CASE("unary: negation", "[parser][expr]") {
    auto prog = parse_single_func("return -a;");
    auto& un = dynamic_cast<const ast::UnaryExpr&>(get_return_value(prog));
    REQUIRE(un.get_op() == lexer::TokenType::Minus);
    auto& operand = dynamic_cast<const ast::IdentExpr&>(un.get_operand());
    REQUIRE(operand.get_name() == "a");
}

TEST_CASE("unary: logical not", "[parser][expr]") {
    auto prog = parse_single_func("return !a;");
    auto& un = dynamic_cast<const ast::UnaryExpr&>(get_return_value(prog));
    REQUIRE(un.get_op() == lexer::TokenType::Bang);
}

TEST_CASE("unary: bitwise not", "[parser][expr]") {
    auto prog = parse_single_func("return ~a;");
    auto& un = dynamic_cast<const ast::UnaryExpr&>(get_return_value(prog));
    REQUIRE(un.get_op() == lexer::TokenType::Tilde);
}

TEST_CASE("unary: double negation", "[parser][expr]") {
    auto prog = parse_single_func("return --a;");
    auto& outer = dynamic_cast<const ast::UnaryExpr&>(get_return_value(prog));
    REQUIRE(outer.get_op() == lexer::TokenType::Minus);
    auto& inner = dynamic_cast<const ast::UnaryExpr&>(outer.get_operand());
    REQUIRE(inner.get_op() == lexer::TokenType::Minus);
}

TEST_CASE("unary: logical not on constant", "[parser][expr]") {
    auto prog = parse_single_func("return !0;");
    auto& un = dynamic_cast<const ast::UnaryExpr&>(get_return_value(prog));
    REQUIRE(un.get_op() == lexer::TokenType::Bang);
    auto& c = dynamic_cast<const ast::ConstExpr&>(un.get_operand());
    REQUIRE(c.get_value() == 0);
}

TEST_CASE("unary: negation of binary", "[parser][expr]") {
    auto prog = parse_single_func("return -(a + b);");
    auto& un = dynamic_cast<const ast::UnaryExpr&>(get_return_value(prog));
    REQUIRE(un.get_op() == lexer::TokenType::Minus);
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(un.get_operand());
    REQUIRE(bin.get_op() == lexer::TokenType::Plus);
}

TEST_CASE("call: single argument", "[parser][expr]") {
    auto prog = parse_single_func("return sum(3);");
    auto& call = dynamic_cast<const ast::CallExpr&>(get_return_value(prog));
    REQUIRE(call.get_callee() == "sum");
    REQUIRE(call.get_args().size() == 1);
    auto& arg = dynamic_cast<const ast::ConstExpr&>(*call.get_args()[0]);
    REQUIRE(arg.get_value() == 3);
}

TEST_CASE("call: multiple arguments", "[parser][expr]") {
    auto prog = parse_single_func("return add(a, b);");
    auto& call = dynamic_cast<const ast::CallExpr&>(get_return_value(prog));
    REQUIRE(call.get_callee() == "add");
    REQUIRE(call.get_args().size() == 2);
}

TEST_CASE("call: no arguments", "[parser][expr]") {
    auto prog = parse_single_func("return func();");
    auto& call = dynamic_cast<const ast::CallExpr&>(get_return_value(prog));
    REQUIRE(call.get_callee() == "func");
    REQUIRE(call.get_args().empty());
}

TEST_CASE("call: expression arguments", "[parser][expr]") {
    auto prog = parse_single_func("return sum(a + 1);");
    auto& call = dynamic_cast<const ast::CallExpr&>(get_return_value(prog));
    auto& arg = dynamic_cast<const ast::BinaryExpr&>(*call.get_args()[0]);
    REQUIRE(arg.get_op() == lexer::TokenType::Plus);
}

TEST_CASE("call: nested calls", "[parser][expr]") {
    auto prog = parse_single_func("return f(f(1));");
    auto& outer = dynamic_cast<const ast::CallExpr&>(get_return_value(prog));
    REQUIRE(outer.get_callee() == "f");
    REQUIRE(outer.get_args().size() == 1);
    auto& inner = dynamic_cast<const ast::CallExpr&>(*outer.get_args()[0]);
    REQUIRE(inner.get_callee() == "f");
}

TEST_CASE("call: recursive in expression", "[parser][expr]") {
    auto prog = parse_single_func("return n + sum(n - 1);");
    auto& bin = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bin.get_op() == lexer::TokenType::Plus);
    auto& call = dynamic_cast<const ast::CallExpr&>(bin.get_right());
    REQUIRE(call.get_callee() == "sum");
}

TEST_CASE("parenthesized: basic grouping", "[parser][expr]") {
    auto prog = parse_single_func("return (1 + 2) * 3;");
    auto& mul = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(mul.get_op() == lexer::TokenType::Star);
    auto& add = dynamic_cast<const ast::BinaryExpr&>(mul.get_left());
    REQUIRE(add.get_op() == lexer::TokenType::Plus);
}

TEST_CASE("parenthesized: nested parens", "[parser][expr]") {
    auto prog = parse_single_func("return ((1));");
    auto& val = dynamic_cast<const ast::ConstExpr&>(get_return_value(prog));
    REQUIRE(val.get_value() == 1);
}

TEST_CASE("precedence: mul before add", "[parser][expr]") {
    auto prog = parse_single_func("return 1 + 2 * 3;");
    auto& add = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(add.get_op() == lexer::TokenType::Plus);
    auto& l = dynamic_cast<const ast::ConstExpr&>(add.get_left());
    REQUIRE(l.get_value() == 1);
    auto& mul = dynamic_cast<const ast::BinaryExpr&>(add.get_right());
    REQUIRE(mul.get_op() == lexer::TokenType::Star);
    auto& ml = dynamic_cast<const ast::ConstExpr&>(mul.get_left());
    REQUIRE(ml.get_value() == 2);
    auto& mr = dynamic_cast<const ast::ConstExpr&>(mul.get_right());
    REQUIRE(mr.get_value() == 3);
}

TEST_CASE("precedence: add before comparison", "[parser][expr]") {
    auto prog = parse_single_func("return a + b < c + d;");
    auto& cmp = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(cmp.get_op() == lexer::TokenType::Lt);
    auto& left_add = dynamic_cast<const ast::BinaryExpr&>(cmp.get_left());
    REQUIRE(left_add.get_op() == lexer::TokenType::Plus);
    auto& right_add = dynamic_cast<const ast::BinaryExpr&>(cmp.get_right());
    REQUIRE(right_add.get_op() == lexer::TokenType::Plus);
}

TEST_CASE("precedence: comparison before equality", "[parser][expr]") {
    auto prog = parse_single_func("return a < b == c < d;");
    auto& eq = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(eq.get_op() == lexer::TokenType::Eq);
    auto& lt1 = dynamic_cast<const ast::BinaryExpr&>(eq.get_left());
    REQUIRE(lt1.get_op() == lexer::TokenType::Lt);
    auto& lt2 = dynamic_cast<const ast::BinaryExpr&>(eq.get_right());
    REQUIRE(lt2.get_op() == lexer::TokenType::Lt);
}

TEST_CASE("precedence: equality before bitwise and", "[parser][expr]") {
    auto prog = parse_single_func("return a == b & c != d;");
    auto& band = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(band.get_op() == lexer::TokenType::Amp);
    auto& eq = dynamic_cast<const ast::BinaryExpr&>(band.get_left());
    REQUIRE(eq.get_op() == lexer::TokenType::Eq);
    auto& ne = dynamic_cast<const ast::BinaryExpr&>(band.get_right());
    REQUIRE(ne.get_op() == lexer::TokenType::Ne);
}

TEST_CASE("precedence: bitwise and before xor", "[parser][expr]") {
    auto prog = parse_single_func("return a & b ^ c;");
    auto& xor_ = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(xor_.get_op() == lexer::TokenType::Caret);
    auto& band = dynamic_cast<const ast::BinaryExpr&>(xor_.get_left());
    REQUIRE(band.get_op() == lexer::TokenType::Amp);
}

TEST_CASE("precedence: xor before bitwise or", "[parser][expr]") {
    auto prog = parse_single_func("return a ^ b | c;");
    auto& bor = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(bor.get_op() == lexer::TokenType::Pipe);
    auto& xor_ = dynamic_cast<const ast::BinaryExpr&>(bor.get_left());
    REQUIRE(xor_.get_op() == lexer::TokenType::Caret);
}

TEST_CASE("precedence: bitwise or before logical and", "[parser][expr]") {
    auto prog = parse_single_func("return a | b && c;");
    auto& land = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(land.get_op() == lexer::TokenType::And);
    auto& bor = dynamic_cast<const ast::BinaryExpr&>(land.get_left());
    REQUIRE(bor.get_op() == lexer::TokenType::Pipe);
}

TEST_CASE("precedence: logical and before logical or", "[parser][expr]") {
    auto prog = parse_single_func("return a && b || c && d;");
    auto& lor = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(lor.get_op() == lexer::TokenType::Or);
    auto& l_and1 = dynamic_cast<const ast::BinaryExpr&>(lor.get_left());
    REQUIRE(l_and1.get_op() == lexer::TokenType::And);
    auto& l_and2 = dynamic_cast<const ast::BinaryExpr&>(lor.get_right());
    REQUIRE(l_and2.get_op() == lexer::TokenType::And);
}

TEST_CASE("left associativity: addition chain", "[parser][expr]") {
    auto prog = parse_single_func("return a - b - c;");
    auto& outer = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(outer.get_op() == lexer::TokenType::Minus);
    auto& inner = dynamic_cast<const ast::BinaryExpr&>(outer.get_left());
    REQUIRE(inner.get_op() == lexer::TokenType::Minus);
    auto& c = dynamic_cast<const ast::IdentExpr&>(outer.get_right());
    REQUIRE(c.get_name() == "c");
}

TEST_CASE("left associativity: multiplication chain", "[parser][expr]") {
    auto prog = parse_single_func("return a * b * c;");
    auto& outer = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(outer.get_op() == lexer::TokenType::Star);
    auto& inner = dynamic_cast<const ast::BinaryExpr&>(outer.get_left());
    REQUIRE(inner.get_op() == lexer::TokenType::Star);
}

TEST_CASE("left associativity: comparison chain", "[parser][expr]") {
    auto prog = parse_single_func("return a < b < c;");
    auto& outer = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(outer.get_op() == lexer::TokenType::Lt);
    auto& inner = dynamic_cast<const ast::BinaryExpr&>(outer.get_left());
    REQUIRE(inner.get_op() == lexer::TokenType::Lt);
}

TEST_CASE("mixed: arithmetic with modulo", "[parser][expr]") {
    auto prog = parse_single_func("return a + b % c * d - e / f;");
    auto& sub = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(sub.get_op() == lexer::TokenType::Minus);
}

TEST_CASE("mixed: unary before binary", "[parser][expr]") {
    auto prog = parse_single_func("return -a + b;");
    auto& add = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(add.get_op() == lexer::TokenType::Plus);
    auto& neg = dynamic_cast<const ast::UnaryExpr&>(add.get_left());
    REQUIRE(neg.get_op() == lexer::TokenType::Minus);
}

TEST_CASE("mixed: complex expression from spec", "[parser][expr]") {
    auto source =
        "int main() {\n"
        "    int a, b, c, d, e;\n"
        "    a = (d + b & 1) / (e != 3 ^ b / c & d);\n"
        "    return 0;\n"
        "}\n";
    auto prog = parse_program(source);
    auto& body = get_main_body(prog);
    REQUIRE(body.get_stmts().size() == 3);

    auto& assign =
        dynamic_cast<const ast::AssignStmt&>(*body.get_stmts()[1]);
    REQUIRE(assign.get_target() == "a");

    auto& div = dynamic_cast<const ast::BinaryExpr&>(assign.get_value());
    REQUIRE(div.get_op() == lexer::TokenType::Slash);

    auto& lhs = dynamic_cast<const ast::BinaryExpr&>(div.get_left());
    REQUIRE(lhs.get_op() == lexer::TokenType::Amp);
    auto& lhs_add = dynamic_cast<const ast::BinaryExpr&>(lhs.get_left());
    REQUIRE(lhs_add.get_op() == lexer::TokenType::Plus);
}

TEST_CASE("mixed: call in arithmetic", "[parser][expr]") {
    auto prog = parse_single_func("return i * 3 + j;");
    auto& add = dynamic_cast<const ast::BinaryExpr&>(get_return_value(prog));
    REQUIRE(add.get_op() == lexer::TokenType::Plus);
    auto& mul = dynamic_cast<const ast::BinaryExpr&>(add.get_left());
    REQUIRE(mul.get_op() == lexer::TokenType::Star);
}

TEST_CASE("zero literal", "[parser][expr]") {
    auto prog = parse_single_func("return 0;");
    auto& val = dynamic_cast<const ast::ConstExpr&>(get_return_value(prog));
    REQUIRE(val.get_value() == 0);
}

TEST_CASE("large integer literal", "[parser][expr]") {
    auto prog = parse_single_func("return 65535;");
    auto& val = dynamic_cast<const ast::ConstExpr&>(get_return_value(prog));
    REQUIRE(val.get_value() == 65535);
}
