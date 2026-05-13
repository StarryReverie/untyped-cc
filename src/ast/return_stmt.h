#ifndef COMPILER_SRC_AST_RETURN_STMT_H_
#define COMPILER_SRC_AST_RETURN_STMT_H_

#include "ast/node.h"

#include <memory>

namespace ast {

using std::unique_ptr;

class ReturnStmt : public Stmt {
    unique_ptr<Expr> value_;

public:
    explicit ReturnStmt(unique_ptr<Expr> value) : value_(std::move(value)) {}

    void accept(AstVisitor* v) const override { v->visit_return_stmt(*this); }

    const Expr& get_value() const { return *value_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_RETURN_STMT_H_
