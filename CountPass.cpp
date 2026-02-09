#include "llvm/IR/Module.h"
#include "llvm/IR/PassManager.h"
#include "llvm/Support/raw_ostream.h"
#include "llvm/Passes/PassPlugin.h"
#include "llvm/Passes/PassBuilder.h"

using namespace llvm; // to access functions defined in llvm

// I used ChatGPT to give me a starting point for this program.
// Module Pass logic, modern LLVM style without inheriting llvm::Pass family.
// Anonymous namespace to avoid name conflicts and this is LLVM's preferred style.
namespace {
          struct CountPass : public PassInfoMixin<CountPass> { // Inherit from PassInfoMixin which like a template for our pass

            PreservedAnalyses run(Module &M, ModuleAnalysisManager &) { // We create a Module pass and we could create a Function pass using -> llvm::Function &F, llvm::FunctionAnalysisManager &FAM
                // Counters 
                int num_funcs = 0;
                int num_blocks = 0;

                for (Function &F : M) { // for every function
                    if (F.isDeclaration()) continue; // Skip function declarations and only count functions defined in the current module.
                    num_funcs++;
                    for (BasicBlock &BB : F) { // for every basic block 
                        num_blocks++; // Counts basic blocks such as if, then ,and else structures.
                    }
                }

                errs() << "Functions: " << num_funcs << "\n"; // errs() is llvm provided output stream just lile std::cout.
                errs() << "Basic Blocks: " << num_blocks << "\n";

                return PreservedAnalyses::all(); // this indicates that we didn't modify M.
            }
        };
}


// Not in an anonymous namespace as this is the part of the program that interacts with LLVM.
// Disables C++ name mangling to allow LLVM call the pass.
// In general this is used to convert command-line text into a C++ pass object.
extern "C" LLVM_ATTRIBUTE_WEAK PassPluginLibraryInfo
llvmGetPassPluginInfo() {
    return {
        LLVM_PLUGIN_API_VERSION,
        "CountPass",
        LLVM_VERSION_STRING,
        // We pass PassBuilder as a parameter to our C++ lambda function.
        [](PassBuilder &PB) { 
            // Allows users to run our pass using -passes= 
            PB.registerPipelineParsingCallback(
                // If we find a matching call for our pass we add it to the ModulePassManager
                [](StringRef Name, ModulePassManager &MPM,
                   ArrayRef<PassBuilder::PipelineElement>) {
                    if (Name == "count-pass") {
                        MPM.addPass(CountPass());
                        return true;
                    }
                    return false;
                });
        }
    };
}