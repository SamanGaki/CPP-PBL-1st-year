#ifndef ASHEN_JSON_H
#define ASHEN_JSON_H

#include <map>
#include <string>
#include <vector>

// Lightweight, beginner-readable JSON value representation with parser and serializer.
class JsonValue {
public:
    enum class Type {
        Null,
        Bool,
        Number,
        String,
        Array,
        Object
    };

    JsonValue();
    static JsonValue makeNull();
    static JsonValue makeBool(bool value);
    static JsonValue makeInt(int value);
    static JsonValue makeDouble(double value);
    static JsonValue makeString(const std::string& value);
    static JsonValue makeArray();
    static JsonValue makeObject();

    Type type() const { return type_; }
    bool isNull() const { return type_ == Type::Null; }
    bool isBool() const { return type_ == Type::Bool; }
    bool isNumber() const { return type_ == Type::Number; }
    bool isString() const { return type_ == Type::String; }
    bool isArray() const { return type_ == Type::Array; }
    bool isObject() const { return type_ == Type::Object; }

    bool asBool(bool fallback = false) const;
    int asInt(int fallback = 0) const;
    double asDouble(double fallback = 0.0) const;
    std::string asString(const std::string& fallback = "") const;
    const std::vector<JsonValue>& asArray() const;
    std::vector<JsonValue>& asArrayMut();
    const std::map<std::string, JsonValue>& asObject() const;
    std::map<std::string, JsonValue>& asObjectMut();

    // Array helpers
    void pushBack(const JsonValue& val);

    // Object helpers
    void set(const std::string& key, const JsonValue& val);
    bool has(const std::string& key) const;
    JsonValue get(const std::string& key) const;
    std::string getString(const std::string& key, const std::string& fallback = "") const;
    int getInt(const std::string& key, int fallback = 0) const;
    bool getBool(const std::string& key, bool fallback = false) const;

    // Serialize to JSON string. indent <= 0 produces compact single-line JSON.
    std::string dump(int indent = 2) const;

    // Parse JSON text into outValue. Returns true on success.
    static bool parse(const std::string& text, JsonValue& outValue, std::string& errorOut);

private:
    Type type_ = Type::Null;
    bool boolVal_ = false;
    double numVal_ = 0.0;
    std::string strVal_;
    std::vector<JsonValue> arrVal_;
    std::map<std::string, JsonValue> objVal_;

    void dumpInternal(std::string& out, int indent, int depth) const;
};

#endif
