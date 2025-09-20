#include "Lexer.hpp"
#include "Token.hpp"
#include <unordered_map>

static std::unordered_map<std::string, TokenType> keywords = {
    {"print", TokenType::Print},   {"if", TokenType::If},
    {"else", TokenType::Else},     {"while", TokenType::While},
    {"func", TokenType::Func},     {"return", TokenType::Return},
    {"true", TokenType::True},     {"false", TokenType::False}};

Lexer::Lexer(const std::string &source) : source(source) {}

std::vector<Token> Lexer::scanTokens() {
  while (current < source.length()) {
    start = current;
    scanToken();
  }

  tokens.emplace_back(TokenType::EndOfFile, "", line);
  return tokens;
}

void Lexer::scanToken() {
  char c = advance();
  switch (c) {
  case '(':
    addToken(TokenType::LeftParen);
    break;
  case ')':
    addToken(TokenType::RightParen);
    break;
  case '{':
    addToken(TokenType::LeftBrace);
    break;
  case '}':
    addToken(TokenType::RightBrace);
    break;
  case ',':
    addToken(TokenType::Comma);
    break;
  case '-':
    addToken(TokenType::Minus);
    break;
  case '+':
    addToken(TokenType::Plus);
    break;
  case '*':
    addToken(TokenType::Star);
    break;
  case '!':
    addToken(match('=') ? TokenType::NotEqual : TokenType::Error);
    break;
  case '=':
    addToken(match('=') ? TokenType::Equal : TokenType::Assign);
    break;
  case '<':
    addToken(match('=') ? TokenType::LessThanOrEqual : TokenType::LessThan);
    break;
  case '>':
    addToken(match('=') ? TokenType::GreaterThanOrEqual
                        : TokenType::GreaterThan);
    break;
  case '/':
    if (match('/')) {
      while (peek() != '\n' && current < source.length())
        advance();
    } else {
      addToken(TokenType::Slash);
    }
    break;
  case ' ':
  case '\r':
  case '\t':
    break;
  case '\n':
    line++;
    break;
  case '"':
    string();
    break;
  default:
    if (isdigit(c)) {
      number();
    } else if (isalpha(c) || c == '_') {
      identifier();
    } else {
      // Error
      addToken(TokenType::Error, "Unexpected character.");
    }
    break;
  }
}

char Lexer::advance() { return source[current++]; }

void Lexer::addToken(TokenType type) { addToken(type, ""); }

void Lexer::addToken(TokenType type, const std::string &literal) {
  std::string text = source.substr(start, current - start);
  tokens.emplace_back(type, text, line);
}

bool Lexer::match(char expected) {
  if (current >= source.length())
    return false;
  if (source[current] != expected)
    return false;

  current++;
  return true;
}

char Lexer::peek() {
  if (current >= source.length())
    return '\0';
  return source[current];
}

void Lexer::string() {
  while (peek() != '"' && current < source.length()) {
    if (peek() == '\n')
      line++;
    advance();
  }

  if (current >= source.length()) {
    addToken(TokenType::Error, "Unterminated string.");
    return;
  }

  advance(); // The closing ".

  // Trim the surrounding quotes.
  std::string value = source.substr(start + 1, current - start - 2);
  addToken(TokenType::String, value);
}

void Lexer::number() {
  while (isdigit(peek()))
    advance();

  if (peek() == '.' && isdigit(peekNext())) {
    advance();
    while (isdigit(peek()))
      advance();
  }

  addToken(TokenType::Number, source.substr(start, current - start));
}

char Lexer::peekNext() {
  if (current + 1 >= source.length())
    return '\0';
  return source[current + 1];
}

void Lexer::identifier() {
  while (isalnum(peek()) || peek() == '_')
    advance();

  std::string text = source.substr(start, current - start);
  TokenType type = TokenType::Identifier;
  if (keywords.count(text)) {
    type = keywords[text];
  }
  addToken(type);
}
