# Todo List Web Application

A web-based todo list built in C++23 with the [Wt (Witty)](https://www.webtoolkit.eu/wt/) web toolkit. Users can add, view, and delete todo items, and the list is saved to disk so it is still there the next time the application starts.

Built as the CS 455 (Software Engineering) Assignment 6 mini-project by a team of three.

## Features

- **Add** a todo item with a description, a priority (None, Low, Medium, High), and a done flag.
- **View** every item in the order it was entered, showing its priority and status (Complete / Incomplete).
- **Delete** by description: search shows every exact or partial match, and "Delete Matching Records" removes all of them.
- **Input validation:** a description must be 2-64 characters and cannot be only whitespace; priority must be one of the four allowed values.
- **Duplicate prevention:** an item whose description, priority, and done flag all match an existing item is rejected.
- **Persistence:** records are saved to `RecordDataFile.txt` whenever the list changes and when the application exits, then reloaded on startup.
- **Navigation:** Home, Add, View, and Delete are always visible, and each action has its own screen.

## Design

The code separates the data model from the user interface.

| Layer | Files | Responsibility |
|-------|-------|----------------|
| Model | `src/model/Record.*`, `src/model/RecordList.*` | A single todo item, and the list of items (stored in a `std::vector`) with validation, duplicate checking, searching, deleting, and file save/load |
| View | `src/view/AddScreen.*`, `ViewScreen.*`, `DeleteScreen.*`, `StatusView.*` | One Wt widget per screen, plus a status message widget |
| Application | `src/appForm.*`, `src/main.cpp` | The `TodoList` Wt application: header, navigation, footer, and routing between screens using internal paths (`/home`, `/add`, `/view`, `/delete`) |

UML diagrams (use case, class, and activity) and the assignment write-up are in `docs/`.

## Project Structure

```
src/
  main.cpp          Application entry point
  appForm.*         Main Wt application and screen routing
  Makefile          Build file (OpenBSD make)
  model/            Record and RecordList
  view/             Add, View, Delete, and Status screens
tests/
  unit_tests/       GoogleTest unit tests for Record and RecordList
  integration_tests/  GoogleTest integration tests for the model
docs/               Assignment description and UML diagrams
.clang-format       Shared code style
```

## Requirements

- A C++23 compiler
- [Wt](https://www.webtoolkit.eu/wt/) (`wt` and `wthttp`), installed under `/usr/local`
- [GoogleTest](https://github.com/google/googletest) (for the tests only)
- OpenBSD `make` (the Makefiles use its syntax)

## Build and Run

From the `src` directory:

```
make          # first run creates the obj/ folder and stops; run make again to build
make start    # builds if needed and starts the server on port 8082
make stop     # stops the server
make clean    # removes build files and the saved RecordDataFile.txt
```

Then open `http://localhost:8082` in a browser.

## Tests

The model is tested with GoogleTest. Each test folder has its own Makefile and must be built inside the git repository:

```
cd tests/unit_tests/Record && make && ./record_test
cd tests/unit_tests/RecordList && make && ./record_list_test
cd tests/integration_tests/test1 && make && ./itest
cd tests/integration_tests/test2 && make && ./itest
```

The tests cover construction, adding and validating records, rejecting short, long, whitespace-only, and duplicate descriptions, searching by description, priority, and done status, deleting by exact and partial match, preserving insertion order, and saving and loading records, including a missing file.

## Code Style

Source files are formatted with the settings in `.clang-format`. The application compiles with `-Wall` under C++23.

## Team

Betsy Wilson, Kadie Comi, and Takumi Magoshi.
