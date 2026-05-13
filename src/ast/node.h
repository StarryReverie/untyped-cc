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

    virtual void visit(const ConstExpr&) = 0;
    virtual void visit(const IdentExpr&) = 0;
    virtual void visit(const BinaryExpr&) = 0;
    virtual void visit(const UnaryExpr&) = 0;
    virtual void visit(const CallExpr&) = 0;
    virtual void visit(const VarDeclStmt&) = 0;
    virtual void visit(const AssignStmt&) = 0;
    virtual void visit(const ReturnStmt&) = 0;
    virtual void visit(const IfStmt&) = 0;
    virtual void visit(const WhileStmt&) = 0;
    virtual void visit(const BreakStmt&) = 0;
    virtual void visit(const ContinueStmt&) = 0;
    virtual void visit(const BlockStmt&) = 0;
    virtual void visit(const ExprStmt&) = 0;
    virtual void visit(const FuncDef&) = 0;
    virtual void visit(const Program&) = 0;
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
