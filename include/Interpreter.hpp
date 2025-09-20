#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

#include "Expr.hpp"
#include "Stmt.hpp"
#include "SlangFunction.hpp"
#include <string>
#include <vector>
#include <unordered_map>
#include <any>

class Interpreter : public ExprVisitor, public StmtVisitor {
public:
  Interpreter();
  void interpret(const std::vector<Stmt*>& statements);

  std::any visitBinaryExpr(const Binary &expr) override;
  std::any visitGroupingExpr(const Grouping &expr) override;
  std::any visitLiteralExpr(const Literal &expr) override;
  std::any visitUnaryExpr(const Unary &expr) override;
  std::any visitVariableExpr(const Variable &expr) override;
  std::any visitAssignExpr(const Assign &expr) override;
  std::any visitCallExpr(const Call &expr) override;

  void visitExpressionStmt(const Expression &stmt) override;
  void visitPrintStmt(const Print &stmt) override;
  void visitVarStmt(const Var &stmt) override;
  void visitBlockStmt(const Block &stmt) override;
  void visitIfStmt(const If &stmt) override;
  void visitWhileStmt(const While &stmt) override;
  void visitFunctionStmt(const Function &stmt) override;
private:
  friend class SlangFunction;
  friend class Parser;
  std::any evaluate(Expr* expr);
  void execute(Stmt* stmt);
  void executeBlock(const std::vector<Stmt*>& statements, std::unordered_map<std::string, std::any>* environment);
  bool isTruthy(const std::any& object);
  std::unordered_map<std::string, std::any>* environment;
};

#endif
