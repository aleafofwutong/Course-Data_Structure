# Course-Data_Structure

My Data Structure codes, homeworks and exercises written in C.

---

## Contents

### [LinkedList](LinkedList/)
| File | Description |
|------|-------------|
| [singly_linked_list.c](LinkedList/singly_linked_list.c) | Singly linked list – insert at head/tail/position, delete, search, print |
| [doubly_linked_list.c](LinkedList/doubly_linked_list.c) | Doubly linked list – insert at head/tail, delete, search, forward/backward print |

### [Stack](Stack/)
| File | Description |
|------|-------------|
| [stack_array.c](Stack/stack_array.c) | Array-based stack – push, pop, peek, print |

### [Queue](Queue/)
| File | Description |
|------|-------------|
| [queue_array.c](Queue/queue_array.c) | Circular array-based queue – enqueue, dequeue, front, print |

### [BinarySearchTree](BinarySearchTree/)
| File | Description |
|------|-------------|
| [bst.c](BinarySearchTree/bst.c) | BST – insert, delete, search, in/pre/post-order traversal, min/max, height |

### [SortingAlgorithms](SortingAlgorithms/)
| File | Description |
|------|-------------|
| [sorting.c](SortingAlgorithms/sorting.c) | Bubble Sort, Selection Sort, Insertion Sort, Merge Sort, Quick Sort |

### [homework\_0](homework_0/)
| File | Description |
|------|-------------|
| [getprimenum.c](homework_0/getprimenum.c) | `is_prime` via trial division with `sqrt`, print/count all primes up to N |

---

## Build & Run

Each file is a standalone C program.  Compile with any C99-compatible compiler:

```bash
gcc -Wall -Wextra -o <output> <file>.c
./<output>
```

**Example:**

```bash
gcc -Wall -Wextra -o bst BinarySearchTree/bst.c
./bst
```

> **Note — math library (`-lm`):** Files that use `sqrt()` or other functions from `<math.h>` must be linked with `-lm`:
> ```bash
> gcc -Wall -Wextra -g -o get homework_0/getprimenum.c -lm
> ```
> Omitting `-lm` causes an `undefined reference to 'sqrt'` linker error.
