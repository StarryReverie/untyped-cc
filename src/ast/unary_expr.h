#ifndef COMPILER_SRC_AST_UNARY_EXPR_H_
#define COMPILER_SRC_AST_UNARY_EXPR_H_

#include "ast/node.h"
#include "lexer/token.h"

#include <memory>

namespace ast {

using lexer::TokenType;
using std::unique_ptr;

class UnaryExpr : public Expr {
    TokenType op_;
    unique_ptr<Expr> operand_;

public:
    UnaryExpr(TokenType op, unique_ptr<Expr> operand)
        : op_(op), operand_(std::move(operand)) {}

    void accept(AstVisitor* v) const override { v->visit_unary_expr(*this); }

    TokenType get_op() const { return op_; }
    const Expr& get_operand() const { return *operand_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_UNARY_EXPR_H_
