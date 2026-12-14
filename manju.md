# Postfix Expression Evaluation Using Stack (C)

## Files
- `main.c` — complete C program for postfix evaluation using an array-based stack.
- `sample_input.txt` — sample expressions to test.
- `.gitignore` — ignores common compiled files.

## Requirements
- GCC or another C compiler
- A terminal / command prompt

## Compile
```bash
gcc main.c -o postfix
```

## Run
```bash
./postfix
```
On Windows:
```bash
postfix.exe
```

## Example
Input:
```text
5 6 2 + * 12 4 / -
```

Output ends with:
```text
Final result = 47
```

The program prints each PUSH and POP operation and displays the stack after each token.

## Error handling
The program detects:
- Empty expressions
- Missing operands / stack underflow
- Extra operands remaining after evaluation
- Division by zero
- Invalid tokens or operators
- Stack overflow and overly long input

Enter tokens separated by spaces. Supported operators: `+`, `-`, `*`, `/`.
Division uses integer division.

## Complexity
For an expression containing `n` tokens:
- **Time complexity:** O(n), because each token is processed once.
- **Space complexity:** O(n) in the worst case, for the stack.

## GitHub upload
Create a repository, for example `postfix-expression-evaluation`, then upload these files:
`main.c`, `README.md`, `sample_input.txt`, and `.gitignore`.
