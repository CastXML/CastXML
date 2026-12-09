#include <memory>
#include <utility>

#include "clang/Frontend/CompilerInstance.h"
#include "clang/Frontend/CompilerInvocation.h"
#include "clang/Frontend/FrontendActions.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/Config/llvm-config.h"
#if LLVM_VERSION_MAJOR >= 22
#  include "clang/Driver/CreateInvocationFromArgs.h"
#else
#  include "clang/Frontend/Utils.h"
#endif
#if LLVM_VERSION_MAJOR >= 20 && LLVM_VERSION_MAJOR < 22
#  include "llvm/Support/VirtualFileSystem.h"
#endif

int main(int argc, char** argv)
{
  llvm::SmallVector<char const*, 16> args{ "clang", "--precompile" };
  if (argc < 3) {
    return 1;
  }
  args.append(argv + 2, argv + argc);
  std::shared_ptr<clang::CompilerInvocation> invocation =
    clang::createInvocation(args);
  if (!invocation) {
    return 1;
  }

  invocation->getFrontendOpts().OutputFile = argv[1];
#if LLVM_VERSION_MAJOR >= 21
  clang::CompilerInstance compiler(std::move(invocation));
#else
  clang::CompilerInstance compiler;
  compiler.setInvocation(std::move(invocation));
#endif
  compiler.createDiagnostics(
#if LLVM_VERSION_MAJOR >= 20 && LLVM_VERSION_MAJOR < 22
    *llvm::vfs::getRealFileSystem()
#endif
  );
  if (!compiler.hasDiagnostics()) {
    return 1;
  }

  clang::GenerateModuleInterfaceAction action;
  return compiler.ExecuteAction(action) ? 0 : 1;
}
