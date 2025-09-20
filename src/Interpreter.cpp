#include "Interpreter.hpp"
#include "Lexer.hpp"
#include "Parser.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <any>

void Interpreter::interpret(const std::vector<Stmt*> &statements) {
    try {
        for (Stmt* statement : statements) {
            execute(statement);
        }
    } catch (const std::runtime_error& error) {
        std::cerr << error.what() << std::endl;
    }
}

void Interpreter::execute(Stmt* stmt) {
    stmt->accept(*this);
}

void Interpreter::visitExpressionStmt(const Expression &stmt) {
    evaluate(stmt.expression);
}

void Interpreter::visitPrintStmt(const Print &stmt) {
    std::any value = evaluate(stmt.expression);
    if (value.has_value()) {
        if (value.type() == typeid(double)) {
            std::cout << std::any_cast<double>(value) << std::endl;
        } else if (value.type() == typeid(bool)) {
            std::cout << (std::any_cast<bool>(value) ? "true" : "false") << std::endl;
        } else if (value.type() == typeid(std::string)) {
            std::cout << std::any_cast<std::string>(value) << std::endl;
        } else {
            std::cout << "nil" << std::endl;
        }
    }
}

Interpreter::Interpreter() {
    environment = new std::unordered_map<std::string, std::any>();
}

void Interpreter::visitFunctionStmt(const Function &stmt) {
    SlangFunction* function = new SlangFunction(&stmt);
    (*environment)[stmt.name.lexeme] = function;
}

std::any Interpreter::visitCallExpr(const Call &expr) {
    std::any callee = evaluate(expr.callee);

    std::vector<std::any> arguments;
    for (Expr* argument : expr.arguments) {
        arguments.push_back(evaluate(argument));
    }

    SlangFunction* function = std::any_cast<SlangFunction*>(callee);
    return function->call(*this, arguments);
}

void Interpreter::visitVarStmt(const Var &stmt) {
    std::any value = nullptr;
    if (stmt.initializer != nullptr) {
        value = evaluate(stmt.initializer);
    }

    (*environment)[stmt.name.lexeme] = value;
}

void Interpreter::visitBlockStmt(const Block &stmt) {
    for (const auto& statement : stmt.statements) {
        execute(statement);
    }
}

void Interpreter::visitIfStmt(const If &stmt) {
    if (isTruthy(evaluate(stmt.condition))) {
        execute(stmt.thenBranch);
    } else if (stmt.elseBranch != nullptr) {
        execute(stmt.elseBranch);
    }
}

void Interpreter::visitWhileStmt(const While &stmt) {
    while (isTruthy(evaluate(stmt.condition))) {
        execute(stmt.body);
    }
}

bool Interpreter::isTruthy(const std::any& object) {
    if (!object.has_value()) return false;
    if (object.type() == typeid(bool)) return std::any_cast<bool>(object);
    return true;
}

void Interpreter::executeBlock(const std::vector<Stmt*>& statements, std::unordered_map<std::string, std::any>* newEnvironment) {
    std::unordered_map<std::string, std::any>* previous = this->environment;
    this->environment = newEnvironment;

    for (const auto& statement : statements) {
        execute(statement);
    }

    delete this->environment;
    this->environment = previous;
}


std::any Interpreter::evaluate(Expr* expr) {
    return expr->accept(*this);
}

std::any Interpreter::visitLiteralExpr(const Literal &expr) {
    return expr.value;
}

std::any Interpreter::visitGroupingExpr(const Grouping &expr) {
    return evaluate(expr.expression);
}

std::any Interpreter::visitUnaryExpr(const Unary &expr) {
    std::any right = evaluate(expr.right);

    switch (expr.op.type) {
        case TokenType::Minus:
            if (right.type() == typeid(double)) {
                return -std::any_cast<double>(right);
            }
            break;
        case TokenType::NotEqual: // Using '!' as logical NOT
            if (right.type() == typeid(bool)) {
                return !std::any_cast<bool>(right);
            }
            break;
        default:
            break;
    }

    return nullptr; // Error
}

std::any Interpreter::visitVariableExpr(const Variable &expr) {
    return (*environment)[expr.name.lexeme];
}

std::any Interpreter::visitAssignExpr(const Assign &expr) {
    std::any value = evaluate(expr.value);
    (*environment)[expr.name.lexeme] = value;
    return value;
}

std::any Interpreter::visitBinaryExpr(const Binary &expr) {
    std::any left = evaluate(expr.left);
    std::any right = evaluate(expr.right);

    switch (expr.op.type) {
        case TokenType::Plus:
            if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return std::any_cast<double>(left) + std::any_cast<double>(right);
            }
            if (left.type() == typeid(std::string) && right.type() == typeid(std::string)) {
                return std::any_cast<std::string>(left) + std::any_cast<std::string>(right);
            }
            break;
        case TokenType::Minus:
            if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return std::any_cast<double>(left) - std::any_cast<double>(right);
            }
            break;
        case TokenType::Star:
            if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return std::any_cast<double>(left) * std::any_cast<double>(right);
            }
            break;
        case TokenType::Slash:
            if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return std::any_cast<double>(left) / std::any_cast<double>(right);
            }
            break;
        case TokenType::GreaterThan:
            if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return std::any_cast<double>(left) > std::any_cast<double>(right);
            }
            break;
        case TokenType::GreaterThanOrEqual:
            if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return std::any_cast<double>(left) >= std::any_cast<double>(right);
            }
            break;
        case TokenType::LessThan:
            if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return std::any_cast<double>(left) < std::any_cast<double>(right);
            }
            break;
        case TokenType::LessThanOrEqual:
            if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return std::any_cast<double>(left) <= std::any_cast<double>(right);
            }
            break;
        case TokenType::Equal:
             if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return std::any_cast<double>(left) == std::any_cast<double>(right);
            }
             if (left.type() == typeid(bool) && right.type() == typeid(bool)) {
                return std::any_cast<bool>(left) == std::any_cast<bool>(right);
            }
             if (left.type() == typeid(std::string) && right.type() == typeid(std::string)) {
                return std::any_cast<std::string>(left) == std::any_cast<std::string>(right);
            }
            break;
        case TokenType::NotEqual:
             if (left.type() == typeid(double) && right.type() == typeid(double)) {
                return std::any_cast<double>(left) != std::any_cast<double>(right);
            }
             if (left.type() == typeid(bool) && right.type() == typeid(bool)) {
                return std::any_cast<bool>(left) != std::any_cast<bool>(right);
            }
             if (left.type() == typeid(std::string) && right.type() == typeid(std::string)) {
                return std::any_cast<std::string>(left) != std::any_cast<std::string>(right);
            }
            break;
        default:
            break;
    }

    return nullptr; // Error
}


void run(const std::string& source) {
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.scanTokens();
    Interpreter interpreter;
    Parser parser(tokens, &interpreter);
    std::vector<Stmt*> statements = parser.parse();
    interpreter.interpret(statements);
}

void runFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "Could not open file: " << path << std::endl;
        return;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    run(buffer.str());
}

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cout << "Usage: slang [script]" << std::endl;
        return 1;
    } else if (argc == 2) {
        runFile(argv[1]);
    } else {
        run("print \"Hello, Slang!\";");
    }
    return 0;
}
