#ifndef COMPILER_SRC_AST_ASSIGN_STMT_H_
#define COMPILER_SRC_AST_ASSIGN_STMT_H_

#include "ast/node.h"

#include <memory>
#include <string>

namespace ast {

using std::string;
using std::unique_ptr;

class AssignStmt : public Stmt {
    string target_;
    unique_ptr<Expr> value_;

public:
    AssignStmt(string target, unique_ptr<Expr> value)
        : target_(std::move(target)), value_(std::move(value)) {}

    void accept(AstVisitor* v) const override { v->visit_assign_stmt(*this); }

    const string& get_target() const { return target_; }
    const Expr& get_value() const { return *value_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_ASSIGN_STMT_H_
