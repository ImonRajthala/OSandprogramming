# C Structures Practice

- `student.c`: basic struct with `id` and `grade`
- `struct_1.c`: adds name, address, marks, 11 records in an array and 2 more instances

## Run

```bash
gcc struct_1.c -o struct_1
./struct_1
```

## Questions and Answers

### 1. Which operator accesses a single item inside a struct variable?
The dot operator (`.`), for example `s1.id`. With a pointer to a struct, use the arrow operator (`->`).

### 2. How are the variables of a struct arranged in RAM?
They are placed in one block of memory, in the order they are declared, at increasing addresses. The compiler may add padding between members or at the end so that each member is properly aligned.

### 3. Why is a struct 8 bytes when its variables add up to 5?
In `student.c`, `int id` takes 4 bytes and `char grade` takes 1. The compiler adds 3 padding bytes at the end so the size is a multiple of 4, which keeps `id` aligned in arrays. These sizes are typical and can differ between systems.

### 4. Which keyword creates a custom compound data type blueprint?
`struct`

### 5. Define name inside Student, and create and initialize 2 more instances.
`name` is declared as `char name[50];`. The new instances in `struct_1.c` are:

```c
struct Student s2 = {112, 'A', "Kiran Poudel", "Dhangadhi, Nepal", 89.0f};
struct Student s3 = {113, 'B', "Sabina Lama", "Banepa, Nepal", 76.5f};
```

## Learning Outcomes

After working through this project, you should be able to:

1. Define a custom data type with `struct`.
2. Create and initialize struct instances and arrays of structs.
3. Read members with the dot operator.
4. Print many records with a `for` loop.
5. Measure sizes with `sizeof` and print them with `%zu`.
6. Explain structure padding and alignment.
7. Compile and run a C program with `gcc`.

## Chart of Everything

```mermaid
flowchart TD
    A["struct Student"] --> B["Members"]
    B --> B1["int id"]
    B --> B2["char grade"]
    B --> B3["char name, 50"]
    B --> B4["char address, 100"]
    B --> B5["float marks"]
    A --> C["Instances"]
    C --> C1["students array: 11 records"]
    C --> C2["s2 and s3"]
    C1 --> D["Dot operator and for loop"]
    C2 --> D
    D --> E["printf output"]
    A --> F["Memory: sizeof"]
    F --> G["159 bytes of members + 1 padding = 160"]
```

## Memory Layout (`struct_1.c`, typical system)

| Member | Byte offset | Size in bytes |
|---|---|---|
| `id` | 0 | 4 |
| `grade` | 4 | 1 |
| `name` | 5 | 50 |
| `address` | 55 | 100 |
| padding | 155 | 1 |
| `marks` | 156 | 4 |
| **Total** | | **160** |
