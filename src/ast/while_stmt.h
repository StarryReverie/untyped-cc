#ifndef COMPILER_SRC_AST_WHILE_STMT_H_
#define COMPILER_SRC_AST_WHILE_STMT_H_

#include "ast/node.h"

#include <memory>

namespace ast {

using std::unique_ptr;

class WhileStmt : public Stmt {
    unique_ptr<Expr> condition_;
    unique_ptr<Stmt> body_;

public:
    WhileStmt(unique_ptr<Expr> condition, unique_ptr<Stmt> body)
        : condition_(std::move(condition)), body_(std::move(body)) {}

    void accept(AstVisitor* v) const override { v->visit_while_stmt(*this); }

    const Expr& get_condition() const { return *condition_; }
    const Stmt& get_body() const { return *body_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_WHILE_STMT_H_
