#ifndef COMPILER_SRC_CODEGEN_CODEGEN_H_
#define COMPILER_SRC_CODEGEN_CODEGEN_H_

#include <string>

#include "ast/mod.h"
#include "codegen/context.h"

namespace codegen {

class CodeGenerator : public ast::AstVisitor {
public:
    void visit_const_expr(const ast::ConstExpr& node) override;
    void visit_ident_expr(const ast::IdentExpr& node) override;
    void visit_binary_expr(const ast::BinaryExpr& node) override;
    void visit_unary_expr(const ast::UnaryExpr& node) override;
    void visit_call_expr(const ast::CallExpr& node) override;
    void visit_var_decl_stmt(const ast::VarDeclStmt& node) override;
    void visit_assign_stmt(const ast::AssignStmt& node) override;
    void visit_return_stmt(const ast::ReturnStmt& node) override;
    void visit_if_stmt(const ast::IfStmt& node) override;
    void visit_while_stmt(const ast::WhileStmt& node) override;
    void visit_break_stmt(const ast::BreakStmt& node) override;
    void visit_continue_stmt(const ast::ContinueStmt& node) override;
    void visit_block_stmt(const ast::BlockStmt& node) override;
    void visit_expr_stmt(const ast::ExprStmt& node) override;
    void visit_func_def(const ast::FuncDef& node) override;
    void visit_program(const ast::Program& node) override;

    auto result() const -> std::string;

private:
    void emit(const std::string& line);
    void count_vars(const ast::Stmt& stmt);
    void count_vars_block(const ast::BlockStmt& block);

    CodegenContext ctx_;
    std::string out_;
    int total_vars_ = 0;
};

auto generate(const ast::Program& program) -> std::string;

}  // namespace codegen

#endif  // COMPILER_SRC_CODEGEN_CODEGEN_H_
