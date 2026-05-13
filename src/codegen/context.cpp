#include "codegen/context.h"

namespace codegen {

auto CodegenContext::alloc_variable(const std::string& name) -> int {
    stack_offset_ += 4;
    variables_[name] = stack_offset_;
    return stack_offset_;
}

auto CodegenContext::lookup_variable(const std::string& name) const -> int {
    auto it = variables_.find(name);
    if (it == variables_.end()) {
        return 0;
    }
    return it->second;
}

auto CodegenContext::next_label(const std::string& prefix) -> std::string {
    return ".L_" + prefix + "_" + std::to_string(++label_count_);
}

void CodegenContext::push_while_label(
    const std::string& cond, const std::string& end) {
    while_stack_.push_back({cond, end});
}

void CodegenContext::pop_while_label() {
    while_stack_.pop_back();
}

auto CodegenContext::current_while_cond() const -> const std::string& {
    return while_stack_.back().first;
}

auto CodegenContext::current_while_end() const -> const std::string& {
    return while_stack_.back().second;
}

void CodegenContext::reset() {
    variables_.clear();
    stack_offset_ = 0;
    while_stack_.clear();
}

}  // namespace codegen
