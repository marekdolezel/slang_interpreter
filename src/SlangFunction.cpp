#include "SlangFunction.hpp"
#include "Interpreter.hpp"

SlangFunction::SlangFunction(const Function* declaration) : declaration(declaration) {}

std::any SlangFunction::call(Interpreter& interpreter, const std::vector<std::any>& arguments) {
    auto environment = new std::unordered_map<std::string, std::any>(*interpreter.environment);

    for (int i = 0; i < declaration->params.size(); i++) {
        (*environment)[declaration->params[i].lexeme] = arguments[i];
    }

    interpreter.executeBlock(declaration->body, environment);
    return nullptr;
}
