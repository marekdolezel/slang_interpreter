#include "Parser.hpp"
#include "Stmt.hpp"
#include <vector>

Parser::Parser(const std::vector<Token> &tokens, Interpreter *interpreter)
    : tokens(tokens), interpreter(interpreter) {}

std::vector<Stmt*> Parser::parse() {
    std::vector<Stmt*> statements;
    while (!isAtEnd()) {
        statements.push_back(declaration());
    }
    return statements;
}

Stmt* Parser::declaration() {
    if (match({TokenType::Func})) return function("function");
    if (match({TokenType::Identifier})) {
        Token name = previous();
        if (match({TokenType::Assign})) {
            Expr* initializer = expression();
            return new Var(name, initializer);
        } else {
            // This is a bit of a hack to put the token back.
            current--;
        }
    }
    return statement();
}

Stmt* Parser::statement() {
    if (match({TokenType::If})) return ifStatement();
    if (match({TokenType::While})) return whileStatement();
    if (match({TokenType::Print})) return printStatement();
    if (match({TokenType::LeftBrace})) return new Block(block());
    return expressionStatement();
}

Stmt* Parser::ifStatement() {
    consume(TokenType::LeftParen, "Expect '(' after 'if'.");
    Expr* condition = expression();
    consume(TokenType::RightParen, "Expect ')' after if condition.");

    Stmt* thenBranch = statement();
    Stmt* elseBranch = nullptr;
    if (match({TokenType::Else})) {
        elseBranch = statement();
    }

    return new If(condition, thenBranch, elseBranch);
}

Stmt* Parser::whileStatement() {
    consume(TokenType::LeftParen, "Expect '(' after 'while'.");
    Expr* condition = expression();
    consume(TokenType::RightParen, "Expect ')' after while condition.");
    Stmt* body = statement();

    return new While(condition, body);
}

std::vector<Stmt*> Parser::block() {
    std::vector<Stmt*> statements;

    while (peek().type != TokenType::RightBrace && !isAtEnd()) {
        statements.push_back(declaration());
    }

    consume(TokenType::RightBrace, "Expect '}' after block.");
    return statements;
}

Stmt* Parser::printStatement() {
    Expr* value = expression();
    return new Print(value);
}

Stmt* Parser::expressionStatement() {
    Expr* expr = expression();
    return new Expression(expr);
}

Expr* Parser::expression() {
    return assignment();
}

Expr* Parser::call() {
    Expr* expr = primary();

    while (true) {
        if (match({TokenType::LeftParen})) {
            expr = finishCall(expr);
        } else {
            break;
        }
    }

    return expr;
}

Expr* Parser::finishCall(Expr* callee) {
    std::vector<Expr*> arguments;
    if (peek().type != TokenType::RightParen) {
        do {
            arguments.push_back(expression());
        } while (match({TokenType::Comma}));
    }

    Token paren = consume(TokenType::RightParen, "Expect ')' after arguments.");

    return new Call(callee, paren, arguments);
}

Stmt* Parser::function(const std::string& kind) {
    Token name = consume(TokenType::Identifier, "Expect " + kind + " name.");
    consume(TokenType::LeftParen, "Expect '(' after " + kind + " name.");
    std::vector<Token> parameters;
    if (peek().type != TokenType::RightParen) {
        do {
            parameters.push_back(consume(TokenType::Identifier, "Expect parameter name."));
        } while (match({TokenType::Comma}));
    }
    consume(TokenType::RightParen, "Expect ')' after parameters.");

    consume(TokenType::LeftBrace, "Expect '{' before " + kind + " body.");
    std::vector<Stmt*> body = block();
    return new Function(name, parameters, body);
}

Expr* Parser::assignment() {
    Expr* expr = equality();

    if (match({TokenType::Assign})) {
        Token equals = previous();
        Expr* value = assignment();

        if (dynamic_cast<Variable*>(expr)) {
            Token name = dynamic_cast<Variable*>(expr)->name;
            return new Assign(name, value);
        }

        throw std::runtime_error("Invalid assignment target.");
    }

    return expr;
}

Expr* Parser::equality() {
    Expr* expr = comparison();

    while (match({TokenType::NotEqual, TokenType::Equal})) {
        Token op = previous();
        Expr* right = comparison();
        expr = new Binary(expr, op, right);
    }

    return expr;
}

Expr* Parser::comparison() {
    Expr* expr = term();

    while (match({TokenType::GreaterThan, TokenType::GreaterThanOrEqual, TokenType::LessThan, TokenType::LessThanOrEqual})) {
        Token op = previous();
        Expr* right = term();
        expr = new Binary(expr, op, right);
    }

    return expr;
}

Expr* Parser::term() {
    Expr* expr = factor();

    while (match({TokenType::Minus, TokenType::Plus})) {
        Token op = previous();
        Expr* right = factor();
        expr = new Binary(expr, op, right);
    }

    return expr;
}

Expr* Parser::factor() {
    Expr* expr = unary();

    while (match({TokenType::Slash, TokenType::Star})) {
        Token op = previous();
        Expr* right = unary();
        expr = new Binary(expr, op, right);
    }

    return expr;
}

Expr* Parser::unary() {
    if (match({TokenType::NotEqual, TokenType::Minus})) {
        Token op = previous();
        Expr* right = unary();
        return new Unary(op, right);
    }

    return call();
}

Expr* Parser::primary() {
    if (match({TokenType::False})) return new Literal(false);
    if (match({TokenType::True})) return new Literal(true);

    if (match({TokenType::Number, TokenType::String})) {
        // Super naive, doesn't handle negative numbers
        if(previous().type == TokenType::Number) {
            return new Literal(stod(previous().lexeme));
        }
        return new Literal(previous().lexeme);
    }

    if (match({TokenType::Identifier})) {
        return new Variable(previous());
    }

    if (match({TokenType::LeftParen})) {
        Expr* expr = expression();
        consume(TokenType::RightParen, "Expect ')' after expression.");
        return new Grouping(expr);
    }

    throw std::runtime_error("Expect expression.");
}

bool Parser::match(const std::vector<TokenType>& types) {
    for (TokenType type : types) {
        if (peek().type == type) {
            advance();
            return true;
        }
    }

    return false;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (peek().type == type) return advance();
    throw std::runtime_error(message);
}


Token Parser::advance() {
    if (!isAtEnd()) current++;
    return previous();
}

bool Parser::isAtEnd() {
    return peek().type == TokenType::EndOfFile;
}

Token Parser::peek() {
    return tokens[current];
}

Token Parser::previous() {
    return tokens[current - 1];
}
