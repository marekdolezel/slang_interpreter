/** @file Token.hpp
 *  @brief Token class for Slang
 *  @author Marek Dolezel
 *  @version 0.2
 *  @copyright Copyright (c) 2023
 */
#ifndef TOKEN_HPP
#define TOKEN_HPP
#include <iostream>
#include <string>
#include <unordered_map>

enum class TokenType {
  Identifier,

  // Literals
  Number,
  String,

  // Operators
  Assign,
  Plus,
  Minus,
  Star,
  Slash,
  Equal,
  NotEqual,
  LessThan,
  GreaterThan,
  LessThanOrEqual,
  GreaterThanOrEqual,

  // Keywords
  Print,
  If,
  Else,
  While,
  Func,
  Return,
  True,
  False,

  // Punctuation
  LeftParen,
  RightParen,
  LeftBrace,
  RightBrace,
  Comma,

  // Special
  EndOfFile,
  Error
};

class Token {
public:
  TokenType type;
  std::string lexeme;
  int line;

  Token(TokenType type, const std::string& lexeme, int line)
      : type(type), lexeme(lexeme), line(line) {}
};

#endif // !TOKEN_HPP
