#ifndef COMPILER_SRC_AST_FUNC_DEF_H_
#define COMPILER_SRC_AST_FUNC_DEF_H_

#include "ast/block_stmt.h"
#include "ast/node.h"

#include <memory>
#include <string>
#include <vector>

namespace ast {

using std::string;
using std::unique_ptr;
using std::vector;

class FuncDef : public AstNode {
    string return_type_;
    string name_;
    vector<string> params_;
    unique_ptr<BlockStmt> body_;

public:
    FuncDef(string return_type,
            string name,
            vector<string> params,
            unique_ptr<BlockStmt> body)
        : return_type_(std::move(return_type)),
          name_(std::move(name)),
          params_(std::move(params)),
          body_(std::move(body)) {}

    void accept(AstVisitor* v) const override { v->visit_func_def(*this); }

    const string& get_return_type() const { return return_type_; }
    const string& get_name() const { return name_; }
    const vector<string>& get_params() const { return params_; }
    const BlockStmt& get_body() const { return *body_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_FUNC_DEF_H_
