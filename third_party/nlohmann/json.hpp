#ifndef NLOHMANN_JSON_HPP_MOCK
#define NLOHMANN_JSON_HPP_MOCK

// ==============================================================================
// Внутренний легковесный JSON-парсер, совместимый по интерфейсу с nlohmann/json.
// Используется для автономной компиляции и выполнения тестов без внешних зависимостей.
// ==============================================================================

#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <algorithm>
#include <cctype>
#include <initializer_list>

namespace nlohmann {

class json {
public:
    enum class value_t {
        null,
        boolean,
        number_integer,
        number_float,
        string,
        array,
        object
    };

    value_t type_ = value_t::null;
    bool bool_val_ = false;
    long long int_val_ = 0;
    double float_val_ = 0.0;
    std::string string_val_;
    std::vector<json> array_val_;
    std::map<std::string, json> object_val_;

    json() : type_(value_t::null) {}
    json(std::nullptr_t) : type_(value_t::null) {}
    json(bool b) : type_(value_t::boolean), bool_val_(b) {}
    json(int i) : type_(value_t::number_integer), int_val_(i), float_val_(i) {}
    json(long long i) : type_(value_t::number_integer), int_val_(i), float_val_(static_cast<double>(i)) {}
    json(unsigned int i) : type_(value_t::number_integer), int_val_(i), float_val_(i) {}
    json(unsigned long long i) : type_(value_t::number_integer), int_val_(static_cast<long long>(i)), float_val_(static_cast<double>(i)) {}
    json(float f) : type_(value_t::number_float), int_val_(static_cast<long long>(f)), float_val_(static_cast<double>(f)) {}
    json(double d) : type_(value_t::number_float), int_val_(static_cast<long long>(d)), float_val_(d) {}
    json(const char* s) : type_(value_t::string), string_val_(s ? s : "") {}
    json(const std::string& s) : type_(value_t::string), string_val_(s) {}

    json(std::initializer_list<json> list) : type_(value_t::array) {
        for (const auto& elem : list) {
            array_val_.push_back(elem);
        }
    }

    json& operator=(std::initializer_list<json> list) {
        type_ = value_t::array;
        array_val_.clear();
        for (const auto& elem : list) {
            array_val_.push_back(elem);
        }
        return *this;
    }

    static json object(std::map<std::string, json> m = {}) {
        json j;
        j.type_ = value_t::object;
        j.object_val_ = std::move(m);
        return j;
    }

    static json array(std::vector<json> v = {}) {
        json j;
        j.type_ = value_t::array;
        j.array_val_ = std::move(v);
        return j;
    }

    bool is_null() const { return type_ == value_t::null; }
    bool is_boolean() const { return type_ == value_t::boolean; }
    bool is_number() const { return type_ == value_t::number_integer || type_ == value_t::number_float; }
    bool is_string() const { return type_ == value_t::string; }
    bool is_array() const { return type_ == value_t::array; }
    bool is_object() const { return type_ == value_t::object; }

    bool contains(const std::string& key) const {
        if (type_ != value_t::object) return false;
        return object_val_.find(key) != object_val_.end();
    }

    size_t size() const {
        if (type_ == value_t::array) return array_val_.size();
        if (type_ == value_t::object) return object_val_.size();
        return 0;
    }

    json& operator[](const std::string& key) {
        if (type_ == value_t::null) type_ = value_t::object;
        return object_val_[key];
    }

    const json& operator[](const std::string& key) const {
        static json empty_null;
        auto it = object_val_.find(key);
        if (it != object_val_.end()) return it->second;
        return empty_null;
    }

    json& operator[](size_t index) {
        if (type_ == value_t::null) type_ = value_t::array;
        if (index >= array_val_.size()) array_val_.resize(index + 1);
        return array_val_[index];
    }

    const json& operator[](size_t index) const {
        static json empty_null;
        if (type_ == value_t::array && index < array_val_.size()) return array_val_[index];
        return empty_null;
    }

    void push_back(const json& val) {
        if (type_ == value_t::null) type_ = value_t::array;
        if (type_ == value_t::array) array_val_.push_back(val);
    }

    template <typename T>
    T get() const;

    template <typename T>
    T value(const std::string& key, const T& default_val) const;

    std::string value(const std::string& key, const char* default_val) const;

    struct item_pair {
        std::string key;
        json& val;
    };

    std::vector<std::pair<std::string, json>> items() const {
        std::vector<std::pair<std::string, json>> res;
        if (type_ == value_t::object) {
            for (auto& [k, v] : object_val_) {
                res.push_back({k, v});
            }
        }
        return res;
    }

    std::string dump(int indent = -1, int current_indent = 0) const {
        std::string pad(indent > 0 ? (current_indent * indent) : 0, ' ');
        std::string next_pad(indent > 0 ? ((current_indent + 1) * indent) : 0, ' ');
        std::string newline = (indent >= 0) ? "\n" : "";

        switch (type_) {
            case value_t::null: return "null";
            case value_t::boolean: return bool_val_ ? "true" : "false";
            case value_t::number_integer: return std::to_string(int_val_);
            case value_t::number_float: {
                std::string s = std::to_string(float_val_);
                while (s.size() > 1 && s.back() == '0' && s[s.size() - 2] != '.') {
                    s.pop_back();
                }
                return s;
            }
            case value_t::string: {
                std::string out = "\"";
                for (char c : string_val_) {
                    if (c == '"') out += "\\\"";
                    else if (c == '\\') out += "\\\\";
                    else if (c == '\n') out += "\\n";
                    else if (c == '\r') out += "\\r";
                    else out += c;
                }
                out += "\"";
                return out;
            }
            case value_t::array: {
                if (array_val_.empty()) return "[]";
                std::string out = "[" + newline;
                for (size_t i = 0; i < array_val_.size(); ++i) {
                    out += next_pad + array_val_[i].dump(indent, current_indent + 1);
                    if (i + 1 < array_val_.size()) out += ",";
                    out += newline;
                }
                out += pad + "]";
                return out;
            }
            case value_t::object: {
                if (object_val_.empty()) return "{}";
                std::string out = "{" + newline;
                size_t i = 0;
                for (auto& [k, v] : object_val_) {
                    out += next_pad + "\"" + k + "\": " + v.dump(indent, current_indent + 1);
                    if (++i < object_val_.size()) out += ",";
                    out += newline;
                }
                out += pad + "}";
                return out;
            }
        }
        return "null";
    }

    static json parse(const std::string& str) {
        size_t index = 0;
        return parse_val(str, index);
    }

private:
    static void skip_whitespace(const std::string& str, size_t& i) {
        while (i < str.size() && (str[i] == ' ' || str[i] == '\t' || str[i] == '\n' || str[i] == '\r')) {
            ++i;
        }
    }

    static std::string parse_string_raw(const std::string& str, size_t& i) {
        ++i; // skip opening "
        std::string res;
        while (i < str.size() && str[i] != '"') {
            if (str[i] == '\\' && i + 1 < str.size()) {
                ++i;
                if (str[i] == 'n') res += '\n';
                else if (str[i] == 'r') res += '\r';
                else if (str[i] == 't') res += '\t';
                else res += str[i];
            } else {
                res += str[i];
            }
            ++i;
        }
        if (i < str.size()) ++i; // skip closing "
        return res;
    }

    static json parse_val(const std::string& str, size_t& i) {
        skip_whitespace(str, i);
        if (i >= str.size()) return json();

        char c = str[i];
        if (c == '{') {
            ++i;
            json j = json::object();
            skip_whitespace(str, i);
            if (i < str.size() && str[i] == '}') {
                ++i;
                return j;
            }
            while (i < str.size()) {
                skip_whitespace(str, i);
                if (str[i] != '"') break;
                std::string key = parse_string_raw(str, i);
                skip_whitespace(str, i);
                if (i < str.size() && str[i] == ':') ++i;
                json val = parse_val(str, i);
                j[key] = val;
                skip_whitespace(str, i);
                if (i < str.size() && str[i] == ',') {
                    ++i;
                    continue;
                } else if (i < str.size() && str[i] == '}') {
                    ++i;
                    break;
                } else {
                    break;
                }
            }
            return j;
        } else if (c == '[') {
            ++i;
            json j = json::array();
            skip_whitespace(str, i);
            if (i < str.size() && str[i] == ']') {
                ++i;
                return j;
            }
            while (i < str.size()) {
                json val = parse_val(str, i);
                j.push_back(val);
                skip_whitespace(str, i);
                if (i < str.size() && str[i] == ',') {
                    ++i;
                    continue;
                } else if (i < str.size() && str[i] == ']') {
                    ++i;
                    break;
                } else {
                    break;
                }
            }
            return j;
        } else if (c == '"') {
            return json(parse_string_raw(str, i));
        } else if (c == 't' || c == 'f') {
            bool val = (c == 't');
            while (i < str.size() && std::isalpha(static_cast<unsigned char>(str[i]))) ++i;
            return json(val);
        } else if (c == 'n') {
            while (i < str.size() && std::isalpha(static_cast<unsigned char>(str[i]))) ++i;
            return json();
        } else {
            // number
            size_t start = i;
            bool is_flt = false;
            if (str[i] == '-' || str[i] == '+') ++i;
            while (i < str.size() && (std::isdigit(static_cast<unsigned char>(str[i])) || str[i] == '.' || str[i] == 'e' || str[i] == 'E')) {
                if (str[i] == '.') is_flt = true;
                ++i;
            }
            std::string num_str = str.substr(start, i - start);
            if (is_flt) {
                return json(std::stod(num_str));
            } else {
                return json(static_cast<long long>(std::stoll(num_str)));
            }
        }
    }
};

template <> inline bool json::get<bool>() const { return bool_val_; }
template <> inline int json::get<int>() const { return static_cast<int>(int_val_); }
template <> inline long long json::get<long long>() const { return int_val_; }
template <> inline unsigned int json::get<unsigned int>() const { return static_cast<unsigned int>(int_val_); }
template <> inline unsigned long long json::get<unsigned long long>() const { return static_cast<unsigned long long>(int_val_); }
template <> inline double json::get<double>() const { return float_val_; }
template <> inline float json::get<float>() const { return static_cast<float>(float_val_); }
template <> inline std::string json::get<std::string>() const { return string_val_; }

template <typename T>
inline T json::value(const std::string& key, const T& default_val) const {
    if (!contains(key)) return default_val;
    return (*this)[key].get<T>();
}

inline std::string json::value(const std::string& key, const char* default_val) const {
    if (!contains(key)) return std::string(default_val ? default_val : "");
    return (*this)[key].get<std::string>();
}

} // namespace nlohmann

#endif // NLOHMANN_JSON_HPP_MOCK
