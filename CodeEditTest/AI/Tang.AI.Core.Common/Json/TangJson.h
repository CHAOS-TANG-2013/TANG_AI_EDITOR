//===--- JSON.h - JSON values, parsing and serialization --------*- C++ -*-===//
//
// A small stand-in for llvm/Support/JSON.h: a dynamically typed json::Value,
// a strict RFC 8259 parser and a serializer. Objects keep insertion order so
// generated output is stable and readable.
//
//===----------------------------------------------------------------------===//
#ifndef TANG_AI_JSON_H
#define TANG_AI_JSON_H

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace Tang {
namespace AI {
namespace Json {

class Value {
public:
  enum Kind { Null, Boolean, Number, String, Array, Object };

private:
  Kind K = Null;
  bool B = false;
  double N = 0;
  bool IsInteger = false;
  std::string S;
  std::vector<Value> Elems;      // Array elements, or object values.
  std::vector<std::string> Keys; // Object keys (parallel to Elems).

public:
  Value() = default;
  Value(std::nullptr_t) {}
  Value(bool V) : K(Boolean), B(V) {}
  Value(int V) : K(Number), N(V), IsInteger(true) {}
  Value(unsigned V) : K(Number), N(V), IsInteger(true) {}
  Value(int64_t V) : K(Number), N(static_cast<double>(V)), IsInteger(true) {}
  Value(uint64_t V) : K(Number), N(static_cast<double>(V)), IsInteger(true) {}
  Value(double V) : K(Number), N(V) {}
  Value(const char *V) : K(String), S(V) {}
  Value(std::string V) : K(String), S(std::move(V)) {}
  Value(std::string_view V) : K(String), S(V) {}

  static Value array() { Value V; V.K = Array; return V; }
  static Value object() { Value V; V.K = Object; return V; }
  /// Builds an array of strings.
  static Value array(const std::vector<std::string> &Strs);

  Kind kind() const { return K; }
  bool isNull() const { return K == Null; }

  std::optional<bool> getAsBoolean() const { return K == Boolean ? std::optional<bool>(B) : std::nullopt; }
  std::optional<double> getAsNumber() const { return K == Number ? std::optional<double>(N) : std::nullopt; }
  const std::string *getAsString() const { return K == String ? &S : nullptr; }
  const std::vector<Value> *getAsArray() const { return K == Array ? &Elems : nullptr; }

  // Array interface.
  void push_back(Value V) { Elems.push_back(std::move(V)); }
  size_t size() const { return Elems.size(); }
  bool empty() const { return Elems.empty(); }

  // Object interface. set() replaces an existing key in place.
  Value &set(const std::string &Key, Value V);
  /// Sets the key only when \p V is a non-empty string / array / object.
  void setIfNotEmpty(const std::string &Key, Value V);
  const Value *get(std::string_view Key) const;
  Value *get(std::string_view Key) {
    return const_cast<Value *>(static_cast<const Value *>(this)->get(Key));
  }
  const std::vector<std::string> &keys() const { return Keys; }
  const std::vector<Value> &values() const { return Elems; }

};

/// Parses a JSON document. On failure returns std::nullopt and sets \p Error
/// to "line L, column C: message".
std::optional<Value> parse(std::string_view Text, std::string &Error);

/// Serializes \p V as UTF-8 JSON (2-space indented when \p Pretty).
std::string serialize(const Value &V, bool Pretty = true);

} // namespace Json
} // namespace AI
} // namespace Tang

#endif
