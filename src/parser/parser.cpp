#include "parser/parser.h"

#include <cstdlib>

namespace parser {

using lexer::TokenType;
using std::size_t;
using std::string;
using std::unique_ptr;
using std::vector;

Parser::Parser(vector<lexer::Token> tokens)
    : tokens_(std::move(tokens)), pos_(0) {}

auto Parser::parse() -> ast::Program {
    vector<unique_ptr<ast::FuncDef>> funcs;
    while (!check(TokenType::Eof)) {
        funcs.push_back(parse_func_def());
    }
    return ast::Program(std::move(funcs));
}

auto Parser::peek() -> const lexer::Token& {
    return tokens_[pos_];
}

auto Parser::advance() -> const lexer::Token& {
    auto& tok = tokens_[pos_];
    if (pos_ < tokens_.size() - 1) {
        ++pos_;
    }
    return tok;
}

auto Parser::expect(lexer::TokenType type) -> const lexer::Token& {
    if (!check(type)) {
        auto got = peek();
        throw ParseError(
            "expected token but got '" + got.literal + "'");
    }
    return advance();
}

auto Parser::match(lexer::TokenType type) -> bool {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

auto Parser::check(lexer::TokenType type) -> bool {
    return peek().type == type;
}

auto Parser::parse_func_def() -> unique_ptr<ast::FuncDef> {
    string ret_type;
    if (check(TokenType::KeywordInt)) {
        ret_type = advance().literal;
    } else if (check(TokenType::KeywordVoid)) {
        ret_type = advance().literal;
    } else {
        throw ParseError(
            "expected 'int' or 'void' in function definition");
    }

    auto name = expect(TokenType::Identifier).literal;
    expect(TokenType::LParen);

    vector<string> params;
    if (!check(TokenType::RParen)) {
        expect(TokenType::KeywordInt);
        params.push_back(expect(TokenType::Identifier).literal);
        while (match(TokenType::Comma)) {
            expect(TokenType::KeywordInt);
            params.push_back(expect(TokenType::Identifier).literal);
        }
    }
    expect(TokenType::RParen);

    auto body = parse_block();
    return std::make_unique<ast::FuncDef>(
        std::move(ret_type), std::move(name),
        std::move(params), std::move(body));
}

auto Parser::parse_block() -> unique_ptr<ast::BlockStmt> {
    expect(TokenType::LBrace);
    vector<unique_ptr<ast::Stmt>> stmts;
    while (!check(TokenType::RBrace)) {
        stmts.push_back(parse_statement());
    }
    expect(TokenType::RBrace);
    return std::make_unique<ast::BlockStmt>(std::move(stmts));
}

auto Parser::parse_statement() -> unique_ptr<ast::Stmt> {
    if (check(TokenType::KeywordInt)) {
        return parse_var_decl();
    }
    if (check(TokenType::KeywordIf)) {
        return parse_if_stmt();
    }
    if (check(TokenType::KeywordWhile)) {
        return parse_while_stmt();
    }
    if (check(TokenType::KeywordReturn)) {
        return parse_return_stmt();
    }
    if (check(TokenType::KeywordBreak)) {
        advance();
        expect(TokenType::Semi);
        return std::make_unique<ast::BreakStmt>();
    }
    if (check(TokenType::KeywordContinue)) {
        advance();
        expect(TokenType::Semi);
        return std::make_unique<ast::ContinueStmt>();
    }
    if (check(TokenType::LBrace)) {
        return parse_block();
    }

    if (check(TokenType::Identifier) &&
        pos_ + 1 < tokens_.size() &&
        tokens_[pos_ + 1].type == TokenType::Assign) {
        auto name = advance().literal;
        advance();
        auto value = parse_expression();
        expect(TokenType::Semi);
        return std::make_unique<ast::AssignStmt>(
            std::move(name), std::move(value));
    }

    auto expr = parse_expression();
    expect(TokenType::Semi);
    return std::make_unique<ast::ExprStmt>(std::move(expr));
}

auto Parser::parse_var_decl() -> unique_ptr<ast::VarDeclStmt> {
    expect(TokenType::KeywordInt);

    vector<ast::VarDecl> decls;
    do {
        auto name = expect(TokenType::Identifier).literal;
        unique_ptr<ast::Expr> init;
        if (match(TokenType::Assign)) {
            init = parse_expression();
        }
        decls.push_back({std::move(name), std::move(init)});
    } while (match(TokenType::Comma));

    expect(TokenType::Semi);
    return std::make_unique<ast::VarDeclStmt>(std::move(decls));
}

auto Parser::parse_if_stmt() -> unique_ptr<ast::IfStmt> {
    expect(TokenType::KeywordIf);
    expect(TokenType::LParen);
    auto cond = parse_expression();
    expect(TokenType::RParen);

    auto then_branch = parse_statement();

    unique_ptr<ast::Stmt> else_branch;
    if (match(TokenType::KeywordElse)) {
        else_branch = parse_statement();
    }

    return std::make_unique<ast::IfStmt>(
        std::move(cond), std::move(then_branch),
        std::move(else_branch));
}

auto Parser::parse_while_stmt() -> unique_ptr<ast::WhileStmt> {
    expect(TokenType::KeywordWhile);
    expect(TokenType::LParen);
    auto cond = parse_expression();
    expect(TokenType::RParen);
    auto body = parse_statement();
    return std::make_unique<ast::WhileStmt>(
        std::move(cond), std::move(body));
}

auto Parser::parse_return_stmt() -> unique_ptr<ast::ReturnStmt> {
    expect(TokenType::KeywordReturn);
    auto value = parse_expression();
    expect(TokenType::Semi);
    return std::make_unique<ast::ReturnStmt>(std::move(value));
}

auto Parser::parse_expression() -> unique_ptr<ast::Expr> {
    return parse_logical_or();
}

auto Parser::parse_logical_or() -> unique_ptr<ast::Expr> {
    auto left = parse_logical_and();
    while (check(TokenType::Or)) {
        auto op = advance().type;
        auto right = parse_logical_and();
        left = std::make_unique<ast::BinaryExpr>(
            op, std::move(left), std::move(right));
    }
    return left;
}

auto Parser::parse_logical_and() -> unique_ptr<ast::Expr> {
    auto left = parse_bitwise_or();
    while (check(TokenType::And)) {
        auto op = advance().type;
        auto right = parse_bitwise_or();
        left = std::make_unique<ast::BinaryExpr>(
            op, std::move(left), std::move(right));
    }
    return left;
}

auto Parser::parse_bitwise_or() -> unique_ptr<ast::Expr> {
    auto left = parse_bitwise_xor();
    while (check(TokenType::Pipe)) {
        auto op = advance().type;
        auto right = parse_bitwise_xor();
        left = std::make_unique<ast::BinaryExpr>(
            op, std::move(left), std::move(right));
    }
    return left;
}

auto Parser::parse_bitwise_xor() -> unique_ptr<ast::Expr> {
    auto left = parse_bitwise_and();
    while (check(TokenType::Caret)) {
        auto op = advance().type;
        auto right = parse_bitwise_and();
        left = std::make_unique<ast::BinaryExpr>(
            op, std::move(left), std::move(right));
    }
    return left;
}

auto Parser::parse_bitwise_and() -> unique_ptr<ast::Expr> {
    auto left = parse_equality();
    while (check(TokenType::Amp)) {
        auto op = advance().type;
        auto right = parse_equality();
        left = std::make_unique<ast::BinaryExpr>(
            op, std::move(left), std::move(right));
    }
    return left;
}

auto Parser::parse_equality() -> unique_ptr<ast::Expr> {
    auto left = parse_relational();
    while (check(TokenType::Eq) || check(TokenType::Ne)) {
        auto op = advance().type;
        auto right = parse_relational();
        left = std::make_unique<ast::BinaryExpr>(
            op, std::move(left), std::move(right));
    }
    return left;
}

auto Parser::parse_relational() -> unique_ptr<ast::Expr> {
    auto left = parse_additive();
    while (check(TokenType::Lt) || check(TokenType::Le) ||
           check(TokenType::Gt) || check(TokenType::Ge)) {
        auto op = advance().type;
        auto right = parse_additive();
        left = std::make_unique<ast::BinaryExpr>(
            op, std::move(left), std::move(right));
    }
    return left;
}

auto Parser::parse_additive() -> unique_ptr<ast::Expr> {
    auto left = parse_multiplicative();
    while (check(TokenType::Plus) || check(TokenType::Minus)) {
        auto op = advance().type;
        auto right = parse_multiplicative();
        left = std::make_unique<ast::BinaryExpr>(
            op, std::move(left), std::move(right));
    }
    return left;
}

auto Parser::parse_multiplicative() -> unique_ptr<ast::Expr> {
    auto left = parse_unary();
    while (check(TokenType::Star) || check(TokenType::Slash) ||
           check(TokenType::Percent)) {
        auto op = advance().type;
        auto right = parse_unary();
        left = std::make_unique<ast::BinaryExpr>(
            op, std::move(left), std::move(right));
    }
    return left;
}

auto Parser::parse_unary() -> unique_ptr<ast::Expr> {
    if (check(TokenType::Minus) || check(TokenType::Bang) ||
        check(TokenType::Tilde)) {
        auto op = advance().type;
        auto operand = parse_unary();
        return std::make_unique<ast::UnaryExpr>(
            op, std::move(operand));
    }
    return parse_primary();
}

auto Parser::parse_primary() -> unique_ptr<ast::Expr> {
    if (check(TokenType::IntConst)) {
        auto tok = advance();
        int val = std::atoi(tok.literal.c_str());
        return std::make_unique<ast::ConstExpr>(val);
    }

    if (check(TokenType::Identifier)) {
        auto tok = advance();
        auto name = tok.literal;

        if (match(TokenType::LParen)) {
            vector<unique_ptr<ast::Expr>> args;
            if (!check(TokenType::RParen)) {
                args.push_back(parse_expression());
                while (match(TokenType::Comma)) {
                    args.push_back(parse_expression());
                }
            }
            expect(TokenType::RParen);
            return std::make_unique<ast::CallExpr>(
                std::move(name), std::move(args));
        }

        return std::make_unique<ast::IdentExpr>(std::move(name));
    }

    if (match(TokenType::LParen)) {
        auto expr = parse_expression();
        expect(TokenType::RParen);
        return expr;
    }

    throw ParseError(
        "unexpected token '" + peek().literal + "'");
}

}  // namespace parser
