#ifndef COMPILER_SRC_AST_PROGRAM_H_
#define COMPILER_SRC_AST_PROGRAM_H_

#include "ast/func_def.h"
#include "ast/node.h"

#include <memory>
#include <vector>

namespace ast {

using std::unique_ptr;
using std::vector;

class Program : public AstNode {
    vector<unique_ptr<FuncDef>> functions_;

public:
    explicit Program(vector<unique_ptr<FuncDef>> functions)
        : functions_(std::move(functions)) {}

    void accept(AstVisitor* v) const override { v->visit_program(*this); }

    const vector<unique_ptr<FuncDef>>& get_functions() const { return functions_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_PROGRAM_H_
