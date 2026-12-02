# CardioTree

A console application in C++ for managing patients with cardiovascular diseases. The diseases are organised as a tree, and you move around it with shell-style commands (`CD`, `DIR`, `TREE`), a bit like navigating directories.

I wrote this as a final project for an Object-Oriented Programming course. The main goal was to practice multi-level inheritance, abstract classes and polymorphism on a realistic domain.

## How it works

Each disease is a class, and the classes form a hierarchy. Patients are stored only in the leaf nodes, and each leaf keeps some extra data specific to its disease.

```
ChorobaUkladuKrazenia (abstract)
|-- WadySerca (heart defects)
|   |-- WadyWrodzone         congenital: detected prenatally, genetic background
|   +-- WadyNabyte           acquired: main risk factor, valve involvement
|-- Arytmie (arrhythmias)
|   |-- ArytmieNadkomorowe   supraventricular: cardioversion needed, origin
|   +-- ArytmieKomorowe      ventricular: life-threatening, duration (s)
+-- ChorobyNaczyn (vascular diseases)
    |-- ChorobyTetnic        arterial: stenosis (%), artery location
    +-- ChorobyZylne         venous: embolism risk, affected limb
```

A patient (`Pacjent`) has a first name, last name, PESEL, admission date and attending doctor. A medical record number in the form `HCH/2026/N` is generated automatically from a static counter.

Class and field names are in Polish, since this was a Polish university assignment.

## Commands

| Command | Description |
|---|---|
| `TREE` | print the disease hierarchy with patient counts |
| `CD [node]` | move to a node, e.g. `CD ArytmieKomorowe` |
| `DIR` | list patients in the current node and everything below it |
| `MO` | add a patient (leaf nodes only) |
| `DO [surname]` | delete a patient (leaf nodes only) |
| `MDO [surname]` | change doctor and admission date (leaf nodes only) |
| `SHOW [surname]` | show full patient details (leaf nodes only) |
| `SAVE` | write the database to `baza_pacjentow.txt` |
| `READ` | load the database from `baza_pacjentow.txt` |
| `HELP` | list commands |
| `EXIT` | quit |

Example session:

```
[ChorobaUkladuKrazenia] > CD ArytmieKomorowe
>> ArytmieKomorowe [LISC]
[ArytmieKomorowe] > MO
Imie: Jan
Nazwisko: Kowalski
PESEL: 12345678901
Data (RRRR-MM-DD): 2026-01-15
Lekarz: Nowak
Zagrazajaca zyciu (T/N): T
Czas trwania (sek): 45
>> Dodano: Jan Kowalski
[ArytmieKomorowe] > SHOW Kowalski
```

## OOP concepts used

- Multi-level inheritance, for example `ChorobaUkladuKrazenia` -> `WadySerca` -> `WadyWrodzone`
- Abstract base class with a pure virtual method (`getTyp()`)
- Polymorphism through virtual methods and `override` (`toString`, `display`, `zapisDoPlikuStream`)
- Encapsulation with `private` / `protected` / `public` members, getters and setters
- Virtual destructors, so objects are cleaned up correctly through the hierarchy
- Static member (`licznikPacjentow`) used for record numbers
- Composition: the `System` class owns one object per leaf disease
- Manual memory management: patients are allocated with `new` and released in the leaf destructors
- STL: `vector`, `find_if` with a lambda, `stringstream`, file streams

## Building and running

Any compiler with C++11 support will do.

```bash
g++ -std=c++11 main.cpp -o cardiotree
./cardiotree
```

## Data file format

Data is saved as plain text, one block per leaf node:

```
LISC:WadyWrodzone
Jan;Kowalski;12345678901;2026-01-15;Nowak
KONIEC
LISC:WadyNabyte
KONIEC
```

## Known limitations

- The leaf classes share a lot of copy-pasted patient-handling code. A common template or base class would clean this up.
- `SAVE` stores only the basic patient fields, not the disease-specific ones.
- Calling `READ` more than once adds the patients again, because the lists are not cleared first.
- There is no validation of PESEL numbers or dates.
- Raw pointers are used on purpose to practice manual memory management. In real code I would use `std::unique_ptr`.

## Author

Maksymilian Kruczynski, Poznan University of Technology
