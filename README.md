# Thompson NFA Regular Expression Engine

### What is it?
It is an engine that will take in a text file and a pattern as input and then efficiently find that pattern of letters in the text file.

### How to run this program?
1. Download this folder from the  GitHub repository.
2. Using a terminal, compile the "src_code.cpp" into "a.exe" executable file using the command ```g++ src_code.cpp -o a ```.
3. Put the text you want the engine to search, in the "input.txt" file.
4. To execute, run ```./a "<pattern>" "input.txt"``` on the terminal (replacing `<pattern>` with your regex string).
   > ⚠️ **Note on Reserved Characters:** Do not try to search for the characters `!`, `#`, `(`, `)`, `*`, `.`, or `|` as literal text. The symbols `(`, `)`, `*`, and `|` function strictly as regex operators. The symbols `!`, `#`, and `.` are reserved exclusively for the engine's internal state tracking.
5. The output will be printed on the terminal.
6. If you want, you can create your own .txt file in the folder and put your text in it. Then, while running the program, you need to run, ```./a "<pattern>" "<name_of_my_file>" ```.

### Implementation
It is trivial to implement the brute force of this solution in O((length of input pattern)*(length of text in the text file)). But this approach will fail if the input is dynamic and is expressed through regular expression operators. "Kleene star" operator introduces dynamic lengths and "alternation" operator introduces dynamic choices in the input.

The implementation of the program is as follows:

1. Input pattern which is expressed through letters and regex operators is read.
2. The input is parsed and a '.' operator is introduced to express concatenation.
3. This input pattern is then converted into postfix expression using ***Shunting Yard algorithm***.
4. This postfix expression is converted into a graph using ***Thompson's Construction Algorithm***.
5. The input file is read line-by-line, and a specialized Breadth-First Search (BFS) executes **Parallel State Tracking** across the graph to match the text against the pattern.
> **Note on Parallel State Tracking:** Because an NFA can exist in multiple states at the exact same instant (especially when handling epsilon `#` transitions), the BFS tracks a *set* of multiple active states concurrently. It advances all valid paths in lockstep as each character is processed.
>
> * **Nested Closure Handling:** This tracking mechanism natively accounts for complex nested expressions like `(a*)*`. It detects already-visited states within the same character cycle, safely navigating infinite epsilon loops without crashing or triggering segmentation faults.

### Learning outcomes
1. Algorithms learned - **Shunting Yard algorithm, Thompson's construction algorithm, NFA simulation algorithm**.
2. Learned how compilers work under the hood and transform our code into instructions for the computer.