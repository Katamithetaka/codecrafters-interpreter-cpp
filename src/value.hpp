#pragma once
#include <concepts>
#include <unordered_map>
#include <utility>
#include <vector>
#include <string>
#include <optional>
#include <variant>
#include <memory>
#include <iostream>
#include <algorithm>

struct Scope;
struct StateFn;
struct Class;
struct ClassInstance;
struct Interpreter;
struct Statement;

using StateFnPtr = std::shared_ptr<StateFn>;
using ClassPtr = std::shared_ptr<Class>;
using ClassInstancePtr = std::shared_ptr<ClassInstance>;
using ValueType = std::variant<std::string, double, bool, std::nullptr_t, StateFnPtr, ClassPtr, ClassInstancePtr>;

template<typename T>
struct OptionalRef {
    OptionalRef(T& t) {
        ref = &t;
    }

    OptionalRef(std::nullopt_t) {
        ref = nullptr;
    }

    OptionalRef& operator=(T& t) {
        ref = &t;
    }

    OptionalRef& operator=(std::nullopt_t) {
        ref = nullptr;
    }

    [[nodiscard]] constexpr bool has_value() const noexcept { return ref != nullptr; }
    [[nodiscard]] constexpr const T& value() const noexcept { return *ref; }
    [[nodiscard]] constexpr T& value() { return *ref; }
    [[nodiscard]] constexpr operator bool() const noexcept { return has_value(); }



    T* ref;
};

struct Scope {
    std::shared_ptr<Scope> parent;
    std::unordered_map<std::string, ValueType> identifiers;
    virtual bool is_fn_scope()  { return false; }
    virtual bool is_global_scope()  { return false; }


    Scope() = default;
    Scope(std::shared_ptr<Scope> parent): parent{parent}{
    }
    virtual ~Scope() {}


    virtual OptionalRef<ValueType> get_identifier(const std::string& key) {
        if(auto it = identifiers.find(key); it != identifiers.end()) return it->second;
        if(parent) return parent->get_identifier(key);
        return std::nullopt;
    }


    OptionalRef<StateFnPtr> resolve_function(const std::string& key, size_t arg_count) {
        if(auto identifier = get_identifier(key); std::holds_alternative<StateFnPtr>(identifier.value())) return std::get<StateFnPtr>(identifier.value());

        return std::nullopt;
    }

    std::unordered_map<Scope*, std::vector<std::string>> get_identifier_mappings() {
        std::vector<std::string> keys;
        for(auto& identifier: identifiers) {
            keys.push_back(identifier.first);
        }
        std::unordered_map<Scope*, std::vector<std::string>> scope_keys;
        scope_keys.insert(std::make_pair(this, std::move(keys)));
        if(parent) {
            auto parent_scopes = parent->get_identifier_mappings();
            for(auto& scopes: parent_scopes) {
                scope_keys.insert(std::make_pair(scopes.first, scopes.second));
            }
        }

        return scope_keys;
    }


    virtual bool declare_identifier(std::string&& key, ValueType&& value) = 0;
    virtual bool declare_identifier(const std::string& key, const ValueType& value) = 0;
};

struct Class {
    ClassPtr base_class;
    std::string name;
    std::unordered_map<std::string, std::shared_ptr<StateFn>> methods;

    bool has_method(const std::string& name) const {
        return methods.contains(name) || (base_class && base_class->has_method(name));
    }

    Class(){}
    Class(std::string name, std::unordered_map<std::string, std::shared_ptr<StateFn>>  methods, ClassPtr base = nullptr): name{name}, methods{std::move(methods)}, base_class{base} {}
};



struct ClassInstance: std::enable_shared_from_this<ClassInstance> {
    const ClassPtr base_class;
    std::unordered_map<std::string, ValueType> fields;
    std::unordered_map<std::string, std::shared_ptr<StateFn>> methods;

    std::optional<StateFnPtr> get_method(const std::string& name);
    virtual std::optional<ClassInstancePtr> get_base() const { return std::nullopt; }
    static ClassInstancePtr super(ClassInstancePtr ptr);

    virtual ~ClassInstance(){}
    ClassInstance(const ClassPtr base): base_class{base}{
        init_methods(base);

    }

private:
    void init_methods(ClassPtr base);
};

struct SuperClassInstance: ClassInstance {
    const ClassInstancePtr ptr;



    SuperClassInstance(ClassInstancePtr base): ptr{base}, ClassInstance(base->base_class->base_class) {
    }

    std::optional<ClassInstancePtr> get_base() const override { if(auto v = ptr->get_base()) { return v; } else { return ptr; } }


private:
    void init_methods(ClassPtr base);
};




struct StateFn {

    static size_t fn_index() {
        static size_t index = 0;
        return index++;
    }

    size_t id;
    std::string name;
    std::vector<std::string> parameters;
    std::shared_ptr<Scope> closure;
    ClassInstancePtr binded_instance;
    std::unordered_map<Scope*, std::vector<std::string>> usable_identifiers;

    StateFn& bind(ClassInstancePtr instance) {
        binded_instance = instance;
        if(auto s = usable_identifiers.find(closure.get()); s != usable_identifiers.end()) {
            s->second.push_back("this");
            s->second.push_back("#__builtin__binded_this");

            auto instance = binded_instance;
            if(auto base_instance = binded_instance->get_base()) {
                instance = base_instance.value();
            }
            closure->identifiers.insert_or_assign("this", instance);
            closure->identifiers.insert_or_assign("#__builtin__binded_this", binded_instance);

        }
        return *this;
    }

    explicit StateFn(const StateFn* f): name{f->name}, id{f->id}, parameters{f->parameters}, closure{f->closure}, binded_instance{f->binded_instance}, usable_identifiers{f->usable_identifiers}
    {}
    explicit StateFn(std::string name, std::vector<std::string> parameters, std::shared_ptr<Scope> closure): id{fn_index()}, name{name}, parameters{parameters}, closure{closure} {
        usable_identifiers = closure->get_identifier_mappings();
    }

    virtual StateFnPtr clone_into_shared() const = 0;

    virtual ~StateFn() = default;



    StateFn& operator=(StateFn&& other) {
        id = other.id;
        name = std::move(other.name);
        parameters = std::move(other.parameters);
        return *this;
    }

    bool operator==(const StateFn& other) const {
        return id == other.id;
    }

    bool operator!=(const StateFn& other) const {
        return id != other.id;
    }

    bool operator!() {
        return false;
    }

    struct FnResult {
        std::optional<ValueType> return_val;
        bool is_error;
    };

    virtual FnResult execute(Interpreter*) const = 0;

};



template<typename T>
concept ostream_compatible = requires (std::ostream& os, const T& t) {
    { os << t } -> std::convertible_to<std::ostream&>;
};


template<ostream_compatible T>
std::ostream& operator<<(std::ostream& os, const OptionalRef<T>& v) {
    if(v.has_value()) {
        return os << v.value();
    }
    else {
        return os << "nil";
    }
}



struct LocalScope: public Scope {
    LocalScope(std::shared_ptr<Scope> parent): Scope(parent) {}

    bool declare_identifier(std::string&& key, ValueType&& value) {
        if(!this->identifiers.insert(std::make_pair(std::move(key), std::move(value))).second) {
            return false;
        }
        return true;
    }


    bool declare_identifier(const std::string& key, const ValueType& value) {
        if(!this->identifiers.insert(std::make_pair(std::move(key), std::move(value))).second) {
            return false;

        }
        return true;
    }
};

struct FunctionScope: public LocalScope {
    StateFn& fn;
    std::shared_ptr<Scope> save;
    std::unordered_map<Scope*, std::vector<std::string>> usable_identifiers;

    FunctionScope(StateFn& fn, std::shared_ptr<Scope> parent, std::shared_ptr<Scope>&& save): LocalScope(parent), fn{fn}, save{std::move(save)} {
        usable_identifiers = fn.usable_identifiers;
        usable_identifiers[parent.get()].push_back(fn.name);
        for(auto& scope: usable_identifiers) {
            for(auto& ident : scope.second) {
            }
        }
    }

    OptionalRef<ValueType> get_identifier(const std::string& key) override {
        if(auto it = identifiers.find(key); it != identifiers.end()) return it->second;


        std::optional<Scope*> v;
        if(parent) {
            v = parent.get();
        }
        else {
            v = std::nullopt;
        }
        while(v) {

            if(auto it = usable_identifiers.find(v.value()); it != usable_identifiers.end()) {
                if(std::find(it->second.begin(), it->second.end(), key) != it->second.end()) {
                    auto ref = v.value()->get_identifier(key);
                    if(ref) {
                        return ref;
                    }
                    else {
                        std::cerr << "Variable was somehow undeclared before scope happened????" << std::endl;
                        return std::nullopt;
                    }
                }
            }
            if(v.value()->parent) {
                v = v.value()->parent.get();
            }
            else {
                v = std::nullopt;
            }
        }
        return std::nullopt;
    }

    bool is_fn_scope() override { return true; }
};

struct GlobalScope: public Scope {

    GlobalScope(): Scope(nullptr){};

    virtual bool is_global_scope()  { return true; }

    bool declare_identifier(std::string&& key, ValueType&& value) {
        this->identifiers.insert_or_assign(key, value);
        return true;
    }


    bool declare_identifier(const std::string& key, const ValueType& value) {
        this->identifiers.insert_or_assign(key, value);
        return true;
    }
};



struct ClockFunc: public StateFn {
    ClockFunc(std::shared_ptr<Scope> closure): StateFn("clock", {}, closure){}
    ClockFunc(const ClockFunc& init_func): StateFn(&init_func) {}

    FnResult execute(Interpreter* interpreter) const override;

    virtual StateFnPtr clone_into_shared() const override {
        return std::make_shared<ClockFunc>(*this);
    }
};

struct ClassDefaultInitFunc: public StateFn {
    ClassPtr base;
    ClassDefaultInitFunc(ClassPtr base, std::shared_ptr<Scope> closure): StateFn("init", {}, closure), base{base} {}
    ClassDefaultInitFunc(const ClassDefaultInitFunc& init_func): StateFn(&init_func), base{init_func.base} {}

    virtual StateFnPtr clone_into_shared() const override {
        return std::make_shared<ClassDefaultInitFunc>(*this);
    }

    FnResult execute(Interpreter* interpreter) const override;
};
