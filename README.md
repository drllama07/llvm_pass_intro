# LLVM Module Pass

## Running Guide:

### My Enviromnet:
- MACOS with apple-M4
- LLVM installed via Homebrew 
- LLVM config version: 21.1.8
- Clang Homebrew clang version 21.1.8
- OPT version Homebrew LLVM version 21.1.8


1. Adding LLVM to our path(APPLE silicon):
```bash 
echo 'export PATH="/opt/homebrew/opt/llvm/bin:$PATH"' >> ~/.zshrc
source ~/.zshrc
```

2. Compile the LLVM Pass
On macOS:
```bash 
clang++ -std=c++17 -fPIC -shared CountPass.cpp \
  $(llvm-config --cxxflags --ldflags --libs core passes) \
  -o CountPass.dylib
```

3. Convert C Code to LLVM IR
Convert your test program to LLVM IR.
```bash 
clang -O0 -emit-llvm -S test.c -o test.ll
```

4. Run LLVM Pass
```bash 
opt -load-pass-plugin ./CountPass.dylib \
    -passes=count-pass \
    test.ll
```

5. Example
You can test the code using the provided program `test.c`.
You should get an output like: 
```bash 
Functions: 1
Basic Blocks: 10
```

### Credits: 
Some good starting points:
- https://www.cs.cornell.edu/courses/cs6120/2019fa/project/3/
- https://releases.llvm.org/1.6/docs/WritingAnLLVMPass.html#makefile
- https://medium.com/@mshockwave/writing-llvm-pass-in-2018-part-i-531c700e85eb