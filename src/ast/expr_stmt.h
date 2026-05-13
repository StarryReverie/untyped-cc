#ifndef COMPILER_SRC_AST_EXPR_STMT_H_
#define COMPILER_SRC_AST_EXPR_STMT_H_

#include "ast/node.h"

#include <memory>

namespace ast {

using std::unique_ptr;

class ExprStmt : public Stmt {
    unique_ptr<Expr> expr_;

public:
    explicit ExprStmt(unique_ptr<Expr> expr) : expr_(std::move(expr)) {}

    void accept(AstVisitor* v) const override { v->visit_expr_stmt(*this); }

    const Expr& get_expr() const { return *expr_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_EXPR_STMT_H_
