#include "statement.hpp"
#include "expression.hpp"
#include "value.hpp"
#include <memory>
#include <variant>

std::ostream& operator<<(std::ostream& os, const ExpressionStatement& statement) {
    return os << statement.expr;
}

std::ostream& operator<<(std::ostream& os, const PrintStatement& statement) {
    return os << "print " << statement.expr;
}

std::ostream& operator<<(std::ostream& os, const ReturnStatement& statement) {
    os << "return ";
    if(statement.return_value) {
        os << statement.return_value.value();
    }
    return os << ";";
}

std::ostream& operator<<(std::ostream& os, const VariableDeclarationStatement& statement) {
    return os << "var " << statement.identifier.name << " = " << statement.value;
}


std::ostream& operator<<(std::ostream& os, const BlockStatement& block) {
    os << "{\n";
    for(auto& statement: block.statements) {
        os << "\t" << statement << "\n";
    }
    return os << "\n}";
}

std::ostream& operator<<(std::ostream& os, const ConditionalStatement& block) {
    return os << "if (" << block.expression << ") " << block.statement;
}

std::optional<StateFnPtr> ClassInstance::get_method(const std::string& name) {
    if(auto it = methods.find(name); it != methods.end()) {
        auto& fn = it->second;
        fn->bind(shared_from_this());
        return fn;
    }

    if(base_class->base_class) {
        return super(shared_from_this())->get_method(name);
    }

    return std::nullopt;
}

void ClassInstance::init_methods(ClassPtr base) {
    for(auto& method: base->methods) {
        if(!methods.contains(method.first)) {
            methods.insert_or_assign(method.first, method.second->clone_into_shared());
        }
    }
}

ClassInstancePtr ClassInstance::super(ClassInstancePtr ptr) {
    return std::make_shared<SuperClassInstance>(ptr);
}

std::ostream& operator<<(std::ostream& os, const ConditionalChainStatement& block) {
    for(size_t i = 0; i < block.statements.size(); ++i) {
        if(i == 0) {
            os << block.statements[i] << "\n";

        }
        else if(i != block.statements.size() - 1) {
            os << "else " << block.statements[i] << "\n";
        }
        else if(std::holds_alternative<Literal>(block.statements[i].expression.expr) && std::holds_alternative<bool>(std::get<Literal>(block.statements[i].expression.expr).value) && std::get<bool>(std::get<Literal>(block.statements[i].expression.expr).value)) {
            os << "else " << block.statements[i].statement << "\n";
        }
        else {
            os << "else " << block.statements[i] << "\n";
        }

    }

    return os;
}

std::ostream& operator<<(std::ostream& os, const WhileStatement& block) {
    return os << "while (" << block.expression << ") " << *block.statement;
}

std::ostream& operator<<(std::ostream& os, const FunctionDefineStatement& block) {
    os << "fun " << (block.name.has_value() ? block.name.value() : "<anonymous>");
    os << " (";
    size_t i = 0;
   for(auto& param: block.parameters) {
       if(++i < param.size()) {

           os << param << ",";
       }
       else {
           os << param;
       }
   }

   os << ") " << *block.statements;
    return os;
}

std::ostream& operator<<(std::ostream& os, const ClassDefineStatement& block) {
    os << "class " << block.name;
    if(block.base_name.has_value()) os << " < " << block.base_name.value();
    os << "{}"; // TODO;
    return os;
}


std::ostream& operator<<(std::ostream& os, const Statement& statement) {
    std::visit([&os](const auto& v) {
        os << v;
    }, statement.statement);

    return os;
}

std::vector<std::string> get_all_identifiers(const std::vector<Statement>& statements) {
    std::vector<std::string> return_val;
    for(auto& statement: statements) {
        auto v = statement.get_identifiers();
        return_val.insert(return_val.end(), v.begin(), v.end());
    }

    return return_val;
}

std::vector<std::string> get_all_identifiers(const std::vector<ConditionalStatement>& statements) {
    std::vector<std::string> return_val;
    for(auto& statement: statements) {
        auto v = statement.get_identifiers();
        return_val.insert(return_val.end(), v.begin(), v.end());
    }

    return return_val;
}

std::vector<std::string> get_all_identifiers(const std::shared_ptr<Statement>& statements) {
    return statements->get_identifiers();
}
