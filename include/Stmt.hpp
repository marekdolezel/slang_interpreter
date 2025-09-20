#ifndef STMT_HPP
#define STMT_HPP

#include "Expr.hpp"
#include <vector>

struct Expression;
struct Print;
struct Var;
struct Block;
struct If;
struct While;
struct Function;

struct StmtVisitor {
  virtual void visitExpressionStmt(const Expression &stmt) = 0;
  virtual void visitPrintStmt(const Print &stmt) = 0;
  virtual void visitVarStmt(const Var &stmt) = 0;
  virtual void visitBlockStmt(const Block &stmt) = 0;
  virtual void visitIfStmt(const If &stmt) = 0;
  virtual void visitWhileStmt(const While &stmt) = 0;
  virtual void visitFunctionStmt(const Function &stmt) = 0;
};

struct Stmt {
  virtual void accept(StmtVisitor &visitor) const = 0;
};

struct Expression : Stmt {
  Expression(Expr *expression) : expression(expression) {}

  void accept(StmtVisitor &visitor) const override {
    visitor.visitExpressionStmt(*this);
  }

  Expr *expression;
};

struct Print : Stmt {
  Print(Expr *expression) : expression(expression) {}

  void accept(StmtVisitor &visitor) const override {
    visitor.visitPrintStmt(*this);
  }

  Expr *expression;
};

struct Var : Stmt {
  Var(Token name, Expr *initializer)
      : name(name), initializer(initializer) {}

  void accept(StmtVisitor &visitor) const override {
    visitor.visitVarStmt(*this);
  }

  Token name;
  Expr *initializer;
};

struct Block : Stmt {
  Block(const std::vector<Stmt*>& statements) : statements(statements) {}

  void accept(StmtVisitor &visitor) const override {
    visitor.visitBlockStmt(*this);
  }

  const std::vector<Stmt*> statements;
};

struct If : Stmt {
  If(Expr* condition, Stmt* thenBranch, Stmt* elseBranch)
      : condition(condition), thenBranch(thenBranch), elseBranch(elseBranch) {}

  void accept(StmtVisitor &visitor) const override {
    visitor.visitIfStmt(*this);
  }

  Expr* condition;
  Stmt* thenBranch;
  Stmt* elseBranch;
};

struct While : Stmt {
    While(Expr* condition, Stmt* body) : condition(condition), body(body) {}

    void accept(StmtVisitor& visitor) const override {
        visitor.visitWhileStmt(*this);
    }

    Expr* condition;
    Stmt* body;
};

struct Function : Stmt {
  Function(Token name, const std::vector<Token>& params, const std::vector<Stmt*>& body)
      : name(name), params(params), body(body) {}

  void accept(StmtVisitor &visitor) const override {
    visitor.visitFunctionStmt(*this);
  }

  Token name;
  const std::vector<Token> params;
  const std::vector<Stmt*> body;
};

#endif
