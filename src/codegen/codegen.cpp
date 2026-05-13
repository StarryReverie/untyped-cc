#include "codegen/codegen.h"

#include <sstream>

namespace codegen {

using lexer::TokenType;
using std::string;
using std::to_string;
using std::unique_ptr;
using std::vector;

void CodeGenerator::emit(const string& line) {
    out_ += line;
    out_ += '\n';
}

void CodeGenerator::count_vars(const ast::Stmt& stmt) {
    class VarCounter : public ast::AstVisitor {
    public:
        int count = 0;
        void visit_const_expr(const ast::ConstExpr&) override {}
        void visit_ident_expr(const ast::IdentExpr&) override {}
        void visit_binary_expr(const ast::BinaryExpr& n) override {
            n.get_left().accept(this);
            n.get_right().accept(this);
        }
        void visit_unary_expr(const ast::UnaryExpr& n) override {
            n.get_operand().accept(this);
        }
        void visit_call_expr(const ast::CallExpr& n) override {
            for (auto& a : n.get_args()) {
                a->accept(this);
            }
        }
        void visit_var_decl_stmt(const ast::VarDeclStmt& n) override {
            count += static_cast<int>(n.get_decls().size());
            for (auto& d : n.get_decls()) {
                if (d.init) {
                    d.init->accept(this);
                }
            }
        }
        void visit_assign_stmt(const ast::AssignStmt& n) override {
            n.get_value().accept(this);
        }
        void visit_return_stmt(const ast::ReturnStmt& n) override {
            n.get_value().accept(this);
        }
        void visit_if_stmt(const ast::IfStmt& n) override {
            n.get_condition().accept(this);
            n.get_then().accept(this);
            if (n.get_else()) {
                n.get_else()->accept(this);
            }
        }
        void visit_while_stmt(const ast::WhileStmt& n) override {
            n.get_condition().accept(this);
            n.get_body().accept(this);
        }
        void visit_break_stmt(const ast::BreakStmt&) override {}
        void visit_continue_stmt(const ast::ContinueStmt&) override {}
        void visit_block_stmt(const ast::BlockStmt& n) override {
            for (auto& s : n.get_stmts()) {
                s->accept(this);
            }
        }
        void visit_expr_stmt(const ast::ExprStmt& n) override {
            n.get_expr().accept(this);
        }
        void visit_func_def(const ast::FuncDef&) override {}
        void visit_program(const ast::Program&) override {}
    };

    VarCounter counter;
    stmt.accept(&counter);
    total_vars_ += counter.count;
}

void CodeGenerator::count_vars_block(const ast::BlockStmt& block) {
    for (auto& s : block.get_stmts()) {
        count_vars(*s);
    }
}

void CodeGenerator::visit_const_expr(const ast::ConstExpr& node) {
    emit("    push " + to_string(node.get_value()));
}

void CodeGenerator::visit_ident_expr(const ast::IdentExpr& node) {
    auto offset = ctx_.lookup_variable(node.get_name());
    emit("    push DWORD PTR [ebp-" + to_string(offset) + "]");
}

void CodeGenerator::visit_binary_expr(const ast::BinaryExpr& node) {
    auto op = node.get_op();

    if (op == TokenType::And) {
        auto false_label = ctx_.next_label("and_false");
        auto end_label = ctx_.next_label("and_end");
        node.get_left().accept(this);
        emit("    pop eax");
        emit("    cmp eax, 0");
        emit("    je " + false_label);
        node.get_right().accept(this);
        emit("    pop eax");
        emit("    cmp eax, 0");
        emit("    je " + false_label);
        emit("    push 1");
        emit("    jmp " + end_label);
        emit(false_label + ":");
        emit("    push 0");
        emit(end_label + ":");
        return;
    }

    if (op == TokenType::Or) {
        auto true_label = ctx_.next_label("or_true");
        auto end_label = ctx_.next_label("or_end");
        node.get_left().accept(this);
        emit("    pop eax");
        emit("    cmp eax, 0");
        emit("    jne " + true_label);
        node.get_right().accept(this);
        emit("    pop eax");
        emit("    cmp eax, 0");
        emit("    jne " + true_label);
        emit("    push 0");
        emit("    jmp " + end_label);
        emit(true_label + ":");
        emit("    push 1");
        emit(end_label + ":");
        return;
    }

    node.get_left().accept(this);
    node.get_right().accept(this);
    emit("    pop ebx");
    emit("    pop eax");

    switch (op) {
    case TokenType::Plus:
        emit("    add eax, ebx");
        break;
    case TokenType::Minus:
        emit("    sub eax, ebx");
        break;
    case TokenType::Star:
        emit("    imul eax, ebx");
        break;
    case TokenType::Slash:
        emit("    cdq");
        emit("    idiv ebx");
        break;
    case TokenType::Percent:
        emit("    cdq");
        emit("    idiv ebx");
        emit("    mov eax, edx");
        break;
    case TokenType::Lt:
        emit("    cmp eax, ebx");
        emit("    setl al");
        emit("    movzx eax, al");
        break;
    case TokenType::Le:
        emit("    cmp eax, ebx");
        emit("    setle al");
        emit("    movzx eax, al");
        break;
    case TokenType::Gt:
        emit("    cmp eax, ebx");
        emit("    setg al");
        emit("    movzx eax, al");
        break;
    case TokenType::Ge:
        emit("    cmp eax, ebx");
        emit("    setge al");
        emit("    movzx eax, al");
        break;
    case TokenType::Eq:
        emit("    cmp eax, ebx");
        emit("    sete al");
        emit("    movzx eax, al");
        break;
    case TokenType::Ne:
        emit("    cmp eax, ebx");
        emit("    setne al");
        emit("    movzx eax, al");
        break;
    case TokenType::Amp:
        emit("    and eax, ebx");
        break;
    case TokenType::Pipe:
        emit("    or eax, ebx");
        break;
    case TokenType::Caret:
        emit("    xor eax, ebx");
        break;
    default:
        break;
    }

    emit("    push eax");
}

void CodeGenerator::visit_unary_expr(const ast::UnaryExpr& node) {
    node.get_operand().accept(this);
    emit("    pop eax");

    switch (node.get_op()) {
    case TokenType::Minus:
        emit("    neg eax");
        break;
    case TokenType::Bang:
        emit("    cmp eax, 0");
        emit("    sete al");
        emit("    movzx eax, al");
        break;
    case TokenType::Tilde:
        emit("    not eax");
        break;
    default:
        break;
    }

    emit("    push eax");
}

void CodeGenerator::visit_call_expr(const ast::CallExpr& node) {
    auto& args = node.get_args();
    for (int i = static_cast<int>(args.size()) - 1; i >= 0; --i) {
        args[static_cast<size_t>(i)]->accept(this);
    }

    if (node.get_callee() == "println_int") {
        emit("    push offset format_str");
        emit("    call printf");
        auto cleanup = static_cast<int>(args.size()) * 4 + 4;
        emit("    add esp, " + to_string(cleanup));
    } else {
        emit("    call " + node.get_callee());
        auto cleanup = static_cast<int>(args.size()) * 4;
        emit("    add esp, " + to_string(cleanup));
    }

    emit("    push eax");
}

void CodeGenerator::visit_var_decl_stmt(const ast::VarDeclStmt& node) {
    for (auto& decl : node.get_decls()) {
        auto offset = ctx_.alloc_variable(decl.name);
        if (decl.init) {
            decl.init->accept(this);
            emit("    pop eax");
            emit("    mov DWORD PTR [ebp-" + to_string(offset) + "], eax");
        }
    }
}

void CodeGenerator::visit_assign_stmt(const ast::AssignStmt& node) {
    node.get_value().accept(this);
    auto offset = ctx_.lookup_variable(node.get_target());
    emit("    pop eax");
    emit("    mov DWORD PTR [ebp-" + to_string(offset) + "], eax");
}

void CodeGenerator::visit_return_stmt(const ast::ReturnStmt& node) {
    node.get_value().accept(this);
    emit("    pop eax");
    emit("    leave");
    emit("    ret");
}

void CodeGenerator::visit_if_stmt(const ast::IfStmt& node) {
    node.get_condition().accept(this);
    emit("    pop eax");
    emit("    cmp eax, 0");

    if (node.get_else()) {
        auto else_label = ctx_.next_label("else");
        auto end_label = ctx_.next_label("if_end");
        emit("    je " + else_label);
        node.get_then().accept(this);
        emit("    jmp " + end_label);
        emit(else_label + ":");
        node.get_else()->accept(this);
        emit(end_label + ":");
    } else {
        auto end_label = ctx_.next_label("if_end");
        emit("    je " + end_label);
        node.get_then().accept(this);
        emit(end_label + ":");
    }
}

void CodeGenerator::visit_while_stmt(const ast::WhileStmt& node) {
    auto cond_label = ctx_.next_label("while_cond");
    auto end_label = ctx_.next_label("while_end");

    ctx_.push_while_label(cond_label, end_label);

    emit(cond_label + ":");
    node.get_condition().accept(this);
    emit("    pop eax");
    emit("    cmp eax, 0");
    emit("    je " + end_label);
    node.get_body().accept(this);
    emit("    jmp " + cond_label);
    emit(end_label + ":");

    ctx_.pop_while_label();
}

void CodeGenerator::visit_break_stmt(const ast::BreakStmt&) {
    emit("    jmp " + ctx_.current_while_end());
}

void CodeGenerator::visit_continue_stmt(const ast::ContinueStmt&) {
    emit("    jmp " + ctx_.current_while_cond());
}

void CodeGenerator::visit_block_stmt(const ast::BlockStmt& node) {
    for (auto& stmt : node.get_stmts()) {
        stmt->accept(this);
    }
}

void CodeGenerator::visit_expr_stmt(const ast::ExprStmt& node) {
    node.get_expr().accept(this);
    emit("    pop eax");
}

void CodeGenerator::visit_func_def(const ast::FuncDef& node) {
    ctx_.reset();
    total_vars_ = 0;

    count_vars_block(node.get_body());

    for (auto& param : node.get_params()) {
        (void)ctx_.alloc_variable(param);
    }

    emit(node.get_name() + ":");
    emit("    push ebp");
    emit("    mov ebp, esp");

    auto frame_size = total_vars_ * 4;
    auto params_count = static_cast<int>(node.get_params().size());
    auto total_frame = frame_size + params_count * 4;
    if (total_frame > 0) {
        emit("    sub esp, " + to_string(total_frame));
    }

    int param_offset = 8;
    for (auto& param : node.get_params()) {
        auto local_offset = ctx_.lookup_variable(param);
        emit("    mov eax, DWORD PTR [ebp+" + to_string(param_offset) + "]");
        emit("    mov DWORD PTR [ebp-" + to_string(local_offset) + "], eax");
        param_offset += 4;
    }

    node.get_body().accept(this);

    if (node.get_return_type() == "void") {
        emit("    leave");
        emit("    ret");
    }
}

void CodeGenerator::visit_program(const ast::Program& node) {
    emit(".intel_syntax noprefix");
    emit(".global main");

    bool has_println = false;
    for (auto& func : node.get_functions()) {
        auto& body = func->get_body();
        class PrintlnChecker : public ast::AstVisitor {
        public:
            bool found = false;
            void visit_const_expr(const ast::ConstExpr&) override {}
            void visit_ident_expr(const ast::IdentExpr&) override {}
            void visit_binary_expr(const ast::BinaryExpr& n) override {
                n.get_left().accept(this);
                n.get_right().accept(this);
            }
            void visit_unary_expr(const ast::UnaryExpr& n) override {
                n.get_operand().accept(this);
            }
            void visit_call_expr(const ast::CallExpr& n) override {
                if (n.get_callee() == "println_int") {
                    found = true;
                }
                for (auto& a : n.get_args()) {
                    a->accept(this);
                }
            }
            void visit_var_decl_stmt(const ast::VarDeclStmt& n) override {
                for (auto& d : n.get_decls()) {
                    if (d.init) {
                        d.init->accept(this);
                    }
                }
            }
            void visit_assign_stmt(const ast::AssignStmt& n) override {
                n.get_value().accept(this);
            }
            void visit_return_stmt(const ast::ReturnStmt& n) override {
                n.get_value().accept(this);
            }
            void visit_if_stmt(const ast::IfStmt& n) override {
                n.get_condition().accept(this);
                n.get_then().accept(this);
                if (n.get_else()) {
                    n.get_else()->accept(this);
                }
            }
            void visit_while_stmt(const ast::WhileStmt& n) override {
                n.get_condition().accept(this);
                n.get_body().accept(this);
            }
            void visit_break_stmt(const ast::BreakStmt&) override {}
            void visit_continue_stmt(const ast::ContinueStmt&) override {}
            void visit_block_stmt(const ast::BlockStmt& n) override {
                for (auto& s : n.get_stmts()) {
                    s->accept(this);
                }
            }
            void visit_expr_stmt(const ast::ExprStmt& n) override {
                n.get_expr().accept(this);
            }
            void visit_func_def(const ast::FuncDef&) override {}
            void visit_program(const ast::Program&) override {}
        };

        PrintlnChecker checker;
        body.accept(&checker);
        if (checker.found) {
            has_println = true;
        }
    }

    if (has_println) {
        emit(".data");
        emit("format_str:");
        emit("    .asciz \"%d\\n\"");
        emit(".extern printf");
    }

    emit(".text");
    for (auto& func : node.get_functions()) {
        func->accept(this);
    }
}

auto CodeGenerator::result() const -> string {
    return out_;
}

auto generate(const ast::Program& program) -> string {
    CodeGenerator gen;
    program.accept(&gen);
    return gen.result();
}

}  // namespace codegen
