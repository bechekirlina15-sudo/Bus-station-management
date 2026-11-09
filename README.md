<<<<<<< HEAD
# Project 6 — Bus Station Management (skeleton)

Singly linked list of bus departures, split into modules.
Every function exists as a placeholder with a `// TODO` describing what to implement.
The skeleton already compiles with `make` and runs (it exits immediately until the menu is written).

## Architecture (layers)

```
            main.c            the menu loop, owns the list head
           /      \
       menu.c    station.c    the 9 features (talk to the user)
          \      /     \
          input.c     list.c  linked-list operations (no printf/scanf)
              \        /
             departure.c      the Departure node + Time helpers
```

A file may only `#include` headers from its own layer or below — never above.

| Module | Role | Main functions |
|---|---|---|
| `departure.h/.c` | Data types `Time`, `Departure` (node) | `departure_create`, `departure_print`, `departure_is_full`, `time_compare`, `time_is_valid` |
| `list.h/.c` | Linked list operations | `list_find`, `list_insert`, `list_delete`, `list_sort_by_time`, `list_length`, `list_free` |
| `input.h/.c` | Safe keyboard input | `read_int`, `read_int_range`, `read_string`, `read_time` |
| `station.h/.c` | Menu features 1–9 | `op_add_departure` … `op_display_statistics` |
| `menu.h/.c` | Menu display + choice | `menu_show`, `menu_get_choice` |
| `main.c` | Main loop, feature 10 (free memory) | `main` (already written) |

## Feature → function map

| # | Feature | `station.c` | Uses |
|---|---|---|---|
| 1 | Add departure | `op_add_departure` | `list_find`, `departure_create`, `list_insert` |
| 2 | Delete departure | `op_delete_departure` | `list_delete` |
| 3 | Modify time | `op_modify_time` | `list_find`, `read_time` |
| 4 | Search by destination | `op_search_destination` | traversal, `departure_print` |
| 5 | Reserve seat | `op_reserve_seat` | `list_find` |
| 6 | Cancel reservation | `op_cancel_reservation` | `list_find` |
| 7 | Display all | `op_display_all` | `departure_print_header`, `departure_print` |
| 8 | Display by time | `op_display_by_time` | `list_sort_by_time`, `time_compare` |
| 9 | Statistics | `op_display_statistics` | traversal, `departure_is_full` |
| 10 | Exit | `main` | `list_free` |

## Suggested order of implementation

1. `departure.c` and `input.c` — no dependencies, can start immediately.
2. `list.c` — needs `departure_create` and `time_compare`.
3. `menu.c` — then the program becomes usable.
4. `station.c` — features 1 and 7 first (so you can add and see data), then the rest.

## Suggested team split

- **Member A:** `departure.c` + `list.c` (the core data structure)
- **Member B:** `input.c` + `menu.c` + features 7, 8, 9
- **Member C:** features 1–6 in `station.c`

The `.h` files are the contract between members: agree on them first and
don't change a prototype without telling the team.

## Build

```
make          # build ./bus_station
./bus_station
make clean    # delete .o files and the program
```

Check for memory leaks once the list works: `valgrind ./bus_station`

## Git workflow

- One branch per module: `git switch -c list-module`
- Commit often, push your branch, open a pull request into `main`.
- Before starting work each day: `git switch main && git pull`.
=======
# Bus-station-management


INCLUDE:
=======
-each related functions are grouped together in a .h format


src:
===
-contains the MAIN program
-each .h file has its own .c equivalent


build:
=====
-the junc that the compiler makes
-don't worry about it lmao


Makefile:
========
-compiles your project with a single command
- unpaid manager


NOTICE: make sure to comment and to describe your changes in the PUSH comment!
~~~~~~
>>>>>>> 989b4458af4f9712261636b58511c73b89b14b3e
