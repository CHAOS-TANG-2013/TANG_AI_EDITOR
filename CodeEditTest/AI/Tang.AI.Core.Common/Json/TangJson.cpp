//===--- JSON.cpp - JSON values, parsing and serialization ----------------===//
//
// Modeled after llvm/lib/Support/JSON.cpp.
//
//===----------------------------------------------------------------------===//
#include "TangJson.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>

using namespace Tang::AI::Json;

Value Value::array(const std::vector<std::string> &Strs) {
  Value V = array();
  for (const std::string &S : Strs)
    V.push_back(S);
  return V;
}

Value &Value::set(const std::string &Key, Value V) {
  K = Object;
  for (size_t I = 0; I < Keys.size(); ++I)
    if (Keys[I] == Key) {
      Elems[I] = std::move(V);
      return Elems[I];
    }
  Keys.push_back(Key);
  Elems.push_back(std::move(V));
  return Elems.back();
}

void Value::setIfNotEmpty(const std::string &Key, Value V) {
  switch (V.kind()) {
  case String:
    if (V.getAsString()->empty())
      return;
    break;
  case Array:
  case Object:
    if (V.empty())
      return;
    break;
  case Null:
    return;
  default:
    break;
  }
  set(Key, std::move(V));
}

const Value *Value::get(std::string_view Key) const {
  if (K != Object)
    return nullptr;
  for (size_t I = 0; I < Keys.size(); ++I)
    if (Keys[I] == Key)
      return &Elems[I];
  return nullptr;
}

//===----------------------------------------------------------------------===//
// Parser
//===----------------------------------------------------------------------===//

namespace {

class Parser {
  std::string_view Text;
  size_t Pos = 0;
  std::string &Err;

  bool fail(const std::string &Msg) {
    if (!Err.empty())
      return false;
    unsigned Line = 1, Col = 1;
    for (size_t I = 0; I < Pos && I < Text.size(); ++I) {
      if (Text[I] == '\n') {
        ++Line;
        Col = 1;
      } else {
        ++Col;
      }
    }
    Err = "line " + std::to_string(Line) + ", column " + std::to_string(Col) + ": " + Msg;
    return false;
  }
  void skipWS() {
    while (Pos < Text.size() && (Text[Pos] == ' ' || Text[Pos] == '\t' || Text[Pos] == '\n' || Text[Pos] == '\r'))
      ++Pos;
  }
  bool consume(std::string_view Lit) {
    if (Text.substr(Pos, Lit.size()) != Lit)
      return false;
    Pos += Lit.size();
    return true;
  }

  static void appendUTF8(std::string &Out, uint32_t CP) {
    if (CP < 0x80) {
      Out += static_cast<char>(CP);
    } else if (CP < 0x800) {
      Out += static_cast<char>(0xC0 | (CP >> 6));
      Out += static_cast<char>(0x80 | (CP & 0x3F));
    } else if (CP < 0x10000) {
      Out += static_cast<char>(0xE0 | (CP >> 12));
      Out += static_cast<char>(0x80 | ((CP >> 6) & 0x3F));
      Out += static_cast<char>(0x80 | (CP & 0x3F));
    } else {
      Out += static_cast<char>(0xF0 | (CP >> 18));
      Out += static_cast<char>(0x80 | ((CP >> 12) & 0x3F));
      Out += static_cast<char>(0x80 | ((CP >> 6) & 0x3F));
      Out += static_cast<char>(0x80 | (CP & 0x3F));
    }
  }

  bool parseHex4(uint32_t &Out) {
    if (Pos + 4 > Text.size())
      return fail("truncated \\u escape");
    Out = 0;
    for (int I = 0; I < 4; ++I) {
      char C = Text[Pos++];
      Out <<= 4;
      if (C >= '0' && C <= '9') Out |= static_cast<uint32_t>(C - '0');
      else if (C >= 'a' && C <= 'f') Out |= static_cast<uint32_t>(C - 'a' + 10);
      else if (C >= 'A' && C <= 'F') Out |= static_cast<uint32_t>(C - 'A' + 10);
      else return fail("invalid \\u escape");
    }
    return true;
  }

  bool parseString(std::string &Out) {
    ++Pos; // opening quote
    while (true) {
      if (Pos >= Text.size())
        return fail("unterminated string");
      char C = Text[Pos++];
      if (C == '"')
        return true;
      if (static_cast<unsigned char>(C) < 0x20)
        return fail("control character in string");
      if (C != '\\') {
        Out += C;
        continue;
      }
      if (Pos >= Text.size())
        return fail("unterminated string");
      switch (char E = Text[Pos++]) {
      case '"': Out += '"'; break;
      case '\\': Out += '\\'; break;
      case '/': Out += '/'; break;
      case 'b': Out += '\b'; break;
      case 'f': Out += '\f'; break;
      case 'n': Out += '\n'; break;
      case 'r': Out += '\r'; break;
      case 't': Out += '\t'; break;
      case 'u': {
        uint32_t CP;
        if (!parseHex4(CP))
          return false;
        if (CP >= 0xD800 && CP <= 0xDBFF && consume("\\u")) {
          uint32_t Lo;
          if (!parseHex4(Lo))
            return false;
          if (Lo >= 0xDC00 && Lo <= 0xDFFF)
            CP = 0x10000 + ((CP - 0xD800) << 10) + (Lo - 0xDC00);
        }
        appendUTF8(Out, CP);
        break;
      }
      default:
        (void)E;
        return fail("invalid escape sequence");
      }
    }
  }

  bool parseNumber(Value &Out) {
    size_t Start = Pos;
    if (Pos < Text.size() && Text[Pos] == '-')
      ++Pos;
    bool Integer = true;
    auto Digits = [&] {
      size_t B = Pos;
      while (Pos < Text.size() && Text[Pos] >= '0' && Text[Pos] <= '9')
        ++Pos;
      return Pos > B;
    };
    if (!Digits())
      return fail("invalid number");
    if (Pos < Text.size() && Text[Pos] == '.') {
      ++Pos;
      Integer = false;
      if (!Digits())
        return fail("invalid number");
    }
    if (Pos < Text.size() && (Text[Pos] == 'e' || Text[Pos] == 'E')) {
      ++Pos;
      Integer = false;
      if (Pos < Text.size() && (Text[Pos] == '+' || Text[Pos] == '-'))
        ++Pos;
      if (!Digits())
        return fail("invalid number");
    }
    std::string Num(Text.substr(Start, Pos - Start));
    double D = std::strtod(Num.c_str(), nullptr);
    Out = Integer ? Value(static_cast<int64_t>(D)) : Value(D);
    return true;
  }

public:
  Parser(std::string_view T, std::string &E) : Text(T), Err(E) {}

  bool parseValue(Value &Out, unsigned Depth = 0) {
    if (Depth > 256)
      return fail("nesting too deep");
    skipWS();
    if (Pos >= Text.size())
      return fail("unexpected end of input");
    char C = Text[Pos];
    if (C == '{') {
      ++Pos;
      Out = Value::object();
      skipWS();
      if (consume("}"))
        return true;
      while (true) {
        skipWS();
        if (Pos >= Text.size() || Text[Pos] != '"')
          return fail("expected object key");
        std::string Key;
        if (!parseString(Key))
          return false;
        skipWS();
        if (!consume(":"))
          return fail("expected ':'");
        Value V;
        if (!parseValue(V, Depth + 1))
          return false;
        Out.set(Key, std::move(V));
        skipWS();
        if (consume(","))
          continue;
        if (consume("}"))
          return true;
        return fail("expected ',' or '}'");
      }
    }
    if (C == '[') {
      ++Pos;
      Out = Value::array();
      skipWS();
      if (consume("]"))
        return true;
      while (true) {
        Value V;
        if (!parseValue(V, Depth + 1))
          return false;
        Out.push_back(std::move(V));
        skipWS();
        if (consume(","))
          continue;
        if (consume("]"))
          return true;
        return fail("expected ',' or ']'");
      }
    }
    if (C == '"') {
      std::string S;
      if (!parseString(S))
        return false;
      Out = Value(std::move(S));
      return true;
    }
    if (consume("true")) { Out = Value(true); return true; }
    if (consume("false")) { Out = Value(false); return true; }
    if (consume("null")) { Out = Value(); return true; }
    if (C == '-' || (C >= '0' && C <= '9'))
      return parseNumber(Out);
    return fail(std::string("unexpected character '") + C + "'");
  }

  bool parseDocument(Value &Out) {
    // Tolerate a UTF-8 BOM.
    if (Text.substr(0, 3) == "\xEF\xBB\xBF")
      Pos = 3;
    if (!parseValue(Out))
      return false;
    skipWS();
    if (Pos != Text.size())
      return fail("trailing characters after JSON value");
    return true;
  }
};

void escapeInto(std::string &Out, const std::string &S) {
  Out += '"';
  for (unsigned char C : S) {
    switch (C) {
    case '"': Out += "\\\""; break;
    case '\\': Out += "\\\\"; break;
    case '\n': Out += "\\n"; break;
    case '\r': Out += "\\r"; break;
    case '\t': Out += "\\t"; break;
    case '\b': Out += "\\b"; break;
    case '\f': Out += "\\f"; break;
    default:
      if (C < 0x20) {
        char Buf[8];
        std::snprintf(Buf, sizeof(Buf), "\\u%04x", C);
        Out += Buf;
      } else {
        Out += static_cast<char>(C);
      }
    }
  }
  Out += '"';
}

} // namespace

std::optional<Value> Tang::AI::Json::parse(std::string_view Text, std::string &Error) {
  Error.clear();
  Value V;
  Parser P(Text, Error);
  if (!P.parseDocument(V))
    return std::nullopt;
  return V;
}

//===----------------------------------------------------------------------===//
// Serializer
//===----------------------------------------------------------------------===//

static void serializeInto(std::string &Out, const Value &V, bool Pretty, unsigned Indent);

namespace Tang {
namespace AI {
namespace Json {
std::string serialize(const Value &V, bool Pretty) {
  std::string Out;
  serializeInto(Out, V, Pretty, 0);
  return Out;
}
} // namespace Json
} // namespace AI
} // namespace Tang

static void newline(std::string &Out, bool Pretty, unsigned Indent) {
  if (!Pretty)
    return;
  Out += '\n';
  Out.append(Indent * 2, ' ');
}

static void serializeInto(std::string &Out, const Value &V, bool Pretty, unsigned Indent) {
  switch (V.kind()) {
  case Value::Null:
    Out += "null";
    return;
  case Value::Boolean:
    Out += *V.getAsBoolean() ? "true" : "false";
    return;
  case Value::Number: {
    double D = *V.getAsNumber();
    char Buf[32];
    if (std::isfinite(D) && D == std::floor(D) && std::fabs(D) < 9.0e15)
      std::snprintf(Buf, sizeof(Buf), "%.0f", D);
    else if (std::isfinite(D))
      std::snprintf(Buf, sizeof(Buf), "%.17g", D);
    else
      std::snprintf(Buf, sizeof(Buf), "null");
    Out += Buf;
    return;
  }
  case Value::String:
    escapeInto(Out, *V.getAsString());
    return;
  case Value::Array: {
    const auto &Elems = *V.getAsArray();
    if (Elems.empty()) {
      Out += "[]";
      return;
    }
    Out += '[';
    for (size_t I = 0; I < Elems.size(); ++I) {
      if (I)
        Out += ',';
      newline(Out, Pretty, Indent + 1);
      serializeInto(Out, Elems[I], Pretty, Indent + 1);
    }
    newline(Out, Pretty, Indent);
    Out += ']';
    return;
  }
  case Value::Object: {
    const auto &Keys = V.keys();
    if (Keys.empty()) {
      Out += "{}";
      return;
    }
    Out += '{';
    for (size_t I = 0; I < Keys.size(); ++I) {
      if (I)
        Out += ',';
      newline(Out, Pretty, Indent + 1);
      escapeInto(Out, Keys[I]);
      Out += Pretty ? ": " : ":";
      serializeInto(Out, V.values()[I], Pretty, Indent + 1);
    }
    newline(Out, Pretty, Indent);
    Out += '}';
    return;
  }
  }
}
