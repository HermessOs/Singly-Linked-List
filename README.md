# Singly Linked List – Student Record Manager (C)

A console-based C program that implements a **singly linked list** for managing student records, built as part of coursework on data structures. It supports building a list interactively, inserting and deleting nodes at flexible positions (by index or by a unique ID), and reversing the entire list.

## Features

- **Dynamic node creation** — each node stores a name, a unique ID (`am`), and a balance (`wallet`)
- **Duplicate ID prevention** — rejects a new ID if it's already used in the list
- **Input validation** — safe, robust reading of integers, floats, and strings (handles bad input, empty names, negative balances, and buffer overflow)
- **Flexible insert** — insert before the head, after the tail, at a specific position, or after a node found by ID
- **Flexible delete** — delete the head, the tail, a node at a specific position, or a node found by ID
- **List reversal** — iteratively reverses the linked list in place
- **Length calculation** and **safe display** of the list at any point

## Data Structure

```c
typedef struct Node {
    char name[50];
    i32  am;       // unique identifier
    f32  wallet;   // balance
    struct Node *next;
} Node;
```

The project uses fixed-width integer/float typedefs (`i8`, `i32`, `u32`, `f32`, etc., via `<stdint.h>`) for explicit, portable type sizing.

## Insert / Delete Position Codes

Both `insert()` and `deleteNode()` use the same convention for the position argument:

| Value      | Meaning                                   |
|------------|--------------------------------------------|
| `0`        | Insert before / delete the **head**       |
| `> 0`      | Insert after / delete at a specific **position** (1-indexed) |
| `-1`       | Insert at / delete the **tail**           |
| `< -1`     | Insert after / delete the node matching a given **AM (ID)**, prompted separately |


The program will:

1. Prompt you to enter records (`AM`, `Name`, `Wallet`) one at a time. Enter a negative `AM` to stop.
2. Display the resulting list.
3. Ask if you'd like to insert additional nodes, using the position codes above.
4. Display the list after insertion.
5. Ask if you'd like to delete nodes, using the same position codes.
6. Display the list after deletion.
7. Reverse the list and display the final, inverted result.

### Example

```
Enter AM: (-1 to stop): 101
Enter Name: alice
Enter cost: 250.5
Enter AM: (-1 to stop): 102
Enter Name: bob
Enter cost: 75.0
Enter AM: (-1 to stop): -1

your linked list
Name: alice AM: 101 cost: 250.50
Name: bob AM: 102 cost: 75.00
```

## Notes

- Names are automatically converted to lowercase on input.
- The program guards against invalid or negative input for numeric fields, re-prompting until valid data is entered.
- Written for a university data structures course (linked list exercises).
