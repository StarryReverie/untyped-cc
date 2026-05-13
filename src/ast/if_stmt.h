#ifndef COMPILER_SRC_AST_IF_STMT_H_
#define COMPILER_SRC_AST_IF_STMT_H_

#include "ast/node.h"

#include <memory>

namespace ast {

using std::unique_ptr;

class IfStmt : public Stmt {
    unique_ptr<Expr> condition_;
    unique_ptr<Stmt> then_branch_;
    unique_ptr<Stmt> else_branch_;

public:
    IfStmt(unique_ptr<Expr> condition,
           unique_ptr<Stmt> then_branch,
           unique_ptr<Stmt> else_branch)
        : condition_(std::move(condition)),
          then_branch_(std::move(then_branch)),
          else_branch_(std::move(else_branch)) {}

    void accept(AstVisitor* v) const override { v->visit_if_stmt(*this); }

    const Expr& get_condition() const { return *condition_; }
    const Stmt& get_then() const { return *then_branch_; }
    const Stmt* get_else() const { return else_branch_.get(); }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_IF_STMT_H_
