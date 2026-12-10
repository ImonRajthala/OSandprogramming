# Lab 5: Classification of C Functions by Arguments and Return Values

**Module:** Programming and Operating Systems
**Environment:** Online C compiler

## Abstract

This lab examines the classification of C functions according to two properties: whether a function accepts input arguments and whether it returns a value to its caller. These properties give four categories: (1) no arguments and no return value, (2) no arguments with a return value, (3) arguments with no return value, and (4) arguments with a return value. Each category was implemented as a minimal C program and compiled and executed independently using an online C compiler, so that the effect of each function signature could be observed in isolation. The outputs matched expectations in every case. The lab showed that understanding these signatures and data-passing mechanisms is foundational for modular C programming.

## Files

| File | Type | Description | Expected Output |
|------|------|-------------|-----------------|
| `type1_noargs_noreturn.c` | Type 1 | No arguments, no return value | `No arguments and No return!` |
| `type2_noargs_return.c` | Type 2 | No arguments, with return value | `Got: 42` |
| `type3_args_noreturn.c` | Type 3 | With arguments, no return value | `Sum is: 8` |
| `type4_args_return.c` | Type 4 | With arguments, with return value | `Result: 8` |

Outputs:
<img width="241" height="97" alt="\n Screenshot 2026-12-10 103056" src="https://github.com/user-attachments/assets/e1ba1bfd-8472-4103-90cf-b9a796200912 \n" />
<img width="335" height="82" alt="Screenshot 2026-12-10 103016" src="https://github.com/user-attachments/assets/05f16798-66c0-4afe-a1f1-4b6465ded104 \n" />
<img width="200" height="116" alt="Screenshot 2026-12-10 103451" src="https://github.com/user-attachments/assets/0414e45d-0ecb-4de3-8c74-6aa70933af85 \n" />
<img width="303" height="132" alt="Screenshot 2026-12-10 103356" src="https://github.com/user-attachments/assets/0aa0e731-e6dc-4fe3-a11c-6293c90e4a41 \n" />


## How to Run

The programs were run in an online C compiler. To run them locally instead:

```bash
gcc type1_noargs_noreturn.c -o type1
./type1
```

Repeat for the other files.

## Observations

- **Return type:** A `void` return type means the function produces no value, so it cannot be used in an expression or assigned to a variable. Non-`void` functions (Types 2 and 4) return a value of their declared type, which the caller can store, as in `int n = get_fixed_number();`.
- **Parameter lists:** `(void)` explicitly declares that a function takes no arguments. An empty `()` in older C means the parameters are unspecified, so `(void)` is the preferred form. Parameters (Types 3 and 4) are passed by value, so the function works on copies of `a` and `b` and cannot modify the caller's variables.
- **Control flow:** `return` immediately exits the function and transfers control back to the call site. Any statements after it on that path are not executed.
- **Side effects versus data:** Types 1 and 3 work through side effects such as printing with `printf`. Types 2 and 4 pass results back through the return value, which makes them easier to reuse and test.
- **Compilation and execution:** Each program was compiled and run independently in an online C compiler. Each function is defined before `main()`, so no separate prototype was needed. Defining or declaring a function before use lets the compiler check argument and return types.
- **Design choice:** Use Type 4 when a function computes a result, Type 3 or Type 1 for output or actions only, and Type 2 for generating or retrieving data without inputs.

## Conclusion

Understanding these four function signatures is foundational for modular C programming. By isolating argument passing and return mechanisms, you can correctly design functions for specific tasks, avoid common errors such as unused return values or missing parameters, and build reusable code modules.
