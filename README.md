# Korean Word Trainer (한국어 단어 트레이너)

A simple console program in C for practicing Korean vocabulary with quizzes.

> Computer Programming (컴퓨터프로그래밍) — Final Mini Project, 2026 Fall semester

## 1. Project Type and Team

**Team project (2 members)**

| Name | Student ID | Responsibilities |
|------|-----------|------------------|
| `<Student A name>` | `<ID>` | Word dictionary (arrays), `show_words()`, `quiz_choice()` |
| `<Student B name>` | `<ID>` | `main()` and menu, `print_menu()`, `read_number()`, `show_stats()` |

## 2. Purpose

When learning a new language it is easy to forget words. This program stores
10 Korean words with their pronunciation (romanization) and translation, tests
the user in a quiz, and shows which words the user got wrong,
so they know what to repeat.

## 3. Main Features

1. **Show all words** – table with Korean word, pronunciation and translation.
2. **Multiple-choice quiz** – a Korean word and 3 translations to choose from (5 random questions).
3. **Statistics** – number of correct answers, mistakes, accuracy, and the list of words that need repetition.
4. **Menu** – the program repeats until the user chooses "Exit".

## 4. C Syntax Used

| Topic | Where it is used |
|-------|------------------|
| Variables and data types | `int`, `char`, counters such as `score`, `totalCorrect` |
| Operators | `%` (random numbers), `*` and `/` (percentage), `==`, `&&` |
| Input / output | `printf()`, `scanf()` |
| `if / else` | checking answers, checking input |
| `switch` | menu selection in `main()` |
| `for`, `while`, `do-while` | quizzes, tables, main menu loop, input check |
| Arrays and strings | `korean[][]`, `roman[][]`, `meaning[][]`, `wrongCount[]`, `options[3]` |
| User-defined functions | 5 functions (minimum required: 2) |
| Random numbers | `rand()`, `srand(time(NULL))` |

## 5. How to Run

### Visual Studio (Windows)
1. Create a new **Empty Project** and add `src/main.c` to *Source Files*.
2. Enable UTF-8 so Korean and Russian text is displayed correctly:
   *Project → Properties → C/C++ → Command Line → Additional Options* → add `/utf-8`.
3. Press **Ctrl + F5** to build and run.

### GCC (Linux / macOS / MinGW)
```bash
gcc -o trainer src/main.c
./trainer
```

> If the characters look broken in the Windows console, use *Windows Terminal*
> or change the console font to one that supports Hangul (for example "NSimSun" or "D2Coding").

## 6. Screenshots

| Menu | Quiz |
|------|------|
| ![menu](screenshots/screen1.png) | ![quiz](screenshots/screen2.png) |

*(Add your own screenshots to the `screenshots/` folder.)*

## 7. Project Structure

```
C-Programming-Project/
├── README.md
├── src/
│   └── main.c
├── docs/
│   ├── project_plan.pdf
│   └── presentation.pdf
└── screenshots/
    ├── screen1.png
    └── screen2.png
```

## 8. Use of Generative AI

- **Claude (Anthropic)** – suggested the project idea, designed the program
  structure and menu, generated the C code with comments, and helped write
  this README and the presentation outline.
- We compiled and tested the program ourselves and studied the code so that
  each team member can explain the functions they are responsible for.

## 9. Difficulties and Solutions

| Problem | Solution |
|---------|----------|
| Korean and Russian letters appeared as strange symbols in the console | Added `SetConsoleOutputCP(CP_UTF8)` and the `/utf-8` compiler option |
| The program got stuck when the user typed letters instead of a number | Wrote `read_number()`, which checks the result of `scanf()` and asks again |
| The same translation could appear twice in one question | Used a `do-while` loop that picks a new random word until it is different |

## 10. Ideas for Improvement

- Save the progress to a file
- Add new words from the keyboard
- More words and categories (food, school, travel)

## 11. Reflection

`<Student A: write 2–3 sentences about what you learned.>`

`<Student B: write 2–3 sentences about what you learned.>`
