# Electronic Address Book

An address book in **C++** with two separate agendas — one for personal contacts, one for
business contacts — built as group coursework. The interesting part is that it is
**templated**: the agenda and the contact types are generic, so the same code serves both
kinds of contact.

## What it does

- Two agendas, selected at start: personal and business
- **Add** a contact (name, phone, email, plus address or company depending on the agenda)
- **Remove** a contact
- **Look up** a contact by name
- **List** all contacts, sorted
- Input is validated as it is typed

## Generic design

The container is a template, so the same `Agenda` type holds either contact kind:

```cpp
template <typename T, int MAX>
class Agenda { ... };

class ContatoPessoal : public Contato { ... };
class ContatoComercial : public Contato { ... };
```

Each operation exists in two overloads — one taking `Agenda<ContatoPessoal, MAX>`, one
taking `Agenda<ContatoComercial, MAX>` — because the fields differ between the two kinds.
A common `Contato` base lets the shared parts (name, phone, email, lookup) be written
once.

The capacity is a template parameter (`MAX`), so the agenda size is fixed at compile time
rather than by a global constant.

## How to build and run

Needs a C++ compiler and **Windows**, because the interface uses `windows.h` for
console control.

```bash
g++ -std=c++17 agenda_eletronica.cpp -o agenda
agenda
```

On Linux or macOS, replace the `windows.h` calls with ANSI escapes; the data structures
are portable.

## Structure

```
agenda_eletronica_univali/
├── agenda_eletronica.cpp   menus, both agendas, CRUD operations
└── my_lib.h                Agenda template and contact classes
```

## Design decisions

**Templates instead of duplication.** Without the template there would be two nearly
identical agenda classes, one per contact type, and a fix would have to be made twice.
With it there is one container and the type is a parameter.

**Overloads instead of runtime checks.** The program chooses the function overload at
compile time based on the agenda type, so there is no `if (type == PERSONAL)` inside the
operations.

**Fixed capacity.** `MAX` is a template parameter, which keeps everything on the stack
and avoids allocation, at the cost of a ceiling chosen in advance.

## What I would do differently

- **Use `std::vector` or `std::list`** instead of a fixed-capacity array, so the agenda
  grows as needed.
- **Drop `windows.h`** so the program runs on any platform.
- **Replace the parallel overloads with a single template function** that operates on the
  base `Contato` interface, removing the duplication the overloads still carry.
- **Persist the contacts** to a file — today they live only while the program runs.

---

**Author:** Mariah Bork · Computer Science, Univali

*Group assignment.*
