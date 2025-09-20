#ifndef EXPR_HPP
#define EXPR_HPP

#include "Token.hpp"
#include <any>
#include <vector>

struct Binary;
struct Grouping;
struct Literal;
struct Unary;
struct Variable;
struct Assign;
struct Call;

struct ExprVisitor {
  virtual std::any visitBinaryExpr(const Binary &expr) = 0;
  virtual std::any visitGroupingExpr(const Grouping &expr) = 0;
  virtual std::any visitLiteralExpr(const Literal &expr) = 0;
  virtual std::any visitUnaryExpr(const Unary &expr) = 0;
  virtual std::any visitVariableExpr(const Variable &expr) = 0;
  virtual std::any visitAssignExpr(const Assign &expr) = 0;
  virtual std::any visitCallExpr(const Call &expr) = 0;
};

struct Expr {
  virtual std::any accept(ExprVisitor &visitor) const = 0;
};

struct Binary : Expr {
  Binary(Expr *left, Token op, Expr *right)
      : left(left), op(op), right(right) {}

  std::any accept(ExprVisitor &visitor) const override {
    return visitor.visitBinaryExpr(*this);
  }

  Expr *left;
  Token op;
  Expr *right;
};

struct Grouping : Expr {
  Grouping(Expr *expression) : expression(expression) {}

  std::any accept(ExprVisitor &visitor) const override {
    return visitor.visitGroupingExpr(*this);
  }

  Expr *expression;
};

struct Literal : Expr {
  Literal(std::any value) : value(value) {}

  std::any accept(ExprVisitor &visitor) const override {
    return visitor.visitLiteralExpr(*this);
  }

  std::any value;
};

struct Unary : Expr {
  Unary(Token op, Expr *right) : op(op), right(right) {}

  std::any accept(ExprVisitor &visitor) const override {
    return visitor.visitUnaryExpr(*this);
  }

  Token op;
  Expr *right;
};

struct Variable : Expr {
  Variable(Token name) : name(name) {}

  std::any accept(ExprVisitor &visitor) const override {
    return visitor.visitVariableExpr(*this);
  }

  Token name;
};

struct Assign : Expr {
    Assign(Token name, Expr* value) : name(name), value(value) {}

    std::any accept(ExprVisitor& visitor) const override {
        return visitor.visitAssignExpr(*this);
    }

    Token name;
    Expr* value;
};

struct Call : Expr {
    Call(Expr* callee, Token paren, const std::vector<Expr*>& arguments)
        : callee(callee), paren(paren), arguments(arguments) {}

    std::any accept(ExprVisitor& visitor) const override {
        return visitor.visitCallExpr(*this);
    }

    Expr* callee;
    Token paren;
    const std::vector<Expr*> arguments;
};

#endif
