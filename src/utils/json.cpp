#include "utils/json.h"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <sstream>

namespace {

void appendEscapedString(std::string& out, const std::string& s) {
    out.push_back('"');
    for (unsigned char ch : s) {
        switch (ch) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (ch < 0x20) {
                    char buf[7];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", ch);
                    out += buf;
                } else {
                    out.push_back(static_cast<char>(ch));
                }
                break;
        }
    }
    out.push_back('"');
}

class JsonParser {
public:
    explicit JsonParser(const std::string& input) : text_(input), pos_(0) {}

    bool parseRoot(JsonValue& out, std::string& error) {
        skipWhitespace();
        if (!parseValue(out, error)) {
            return false;
        }
        skipWhitespace();
        if (pos_ != text_.size()) {
            error = "Unexpected trailing characters at position " + std::to_string(pos_);
            return false;
        }
        return true;
    }

private:
    const std::string& text_;
    size_t pos_;

    void skipWhitespace() {
        while (pos_ < text_.size() && std::isspace(static_cast<unsigned char>(text_[pos_]))) {
            ++pos_;
        }
    }

    bool parseValue(JsonValue& out, std::string& error) {
        skipWhitespace();
        if (pos_ >= text_.size()) {
            error = "Unexpected end of JSON input";
            return false;
        }
        char ch = text_[pos_];
        if (ch == 'n') return parseNull(out, error);
        if (ch == 't' || ch == 'f') return parseBool(out, error);
        if (ch == '"') {
            std::string s;
            if (!parseString(s, error)) return false;
            out = JsonValue::makeString(s);
            return true;
        }
        if (ch == '[') return parseArray(out, error);
        if (ch == '{') return parseObject(out, error);
        if (ch == '-' || std::isdigit(static_cast<unsigned char>(ch))) {
            return parseNumber(out, error);
        }
        error = std::string("Unexpected character '") + ch + "' at position " + std::to_string(pos_);
        return false;
    }

    bool parseNull(JsonValue& out, std::string& error) {
        if (text_.compare(pos_, 4, "null") == 0) {
            pos_ += 4;
            out = JsonValue::makeNull();
            return true;
        }
        error = "Invalid literal at position " + std::to_string(pos_);
        return false;
    }

    bool parseBool(JsonValue& out, std::string& error) {
        if (text_.compare(pos_, 4, "true") == 0) {
            pos_ += 4;
            out = JsonValue::makeBool(true);
            return true;
        }
        if (text_.compare(pos_, 5, "false") == 0) {
            pos_ += 5;
            out = JsonValue::makeBool(false);
            return true;
        }
        error = "Invalid boolean literal at position " + std::to_string(pos_);
        return false;
    }

    bool parseString(std::string& out, std::string& error) {
        if (text_[pos_] != '"') {
            error = "Expected '\"' at position " + std::to_string(pos_);
            return false;
        }
        ++pos_;
        out.clear();
        while (pos_ < text_.size()) {
            char ch = text_[pos_++];
            if (ch == '"') {
                return true;
            }
            if (ch == '\\') {
                if (pos_ >= text_.size()) {
                    error = "Unterminated escape sequence";
                    return false;
                }
                char esc = text_[pos_++];
                switch (esc) {
                    case '"':  out.push_back('"'); break;
                    case '\\': out.push_back('\\'); break;
                    case '/':  out.push_back('/'); break;
                    case 'b':  out.push_back('\b'); break;
                    case 'f':  out.push_back('\f'); break;
                    case 'n':  out.push_back('\n'); break;
                    case 'r':  out.push_back('\r'); break;
                    case 't':  out.push_back('\t'); break;
                    case 'u': {
                        if (pos_ + 4 > text_.size()) {
                            error = "Invalid unicode escape";
                            return false;
                        }
                        unsigned int code = 0;
                        for (int i = 0; i < 4; ++i) {
                            char hex = text_[pos_++];
                            code <<= 4;
                            if (hex >= '0' && hex <= '9') code |= (hex - '0');
                            else if (hex >= 'a' && hex <= 'f') code |= (hex - 'a' + 10);
                            else if (hex >= 'A' && hex <= 'F') code |= (hex - 'A' + 10);
                            else {
                                error = "Invalid hex digit in unicode escape";
                                return false;
                            }
                        }
                        if (code < 0x80) {
                            out.push_back(static_cast<char>(code));
                        } else {
                            out.push_back('?');
                        }
                        break;
                    }
                    default:
                        error = "Unsupported escape character";
                        return false;
                }
            } else {
                out.push_back(ch);
            }
        }
        error = "Unterminated string";
        return false;
    }

    bool parseNumber(JsonValue& out, std::string& error) {
        size_t start = pos_;
        if (text_[pos_] == '-') ++pos_;
        if (pos_ >= text_.size() || !std::isdigit(static_cast<unsigned char>(text_[pos_]))) {
            error = "Invalid number at position " + std::to_string(start);
            return false;
        }
        while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) {
            ++pos_;
        }
        if (pos_ < text_.size() && text_[pos_] == '.') {
            ++pos_;
            if (pos_ >= text_.size() || !std::isdigit(static_cast<unsigned char>(text_[pos_]))) {
                error = "Invalid decimal in number";
                return false;
            }
            while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) {
                ++pos_;
            }
        }
        if (pos_ < text_.size() && (text_[pos_] == 'e' || text_[pos_] == 'E')) {
            ++pos_;
            if (pos_ < text_.size() && (text_[pos_] == '+' || text_[pos_] == '-')) ++pos_;
            if (pos_ >= text_.size() || !std::isdigit(static_cast<unsigned char>(text_[pos_]))) {
                error = "Invalid exponent in number";
                return false;
            }
            while (pos_ < text_.size() && std::isdigit(static_cast<unsigned char>(text_[pos_]))) {
                ++pos_;
            }
        }
        std::string slice = text_.substr(start, pos_ - start);
        char* endPtr = nullptr;
        double val = std::strtod(slice.c_str(), &endPtr);
        if (endPtr == slice.c_str()) {
            error = "Failed to parse number";
            return false;
        }
        out = JsonValue::makeDouble(val);
        return true;
    }

    bool parseArray(JsonValue& out, std::string& error) {
        ++pos_; // skip '['
        out = JsonValue::makeArray();
        skipWhitespace();
        if (pos_ < text_.size() && text_[pos_] == ']') {
            ++pos_;
            return true;
        }
        while (true) {
            JsonValue elem;
            if (!parseValue(elem, error)) return false;
            out.pushBack(elem);
            skipWhitespace();
            if (pos_ >= text_.size()) {
                error = "Unterminated array";
                return false;
            }
            if (text_[pos_] == ']') {
                ++pos_;
                return true;
            }
            if (text_[pos_] != ',') {
                error = "Expected ',' or ']' in array";
                return false;
            }
            ++pos_;
        }
    }

    bool parseObject(JsonValue& out, std::string& error) {
        ++pos_; // skip '{'
        out = JsonValue::makeObject();
        skipWhitespace();
        if (pos_ < text_.size() && text_[pos_] == '}') {
            ++pos_;
            return true;
        }
        while (true) {
            skipWhitespace();
            std::string key;
            if (!parseString(key, error)) return false;
            skipWhitespace();
            if (pos_ >= text_.size() || text_[pos_] != ':') {
                error = "Expected ':' after object key";
                return false;
            }
            ++pos_;
            JsonValue val;
            if (!parseValue(val, error)) return false;
            out.set(key, val);
            skipWhitespace();
            if (pos_ >= text_.size()) {
                error = "Unterminated object";
                return false;
            }
            if (text_[pos_] == '}') {
                ++pos_;
                return true;
            }
            if (text_[pos_] != ',') {
                error = "Expected ',' or '}' in object";
                return false;
            }
            ++pos_;
        }
    }
};

} // namespace

JsonValue::JsonValue() : type_(Type::Null) {}

JsonValue JsonValue::makeNull() {
    return JsonValue();
}

JsonValue JsonValue::makeBool(bool value) {
    JsonValue v;
    v.type_ = Type::Bool;
    v.boolVal_ = value;
    return v;
}

JsonValue JsonValue::makeInt(int value) {
    JsonValue v;
    v.type_ = Type::Number;
    v.numVal_ = static_cast<double>(value);
    return v;
}

JsonValue JsonValue::makeDouble(double value) {
    JsonValue v;
    v.type_ = Type::Number;
    v.numVal_ = value;
    return v;
}

JsonValue JsonValue::makeString(const std::string& value) {
    JsonValue v;
    v.type_ = Type::String;
    v.strVal_ = value;
    return v;
}

JsonValue JsonValue::makeArray() {
    JsonValue v;
    v.type_ = Type::Array;
    return v;
}

JsonValue JsonValue::makeObject() {
    JsonValue v;
    v.type_ = Type::Object;
    return v;
}

bool JsonValue::asBool(bool fallback) const {
    return isBool() ? boolVal_ : fallback;
}

int JsonValue::asInt(int fallback) const {
    return isNumber() ? static_cast<int>(std::llround(numVal_)) : fallback;
}

double JsonValue::asDouble(double fallback) const {
    return isNumber() ? numVal_ : fallback;
}

std::string JsonValue::asString(const std::string& fallback) const {
    return isString() ? strVal_ : fallback;
}

const std::vector<JsonValue>& JsonValue::asArray() const {
    static const std::vector<JsonValue> empty;
    return isArray() ? arrVal_ : empty;
}

std::vector<JsonValue>& JsonValue::asArrayMut() {
    if (!isArray()) {
        type_ = Type::Array;
        arrVal_.clear();
    }
    return arrVal_;
}

const std::map<std::string, JsonValue>& JsonValue::asObject() const {
    static const std::map<std::string, JsonValue> empty;
    return isObject() ? objVal_ : empty;
}

std::map<std::string, JsonValue>& JsonValue::asObjectMut() {
    if (!isObject()) {
        type_ = Type::Object;
        objVal_.clear();
    }
    return objVal_;
}

void JsonValue::pushBack(const JsonValue& val) {
    if (!isArray()) {
        type_ = Type::Array;
        arrVal_.clear();
    }
    arrVal_.push_back(val);
}

void JsonValue::set(const std::string& key, const JsonValue& val) {
    if (!isObject()) {
        type_ = Type::Object;
        objVal_.clear();
    }
    objVal_[key] = val;
}

bool JsonValue::has(const std::string& key) const {
    return isObject() && objVal_.find(key) != objVal_.end();
}

JsonValue JsonValue::get(const std::string& key) const {
    if (!isObject()) return JsonValue::makeNull();
    auto it = objVal_.find(key);
    return (it != objVal_.end()) ? it->second : JsonValue::makeNull();
}

std::string JsonValue::getString(const std::string& key, const std::string& fallback) const {
    return get(key).asString(fallback);
}

int JsonValue::getInt(const std::string& key, int fallback) const {
    return get(key).asInt(fallback);
}

bool JsonValue::getBool(const std::string& key, bool fallback) const {
    return get(key).asBool(fallback);
}

std::string JsonValue::dump(int indent) const {
    std::string out;
    dumpInternal(out, indent, 0);
    return out;
}

void JsonValue::dumpInternal(std::string& out, int indent, int depth) const {
    switch (type_) {
        case Type::Null:
            out += "null";
            break;
        case Type::Bool:
            out += (boolVal_ ? "true" : "false");
            break;
        case Type::Number: {
            if (std::floor(numVal_) == numVal_ && std::abs(numVal_) < 1e15) {
                out += std::to_string(static_cast<long long>(numVal_));
            } else {
                std::ostringstream oss;
                oss << std::setprecision(12) << numVal_;
                out += oss.str();
            }
            break;
        }
        case Type::String:
            appendEscapedString(out, strVal_);
            break;
        case Type::Array: {
            if (arrVal_.empty()) {
                out += "[]";
                break;
            }
            out.push_back('[');
            for (size_t i = 0; i < arrVal_.size(); ++i) {
                if (indent > 0) {
                    out.push_back('\n');
                    out.append((depth + 1) * indent, ' ');
                }
                arrVal_[i].dumpInternal(out, indent, depth + 1);
                if (i + 1 < arrVal_.size()) {
                    out.push_back(',');
                }
            }
            if (indent > 0) {
                out.push_back('\n');
                out.append(depth * indent, ' ');
            }
            out.push_back(']');
            break;
        }
        case Type::Object: {
            if (objVal_.empty()) {
                out += "{}";
                break;
            }
            out.push_back('{');
            size_t idx = 0;
            for (const auto& kv : objVal_) {
                if (indent > 0) {
                    out.push_back('\n');
                    out.append((depth + 1) * indent, ' ');
                }
                appendEscapedString(out, kv.first);
                out += (indent > 0) ? ": " : ":";
                kv.second.dumpInternal(out, indent, depth + 1);
                if (idx + 1 < objVal_.size()) {
                    out.push_back(',');
                }
                ++idx;
            }
            if (indent > 0) {
                out.push_back('\n');
                out.append(depth * indent, ' ');
            }
            out.push_back('}');
            break;
        }
    }
}

bool JsonValue::parse(const std::string& text, JsonValue& outValue, std::string& errorOut) {
    JsonParser parser(text);
    return parser.parseRoot(outValue, errorOut);
}
