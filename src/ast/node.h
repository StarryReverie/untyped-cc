#ifndef COMPILER_SRC_AST_NODE_H_
#define COMPILER_SRC_AST_NODE_H_

namespace ast {

class ConstExpr;
class IdentExpr;
class BinaryExpr;
class UnaryExpr;
class CallExpr;
class VarDeclStmt;
class AssignStmt;
class ReturnStmt;
class IfStmt;
class WhileStmt;
class BreakStmt;
class ContinueStmt;
class BlockStmt;
class ExprStmt;
class FuncDef;
class Program;

class AstVisitor {
public:
    virtual ~AstVisitor() = default;

    virtual void visit_const_expr(const ConstExpr&) = 0;
    virtual void visit_ident_expr(const IdentExpr&) = 0;
    virtual void visit_binary_expr(const BinaryExpr&) = 0;
    virtual void visit_unary_expr(const UnaryExpr&) = 0;
    virtual void visit_call_expr(const CallExpr&) = 0;
    virtual void visit_var_decl_stmt(const VarDeclStmt&) = 0;
    virtual void visit_assign_stmt(const AssignStmt&) = 0;
    virtual void visit_return_stmt(const ReturnStmt&) = 0;
    virtual void visit_if_stmt(const IfStmt&) = 0;
    virtual void visit_while_stmt(const WhileStmt&) = 0;
    virtual void visit_break_stmt(const BreakStmt&) = 0;
    virtual void visit_continue_stmt(const ContinueStmt&) = 0;
    virtual void visit_block_stmt(const BlockStmt&) = 0;
    virtual void visit_expr_stmt(const ExprStmt&) = 0;
    virtual void visit_func_def(const FuncDef&) = 0;
    virtual void visit_program(const Program&) = 0;
};

class AstNode {
public:
    virtual ~AstNode() = default;
    virtual void accept(AstVisitor* visitor) const = 0;
};

class Expr : public AstNode {};
class Stmt : public AstNode {};

}  // namespace ast

#endif  // COMPILER_SRC_AST_NODE_H_
