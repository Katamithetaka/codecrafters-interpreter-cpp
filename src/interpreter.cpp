#include "interpreter.hpp"
#include "expression.hpp"
#include "statement.hpp"
#include "value.hpp"
#include <iostream>
#include <ostream>
#include <memory>
#include <unordered_map>
#include <variant>
#include <chrono>


#if 0
#define debug_log std::cerr
#else
#include "undebugger.hpp"
#define debug_log NULL_DEBUGGER
#endif

EvaluateResult Interpreter::declare_identifier(std::string&& key, ValueType&& value) {
    auto result = scope->declare_identifier(std::move(key), std::move(value));
    for(auto& ident: scope->identifiers) {
        debug_log << ident.first << std::endl;
    }
    debug_log << "===" << std::endl;
    if(!result) {
        return EvaluateResult::error("Can't redeclare a variable in a local scope.");
    }

    return EvaluateResult::ok();
}

EvaluateResult Interpreter::declare_identifier(const std::string& key, const ValueType& value) {
    auto result = scope->declare_identifier(std::move(key), std::move(value));
    for(auto& ident: scope->identifiers) {
        debug_log << ident.first << std::endl;
    }
    debug_log << "===" << std::endl;
    if(!result) {
        return EvaluateResult::error("Can't redeclare a variable in a local scope.");
    }
    return EvaluateResult::ok();
}

OptionalRef<ValueType> Interpreter::get_identifier(const std::string& key) {
    debug_log << "resolving " << key << " value: " << scope->get_identifier(key) << std::endl;
    return scope->get_identifier(key);
}

EvaluateResult Interpreter::create_class_instance(ClassPtr fn, const std::vector<Expression>& arguments) {
    debug_log << "trying to create class instance to class " << fn->name << " with " << arguments.size() << " args";
    auto base_instance = create_default_class_instance(fn);
    auto f = base_instance->get_method("init").value();
    f->bind(base_instance);
    auto result = call_function(f, arguments);
    if(result.is_error()) return result;
    return EvaluateResult::ok(base_instance);
}

ClassInstancePtr Interpreter::create_default_class_instance(ClassPtr ptr) {
    ClassInstancePtr class_v = std::make_shared<ClassInstance>(ptr);
    return class_v;
}




OptionalRef<ValueType> Interpreter::assign_identifier(const std::string& key, const ValueType& v) {

    if(auto value = scope->get_identifier(key)) {

        return value.value() = std::move(v);
    }

    return std::nullopt;
}

OptionalRef<StateFnPtr> Interpreter::resolve_function(const std::string& key, size_t arguments_count) {
    return scope->resolve_function(key, arguments_count);
}



EvaluateResult run(Interpreter* interpreter, const ExpressionStatement& statement) {
    auto result = statement.expr.evaluate(interpreter);
    return result;
}

EvaluateResult run(Interpreter* interpreter, const PrintStatement& statement) {
    auto result = statement.expr.evaluate(interpreter);
    if(result.is_error()) { debug_log << "error evaluating lmao"; return result; }
    std::cout << result << std::endl;
    return EvaluateResult::ok();
}

EvaluateResult run(Interpreter* interpreter, const ReturnStatement& statement) {
    if(statement.return_value) {
        auto result = statement.return_value.value().expr.evaluate(interpreter);
        if(result.is_error()) { debug_log << "error evaluating lmao"; return result; }
        debug_log << "Return value ! " << result << std::endl;
        return EvaluateResult {
            .value = result.value,
            .state = EvaluateResultState::Return,
        };
    }

    return EvaluateResult {
        .value = nullptr,
        .state = EvaluateResultState::Return,
    };
}

EvaluateResult run(Interpreter* interpreter, const VariableDeclarationStatement& statement) {



    auto result = statement.value.evaluate(interpreter);
    if(result.is_error()) return result;

    interpreter->declare_identifier(statement.identifier.name, result.value);

    return EvaluateResult::ok();
}

EvaluateResult run(Interpreter* interpreter, const Statement& statement);

EvaluateResult run(Interpreter* interpreter, const BlockStatement& statement) {
    interpreter->push_scope();

    for(auto& v : statement.statements) {
        auto result = run(interpreter, v);
        if (result.is_error() || result.is_break() || result.is_continue() || result.is_return()) {
            return result;
        }
    }

    interpreter->pop_scope();

    return EvaluateResult::ok();
}

EvaluateResult run(Interpreter* interpreter, const UnscoppedBlockStatement& statement) {

    for(auto& v : statement.statements) {
        auto result = run(interpreter, v);
        if(result.is_error()) {
            return result;
        }
    }


    return EvaluateResult::ok();
}


EvaluateResult run(Interpreter* interpreter, const ConditionalChainStatement& statement) {

    for(auto& v: statement.statements) {
        interpreter->push_scope();
        auto result = v.expression.evaluate(interpreter);
        if(result.is_error()) return result;
        auto jump = result.apply(UnaryOp::BANG );

        if(jump.is_error()) return jump;
        if(!std::holds_alternative<bool>(jump.value)) return EvaluateResult::error("Expected BANG operator to return a boolean. (impl error)");

        if(!std::get<bool>(jump.value)) {
            EvaluateResult result = run(interpreter, *v.statement);
            interpreter->pop_scope();
            return result;
        }
        else {
            interpreter->pop_scope();
            continue;
        }
    }

    return EvaluateResult::ok();
}

EvaluateResult run(Interpreter* interpreter, const WhileStatement& statement) {
    while(true) {
        auto expr = statement.expression.evaluate(interpreter).apply(UnaryOp::BANG);


        if(!std::holds_alternative<bool>(expr.value)) return EvaluateResult::error("Expected BANG operator to return a boolean. (impl error)");
        if(std::get<bool>(expr.value)) break;

        auto value = run(interpreter, *statement.statement);

        if(value.is_error()) return value;
        if(value.is_return()) {
            debug_log << "Return value while ! " << value << std::endl;
            return value;
        }
        if(value.is_break()) { break; }
        if(value.is_continue()) { continue; }

    }
    return EvaluateResult::ok();
}


EvaluateResult run(Interpreter* interpreter, const FunctionDefineStatement& statement) {
    StateFnPtr ptr = std::make_shared<StatementFunc>(statement.name.value_or("<anonymous_" + std::to_string(StateFn::fn_index()) + ">"), statement.parameters, interpreter->scope, statement.statements);
    interpreter->declare_identifier(ptr->name, ptr);
    debug_log << "declared function with name " << ptr->name << " and arguments " << ptr->parameters.size() << std::endl;
    return EvaluateResult::ok(ptr);
}

EvaluateResult run(Interpreter* interpreter, const ClassDefineStatement& statement) {
    ClassPtr class_v = std::make_shared<Class>();
    class_v->name = statement.name;

    auto result = interpreter->declare_identifier(class_v->name, class_v);

    interpreter->push_scope();

    std::unordered_map<std::string, std::shared_ptr<StateFn>> functions = {};

    for(auto statement: statement.methods) {
        auto ptr = std::make_unique<StatementFunc>(statement.name.value_or("<anonymous_" + std::to_string(StateFn::fn_index()) + ">"), statement.parameters, interpreter->scope, statement.statements);
        debug_log << "creating method " << ptr->name << " for class";

        functions.insert_or_assign(statement.name.value(), std::move(ptr));
    }

    if(statement.base_name) {
        auto result = interpreter->get_identifier(statement.base_name.value());
        if(!result) {
            return EvaluateResult::error("Expected base class to be a valid identifier");
        }

        if(!std::holds_alternative<ClassPtr>(result.value())) {
            return EvaluateResult::error("Expected base class to be a class");
        }

        class_v->methods = functions;
        class_v->base_class = std::get<ClassPtr>(result.value());

    }
    else {
        class_v->methods = functions;
    }

    if(!class_v->has_method("init")) {

        class_v->methods.insert(std::make_pair("init", std::make_unique<ClassDefaultInitFunc>(class_v, interpreter->scope)));
    }

    interpreter->pop_scope();


    if(result.is_error()) return result;
    debug_log << "declared class with name " << class_v->name << std::endl;
    return EvaluateResult::ok();
}


EvaluateResult run(Interpreter* interpreter, const Statement& statement) {
    return std::visit([&](const auto& v) {
        return run(interpreter, v);
    }, statement.statement);
}

bool run(Interpreter& interpreter, std::vector<Statement>&& statements) {
    for(auto& statement: statements) {
        auto result = run(&interpreter, std::move(statement));
        if(result.is_error()) {
            return result.is_error();
        }
    }

    return false;
}

EvaluateResult Interpreter::call_function(StateFnPtr& fn, const std::vector<Expression>& arguments) {
    debug_log << "trying to call fn " << fn->name << " with " << arguments.size() << " args and instance " << fn->binded_instance << "\n";
    if(fn->binded_instance) {
        fn->bind(fn->binded_instance);
    }
    if(fn->parameters.size() != arguments.size()) {
        return EvaluateResult::error("Invalid arguments to call fn");
    }

    if(!push_fn_scope(*fn, arguments).is_ok()) return EvaluateResult::error("Couldn't initialize function.");
    auto result = fn->execute(this);
    debug_log << "Return value ! " << result.return_val.has_value() << std::endl;

    pop_scope();

    if(result.is_error) { return EvaluateResult::error("Failed to run function."); }
    if(fn->binded_instance && fn->name == "init") {
        return EvaluateResult::ok(fn->binded_instance);
    }
    else {
        return EvaluateResult::ok(result.return_val);

    }
}

StateFn::FnResult ClockFunc::execute(Interpreter* interpreter) const {
    const auto p1 = std::chrono::system_clock::now();

    return FnResult {
        .return_val = (double)(std::chrono::duration_cast<std::chrono::seconds>(p1.time_since_epoch())).count(),
        .is_error = false,
    };
}

StateFn::FnResult ClassDefaultInitFunc::execute(Interpreter* interpreter) const {
    auto instance = interpreter->create_default_class_instance(this->base);


    return FnResult {
        .return_val = instance,
        .is_error = false,
    };
}


StateFn::FnResult StatementFunc::execute(Interpreter* interpreter) const {
    for (auto& statement: statement->statements) {
        auto result = run(interpreter, statement);

        if(result.is_return()) {
            debug_log << "Return value (execute)! " << result << std::endl;

            return FnResult {
                .return_val = result.value,
                .is_error = false
            };
        }
        if(result.is_error()) return FnResult {
            .return_val = std::nullopt,
            .is_error = true,
        };
    }

    return FnResult {
        .return_val = std::nullopt,
        .is_error = false,
    };
}

bool Interpreter::pop_scope() {

    if(scope->is_fn_scope()) {
        auto save = ((FunctionScope*)(scope.get()))->save;
        if(!save) {
            std::cerr << "Function scope didn't save the scope properly!" << std::endl;
            return false;
        }

        scope = save;
        return true;
    }

    if(!scope->parent) {
        std::cerr << "Tried to remove a scope when there was only the global scope (logic error somewhere)" << std::endl;
        return false;
    }

    scope = scope->parent;
    return true;
}
void Interpreter::push_scope() {
    this->scope = std::make_shared<LocalScope>(this->scope);
}
