#ifndef COMPILER_SRC_AST_BINARY_EXPR_H_
#define COMPILER_SRC_AST_BINARY_EXPR_H_

#include "ast/node.h"
#include "lexer/token.h"

#include <memory>

namespace ast {

using lexer::TokenType;
using std::unique_ptr;

class BinaryExpr : public Expr {
    TokenType op_;
    unique_ptr<Expr> left_;
    unique_ptr<Expr> right_;

public:
    BinaryExpr(TokenType op, unique_ptr<Expr> left, unique_ptr<Expr> right)
        : op_(op), left_(std::move(left)), right_(std::move(right)) {}

    void accept(AstVisitor* v) const override { v->visit_binary_expr(*this); }

    TokenType get_op() const { return op_; }
    const Expr& get_left() const { return *left_; }
    const Expr& get_right() const { return *right_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_BINARY_EXPR_H_
