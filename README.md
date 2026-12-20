# AI Flashcard Generator

A mini project that turns raw study notes into flashcards automatically and schedules them for revision using the SM-2 spaced repetition algorithm. The core program is written in **C++17** using only the standard library, with a **web prototype** (HTML, CSS, JavaScript) of the same algorithm.

## Features

- Sentence scoring with keyword frequency (a simple, explainable NLP method)
- Automatic **definition cards** ("What is X?") and **fill-in-the-blank cards**
- Difficulty grading: Easy, Medium, Hard
- **SM-2 spaced repetition** study mode with a session score
- Save and load decks, and export to CSV (Anki / Quizlet compatible)
- Works fully offline, with no external libraries

## Project structure

```
AI-Flashcard-Generator/
├── src/AI_Flashcard_Generator.cpp   # C++ console application
├── prototype/index.html             # Web prototype (open in a browser)
├── docs/AI_Flashcard_Generator_Report.pdf
├── screenshots/                     # Output and result screens
└── sample_notes.txt                 # Sample input for option 2
```

## Run the C++ program

Requires a C++ compiler such as g++ (C++11 or newer).

```bash
g++ -std=c++17 src/AI_Flashcard_Generator.cpp -o flashcard
./flashcard          # on Windows: .\flashcard
```

Menu: `1` generate from pasted text (finish with a line containing only `END`), `2` generate from a file (try `sample_notes.txt`), `3` view deck, `4` study, `5` next day, `6` save, `7` load, `8` export CSV, `0` exit.

## Run the web prototype

Open `prototype/index.html` in any browser. No installation or internet is needed.

## Screenshots

**Console output (C++)**

![Console output](screenshots/output_console.png)

**Web prototype (result)**

![Prototype](screenshots/result_prototype.png)

## How it works

1. Split the notes into sentences and count the frequency of meaningful words.
2. Score each sentence (sum of keyword frequencies divided by the square root of its length) and rank them.
3. Create a definition card if the sentence matches "is / are / refers to / means"; otherwise hide the strongest keyword to make a fill-in-the-blank card.
4. Grade difficulty from sentence length.
5. Schedule reviews with SM-2: the user rates recall from 0 to 5 and the interval grows for well-remembered cards.

## Future enhancements

TF-IDF or a language model for better questions, a graphical interface, PDF and image input, multiple-choice cards, multi-language support and progress analytics.

## Author

[Your Name] · Kalinga Karnataka Institute of Technology · Mini Project
