#ifndef COMPILER_SRC_AST_PRIMARY_EXPR_H_
#define COMPILER_SRC_AST_PRIMARY_EXPR_H_

#include "ast/node.h"

#include <string>

namespace ast {

using std::string;

class ConstExpr : public Expr {
    int value_;

public:
    explicit ConstExpr(int value) : value_(value) {}

    void accept(AstVisitor* v) const override { v->visit_const_expr(*this); }

    int get_value() const { return value_; }
};

class IdentExpr : public Expr {
    string name_;

public:
    explicit IdentExpr(string name) : name_(std::move(name)) {}

    void accept(AstVisitor* v) const override { v->visit_ident_expr(*this); }

    const string& get_name() const { return name_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_PRIMARY_EXPR_H_
