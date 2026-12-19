#lamingo

lamingo is a lightweight command-line DSL (domain-specific language) for interacting with local AI models via Ollama.

It extends the standard shell with space-separated command pipelines, variables, block commands, and a custom script format (.lam). With lamingo you can ask an AI to write code, save it to a file, read it back into a variable, and execute it — all in a single script or command line, without restarting the program or manually copying text.

Ollama is an optional dependency. Without it, lamingo still works as a basic command processor.

How to build

You need a C compiler (e.g. gcc or clang). The project targets C89.

```bash
gcc lamingo.c -o lamingo
```

On Windows you can use MinGW or TCC.

How to run

Run the compiled executable. To execute a .lam script, pass the filename as an argument:

```bash
./lamingo
```

or

```bash
./lamingo script.lam
```

Additional launch flags:

· -Clear — disable banner and prompt output
· -Memory <size> — set buffer size
· -Join <separator> — set the token separator used when joining arguments
· -Run <file> — execute a .lam script

What it is

lamingo is a mini automation language built on top of Ollama.

Instead of typing long terminal commands, you write commands separated by spaces, using block markers for multi-word arguments.

Example script (example.lam):

```text
AUTO-START
START
INIT
INSTALL llama3
ASK llama3 write a short poem about atoms ASK-END ASK-IN poem.txt
OPEN poem.txt
PRINT $TEXT
REMOVE llama3
EXIT
```

What happens here:

· AUTO-START checks whether Ollama is installed and installs it if missing.
· START verifies Ollama is available.
· INIT starts the Ollama server in the background.
· INSTALL llama3 downloads the model.
· ASK ... ASK-END ASK-IN poem.txt sends a prompt to the model and writes the answer to poem.txt.
· OPEN poem.txt reads the file into the $TEXT variable.
· PRINT $TEXT prints the contents of the variable.
· REMOVE llama3 removes the model.
· EXIT terminates the program.

Key features:

· Space-separated command pipelines with block terminators (ASK-END, SHELL-END, WRITE-IN, WRITE-INTO).
· Variables: $TEXT (file contents), $DEFAULT (default value), $NONE (space), $NULL (empty), $END-LINE (newline).
· Model management (install, remove, list, stop, top).
· Script files with the .lam extension.
· File reading and writing (OPEN, WRITE).
· Configurable token joining via SET_JOIN and the -Join flag.
· Cross-platform support (Windows and Unix) with a single C89 codebase.

Author: rost999-dev. License: MIT.
