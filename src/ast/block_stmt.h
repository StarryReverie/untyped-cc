#ifndef COMPILER_SRC_AST_BLOCK_STMT_H_
#define COMPILER_SRC_AST_BLOCK_STMT_H_

#include "ast/node.h"

#include <memory>
#include <vector>

namespace ast {

using std::unique_ptr;
using std::vector;

class BlockStmt : public Stmt {
    vector<unique_ptr<Stmt>> stmts_;

public:
    explicit BlockStmt(vector<unique_ptr<Stmt>> stmts) : stmts_(std::move(stmts)) {}

    void accept(AstVisitor* v) const override { v->visit_block_stmt(*this); }

    const vector<unique_ptr<Stmt>>& get_stmts() const { return stmts_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_BLOCK_STMT_H_
