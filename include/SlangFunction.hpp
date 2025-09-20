#ifndef SLANG_FUNCTION_HPP
#define SLANG_FUNCTION_HPP

#include "Stmt.hpp"
#include <vector>

class Interpreter;

class SlangFunction {
public:
    SlangFunction(const Function* declaration);
    std::any call(Interpreter& interpreter, const std::vector<std::any>& arguments);
private:
    const Function* declaration;
};

#endif
