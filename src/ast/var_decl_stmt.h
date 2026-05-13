#ifndef COMPILER_SRC_AST_VAR_DECL_STMT_H_
#define COMPILER_SRC_AST_VAR_DECL_STMT_H_

#include "ast/node.h"

#include <memory>
#include <string>
#include <vector>

namespace ast {

using std::string;
using std::unique_ptr;
using std::vector;

struct VarDecl {
    string name;
    unique_ptr<Expr> init;
};

class VarDeclStmt : public Stmt {
    vector<VarDecl> decls_;

public:
    explicit VarDeclStmt(vector<VarDecl> decls) : decls_(std::move(decls)) {}

    void accept(AstVisitor* v) const override { v->visit_var_decl_stmt(*this); }

    const vector<VarDecl>& get_decls() const { return decls_; }
};

}  // namespace ast

#endif  // COMPILER_SRC_AST_VAR_DECL_STMT_H_
