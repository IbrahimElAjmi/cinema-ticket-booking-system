# Cinema Ticket Booking System

A command-line cinema management application written in C. It allows administrators to manage films (add, modify, delete), customers to reserve seats, and generates sales reports.

## Overview

This project is a console-based cinema ticket booking system developed in C. It provides a menu-driven interface for managing a small cinema's film catalogue, handling seat reservations, and tracking sales revenue. All data is held in memory for the duration of the program execution.

## Problem Statement

The project was created to demonstrate a simple, self-contained cinema management system in C without external dependencies. It handles the core operations of a cinema ticketing workflow: film management, seat reservation, and sales reporting.

## Features

- **Film management**: Add new films, modify existing film details, and delete films from the catalogue.
- **Seat reservation**: Reserve seats for a specific film by client name; the total cost is computed automatically.
- **Film listing**: Display all films currently in the catalogue with their details.
- **Sales report**: Generate a per-film and overall sales report in Moroccan Dirham (MAD).

## Technologies & Tools

| Category | Technology |
| --- | --- |
| Language | C (ANSI C / C89 style) |
| Compiler | GCC |
| Standard library | `stdio.h`, `string.h` |
| Platform | Linux / Windows (compiled binaries included for both) |

## Architecture / Project Structure

```
projet_final/
├── main.c        # Program entry point and main menu loop
├── bib.h         # Header with data structures, global state, and all function implementations
├── test1.c       # Earlier standalone version of the same application (all logic in main())
├── main          # Compiled Linux executable (build artifact)
├── main.exe      # Compiled Windows executable (build artifact)
├── bib.exe       # GCC precompiled header (build artifact)
├── README.md
└── .gitignore
```

### Data Models

**`film`** — represents a movie in the catalogue:
- `numero_de_filme` — film number (string)
- `titre` — title (string)
- `genre` — genre (string)
- `duree` — duration in minutes (int)
- `prix_du_billet` — ticket price (float)
- `nombre_total_de_places` — total seats (int)

**`Reservation`** — represents a booking:
- `numero_film` — film number being reserved (string)
- `nom_du_client` — client name (string)
- `nombre_de_places_reservees` — number of seats reserved (int)
- `montant_total` — total amount paid (float)

### Modules

| File | Role |
| --- | --- |
| `main.c` | Entry point. Runs the main menu loop and dispatches to the appropriate feature. |
| `bib.h` | Defines both data structures and all business logic (film CRUD, reservations, reports, menus). Contains global state arrays `F[100]` and `R[100]`. |
| `test1.c` | Standalone earlier version; self-contained with all logic inside `main()`. |

### Menu Flow

```mermaid
graph TD
    A[Main Menu] --> B[Gérer les films]
    A --> C[Réserver des places]
    A --> D[Afficher les films]
    A --> E[Rapport des ventes]
    A --> F[Quitter]
    B --> B1[Ajouter un film]
    B --> B2[Modifier un film]
    B --> B3[Supprimer un film]
```

## Installation & Setup

No installation is required beyond a C compiler.

### Compile from source

```bash
gcc -o cinema main.c
```

This compiles `main.c` (which includes `bib.h`) into a single executable named `cinema`.

### Run

```bash
./cinema
```

## Configuration

There is no configuration file. All settings are hardcoded:
- Maximum films: 100
- Maximum reservations: 100
- Currency: Moroccan Dirham (MAD)
- UI language: French (with ANSI color codes)

## Usage

On startup, the program displays the main menu:

```
╔═════════════════════════════════════════════════╗
║          MENU PRINCIPAL                         ║
║                                                 ║
║ 1. Gérer les films                              ║
║ 2. Réserver des places                          ║
║ 3. Afficher les films à l'affiche               ║
║ 4. Générer un rapport des ventes                ║
║ 5. Quitter                                      ║
╚═════════════════════════════════════════════════╝
Entrez votre choix :
```

1. **Gérer les films** — sub-menu to add, modify, or delete films.
2. **Réserver des places** — enter a film number, client name, and number of seats. The total amount is computed and shown.
3. **Afficher les films à l'affiche** — lists all films with their details.
4. **Générer un rapport des ventes** — shows per-film revenue and a grand total.
5. **Quitter** — exits the program.

### Example session

```text
Numero de film : F001
Titre : Inception
Genre : Sci-Fi
Duree (en minutes) : 148
Prix du billet : 12.50
Nombre total de places : 50
>> Films ajoutes avec succes !!!!!
```

## Testing

No automated test suite is included in this project. `test1.c` is an earlier standalone implementation of the same logic and can be compiled and run independently as a reference:

```bash
gcc -o test1 test1.c
./test1
```

## Known Issues

The following issues exist in the original implementation and are preserved as-is:

1. **`bib.h` contains function implementations** in addition to declarations. This is non-standard C practice but works when included in a single translation unit.
2. **Global variables are defined in `bib.h`** (`nbrfilms`, `nbrrese`, `F[100]`, `R[100]`, etc.), which would cause multiple-definition linker errors if the header were included in more than one `.c` file.
3. **`displayFilms()` seat count**: `bib.h:210` reads `R[i].nombre_de_places_reservees` using the film index `i` as the reservation index, which does not correctly compute reserved seats per film.
4. **`goto` statements** are used in `addFilm()` and `addReservation()` for input validation flow control.
5. **`test1.c` contains mojibake characters** (e.g., `�`) in place of accented French characters due to encoding issues.
6. No input validation for numeric ranges (e.g., negative seat counts are accepted).

## Future Improvements

- Persist data to a file instead of in-memory storage.
- Split `bib.h` into a proper header (`bib.h`) and implementation (`bib.c`).
- Move global state out of the header file.
- Fix the seat-count calculation in `displayFilms()`.
- Add input validation and error handling.
- Remove `goto` statements in favor of structured loops.
- Fix encoding in `test1.c`.

## Author

Developed as a university project. Original author information is not available in the source code.