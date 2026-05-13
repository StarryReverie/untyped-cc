#ifndef COMPILER_SRC_AST_CALL_EXPR_H_
#define COMPILER_SRC_AST_CALL_EXPR_H_

#include "ast/node.h"

#include <memory>
#include <string>
#include <vector>

namespace ast {

using std::string;
using std::unique_ptr;
using std::vector;

class CallExpr : public Expr {
    string callee_;
    vector<unique_ptr<Expr>> args_;

public:
    CallExpr(string callee, vector<unique_ptr<Expr>> args)
        : callee_(std::move(callee)), args_(std::move(args)) {}

    void accept(AstVisitor* v) const override { v->visit_call_expr(*this); }

    const string& get_callee() const { return callee_; }
    const vector<unique_ptr<Expr>>& get_args() const { return args_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_CALL_EXPR_H_
