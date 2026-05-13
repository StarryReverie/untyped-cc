#ifndef COMPILER_SRC_CODEGEN_CONTEXT_H_
#define COMPILER_SRC_CODEGEN_CONTEXT_H_

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace codegen {

class CodegenContext {
public:
    auto alloc_variable(const std::string& name) -> int;
    auto lookup_variable(const std::string& name) const -> int;
    auto next_label(const std::string& prefix) -> std::string;
    void push_while_label(const std::string& cond, const std::string& end);
    void pop_while_label();
    auto current_while_cond() const -> const std::string&;
    auto current_while_end() const -> const std::string&;
    void reset();

private:
    std::unordered_map<std::string, int> variables_;
    int stack_offset_ = 0;
    int label_count_ = 0;
    std::vector<std::pair<std::string, std::string>> while_stack_;
};

}  // namespace codegen

#endif  // COMPILER_SRC_CODEGEN_CONTEXT_H_
