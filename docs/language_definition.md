# Slang Language Documentation

## Overview
This document describes Slang, a simple, dynamically-typed scripting language. Slang is designed for ease of implementation and use, focusing on simplicity and a clean, line-based syntax.

## Lexical Aspects

### Tokens
- **Identifiers**: `[a-zA-Z_][a-zA-Z0-9_]*`
- **Literals**: `int`, `double`, `string`
- **Operators**: `=`, `+`, `-`, `*`, `/`, `==`, `!=`, `<`, `>`, `<=`, `>=`
- **Keywords**: `print`, `if`, `else`, `while`, `func`, `return`
- **Punctuation**: `(`, `)`, `{`, `}`, `,`

### Comments
- Single-line comments start with `//`.

## Syntax and Semantics

### Variables
- Variables are declared and initialized on first use.
- The type of a variable is determined by the value assigned to it (dynamic typing).
- Example: `x = 10`

### Data Types
- **Number**: Represents both integers and floating-point numbers.
- **String**: A sequence of characters.
- **Bool**: `true` or `false`.

### Control Flow
- **if-else Statement**:
  ```
  if (condition) {
    // code
  } else {
    // code
  }
  ```
- **while Loop**:
  ```
  while (condition) {
    // code
  }
  ```

### Functions
- **Definition**:
  ```
  func functionName(param1, param2) {
    // code
    return value
  }
  ```
- **Calling**: `functionName(arg1, arg2)`

### Built-in Functions
- `print(value)`: Prints a value to the console.

## Example Code
```
// Variable assignment
x = 10
y = 20

// A simple function
func add(a, b) {
  return a + b
}

// Using the function
result = add(x, y)

// Printing the result
print(result)

// A loop
i = 0
while (i < 5) {
  print(i)
  i = i + 1
}
```
