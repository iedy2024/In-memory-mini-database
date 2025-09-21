# PCLP Homework 3 — Secretariat (in‑memory mini database in C)

This project implements a small in‑memory database for managing:
- table `studenti` (id, nume, an_studiu, statut, medie_generala)
- table `materii` (id, nume, nume_titular)
- table `inrolari` (id_student, id_materie, note[3])

The program loads the initial database from a file, then reads and executes a number of SQL‑like commands from stdin: `SELECT`, `UPDATE`, `DELETE`, with `WHERE` and optional `AND` clauses.

## Project structure

- `src/task1.c`, `src/task1.h` — reading the database from file, allocations/reallocations, add student, free resources
- `src/task2.c`, `src/task2.h` — command processing for SELECT/UPDATE/DELETE (parsing and execution)
- `src/task3.c`, `src/task3.h` — skeleton for encryption (not implemented yet)
- `Makefile` — build/clean targets
- `include/structuri.h` — provided by the checker infrastructure (not in this repo but included at build time)

## Build

Commands:

```sh
make build    # builds the ./tema3 binary
make clean    # removes binaries
```

Note: the Makefile links with `-lm` (for `roundf`) and adds the `include/` header path.

## Run

Run the program with the path to the input database file as the first argument. Then provide on stdin an integer N (number of commands), followed by exactly N command lines (each must end with `;`).

```sh
./tema3 path/to/input.txt
# N
# <command 1>;
# <command 2>;
# ...
# <command N>;
```

Example using a here‑doc (zsh/bash):

```sh
./tema3 data/input.txt << 'EOF'
3
SELECT * FROM studenti;
UPDATE inrolari SET note 9.50 8.75 10.00 WHERE id_student = 101 AND id_materie = 7;
DELETE FROM inrolari WHERE id_student = 101 AND id_materie = 7;
EOF
```

## Supported command language

General syntax (tokens are space‑separated; every command ends with `;`):

- SELECT
  - `SELECT * FROM <table>;`
  - `SELECT <field1>, <field2>, ... FROM <table>;`
  - `SELECT ... FROM <table> WHERE <field> <op> <value> [AND <field2> <op2> <value2>];`

- UPDATE
  - `UPDATE <table> SET <field> = <value> WHERE <w_field> <op> <w_value> [AND ...];`
  - For `inrolari.note`: `UPDATE inrolari SET note <n1> <n2> <n3> WHERE id_student = X AND id_materie = Y;`
  - For string fields (`nume`, `nume_titular`) wrap the value in double quotes: "..."
    - Example: `UPDATE materii SET nume_titular = "Prof. Ion Popescu" WHERE id = 10;`

- DELETE
  - `DELETE FROM <table> WHERE <field> <op> <value> [AND <field2> <op2> <value2>];`

Tables and fields:
- `studenti`: `id`, `nume`, `an_studiu`, `statut`, `medie_generala`
- `materii`: `id`, `nume`, `nume_titular`
- `inrolari`: `id_student`, `id_materie`, `note`

Supported operators: `=`, `!=`, `<`, `>`, `<=`, `>=`.
- String comparisons (`nume`, `nume_titular`) are lexicographic (`strcmp`).
- `statut` is a single character (e.g., `A`, `R`).
- Float comparisons (`medie_generala`, `note`) are performed at 2‑decimal precision.

Examples:
```sql
SELECT id, nume FROM studenti WHERE an_studiu >= 2 AND statut = A;
SELECT * FROM inrolari WHERE id_student = 123;
UPDATE studenti SET an_studiu = 3 WHERE id = 123;
UPDATE studenti SET nume = "Popescu Maria" WHERE id = 123;
UPDATE inrolari SET note 10 9.50 9.75 WHERE id_student = 123 AND id_materie = 45;
DELETE FROM studenti WHERE medie_generala < 8.50;
DELETE FROM inrolari WHERE id_student = 123 AND id_materie = 45;
```

## Input database file format (example)

Sections are grouped by type; only the first letter is significant in code (`S`, `M`, `I`). Lines inside each section follow fixed formats.

```
[Studenti]
0, Popescu Ana, 2, A
1, Ionescu Mihai, 3, A

[Materii]
7, Algebra, Prof. Vasile Popa
45, Analiza, Prof. Maria Ene

[Inrolari]
0, 7, 9.50 8.75 10.00
0, 45, 8.00 9.00 9.50
1, 7, 7.50 8.00 8.25
```

## Implementation notes

- Rounding: averages and grades are rounded to 2 decimals with `roundf` (`GET_ZECIMALS = 100`).
- Average recomputation:
  - Performed after `UPDATE inrolari SET note ...` for the affected student.
  - Performed after `DELETE FROM inrolari ...` when the condition includes `id_materie` (also in `AND` variants).
- Dynamic arrays are compacted and reallocated after deletions to maintain contiguous storage.
- Every command must end with `;`. The parser trims this from the last token.

## Limitations

- The parser is whitespace/token based and intentionally simple.
- In `WHERE` string comparisons, only single‑token values are supported (no quoted strings) — e.g., names with spaces are not supported in `SELECT ... WHERE nume = ...`.
- Quoted strings are supported for `UPDATE` string assignment values only (e.g., `nume = "..."`).
- Constants for buffer sizes/memory are defined in code and can be adjusted if needed.

## Resource cleanup

At program end, allocated memory is freed in `elibereaza_secretariat` (names for `materii`, dynamic arrays, and the main structure).
