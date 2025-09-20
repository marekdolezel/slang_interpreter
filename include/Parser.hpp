#ifndef PARSER_HPP
#define PARSER_HPP

#include "Token.hpp"
#include "Interpreter.hpp"
#include "Expr.hpp"
#include "Stmt.hpp"
#include <vector>

class Parser {
public:
  Parser(const std::vector<Token>& tokens, Interpreter* interpreter);
  std::vector<Stmt*> parse();

private:
  Stmt* declaration();
  Stmt* function(const std::string& kind);
  Stmt* statement();
  Stmt* printStatement();
  Stmt* expressionStatement();
  Stmt* ifStatement();
  Stmt* whileStatement();
  std::vector<Stmt*> block();
  Expr* assignment();
  Expr* expression();
  Expr* call();
  Expr* finishCall(Expr* callee);
  Expr* equality();
  Expr* comparison();
  Expr* term();
  Expr* factor();
  Expr* unary();
  Expr* primary();

  bool match(const std::vector<TokenType>& types);
  Token advance();
  bool isAtEnd();
  Token peek();
  Token previous();
  Token consume(TokenType type, const std::string& message);


  const std::vector<Token>& tokens;
  Interpreter* interpreter;
  int current = 0;
};

#endif
