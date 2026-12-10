

class ReflectionRegistry {};

#include <string>
#include <vector>
using TypeID = uint64_t;

struct VariableInfo {
  std::string name;
  TypeID typeID;
  void *(*get)(void *instance);
  void (*set)(void *instance, void *value);
};

struct FunctionInfo {
  std::string name;
  TypeID returnTypeID;
  std::vector<TypeID> parameterTypes;
  void (*invoke)(void *instance, void **args, void *result);
};

struct ClassInfo {
  std::string name;
  TypeID typeID;
  size_t size;
  std::vector<VariableInfo> variables;
  std::vector<FunctionInfo> functions;

  void *(*ctor)();
  void (*dtor)(void *instance);
};

extern "C" void registerReflectionTypes(ReflectionRegistry *registry);