# The-programing-language-Neon
Neon is an educational programming-language prototype that compiles `.Neon` source files to C++17 and runs the generated executable.

## Build

```sh
make
./neon main.Neon
```

For example:

```text
Load std.io
program Hello begin
    int answer = 40 + 2;
    print "Hello from Neon";
    print answer;
end
```

Supported syntax currently includes:

- `program Name begin ... end`
- `program Name begin ... program Name end`
- `Load std.io`
- `int`, `double`, `char`, and `string` declarations
- variable initialization and assignment
- integer arithmetic with `+`, `-`, `*`, `/`, and `%`
- `print <expression>;`
- comments with `//` and `/* ... */`

🎯 Project Purpose
Primary Goal: Educational language for beginners that teaches lexer/parser concepts while being simpler than C++ but faster than interpreters.

Target Use Cases:

Console games (Snake without libraries)

Compiler experimentation

Learning state machines in parsing

C++/ASM code generation practice

🏗️ Development Status
text
✅ Lexer prototype (C++ token_type enum)
✅ Basic syntax design (blocks + English keywords)
🔄 Token parsing (KEYWORD/IDENTIFIER/NUMBER)
⏳ Recursive descent parser
⏳ C++ backend generator
⏳ Type system (int/double/char)
💻 Core Features (Planned)
text
Load std.io
program Name begin
    int x = 42
    print "Hello Neon!"
end
Key Advantages:

begin/end blocks → No {} confusion

Load std.io → Simple imports

Explicit types → Safer than JS, simpler than C++

English keywords → Readable for students

🎮 Example Applications
Snake Game - Console version without libraries

Calculator - Basic arithmetic parser

State Machine Simulator - FSM visualizer
