#ifndef COMPILER_SRC_AST_LOOP_CONTROL_STMT_H_
#define COMPILER_SRC_AST_LOOP_CONTROL_STMT_H_

#include "ast/node.h"

namespace ast {

class BreakStmt : public Stmt {
public:
    void accept(AstVisitor* v) const override { v->visit(*this); }
};

class ContinueStmt : public Stmt {
public:
    void accept(AstVisitor* v) const override { v->visit(*this); }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_LOOP_CONTROL_STMT_H_
