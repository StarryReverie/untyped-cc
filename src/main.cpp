#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "codegen/mod.h"
#include "lexer/mod.h"
#include "parser/mod.h"

static auto read_file(const char* path) -> std::string {
    std::ifstream ifs(path);
    std::ostringstream ss;
    ss << ifs.rdbuf();
    return ss.str();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        return 1;
    }
    auto source = read_file(argv[1]);
    auto tokens = lexer::tokenize(source);
    auto ast = parser::Parser(std::move(tokens)).parse();
    auto assembly = codegen::generate(ast);
    std::cout << assembly;
    return 0;
}
