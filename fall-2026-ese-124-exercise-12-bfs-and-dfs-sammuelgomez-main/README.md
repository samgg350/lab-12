# ESE 124 – Exercise 12: BFS & DFS Interview Prep

**Recursion · array queues & stacks · grids · adjacency matrices · parent arrays · DFS colors**

Lecture 13 explored ONE maze with a queue (BFS) and a stack (DFS). Exercise 12 takes the next step: the
five questions are C versions of **graph problems that show up again and again in internship interviews**.
You will search grids, directed graphs and a graph you never even store.

**Rule for the whole exercise: arrays only - NO linked lists.** Queues and stacks are `int` arrays with
`head` / `tail` / `top`; graphs are 2D arrays (adjacency matrices). The autograder checks this.

The questions go from **easier (Q1)** to **hardest (Q5)**. **Every program reads its data from a file.**

📄 **Instructions: [`Exercise12_BFS_DFS.pdf`](Exercise12_BFS_DFS.pdf)** - one page per question, with the steps, the input file and the expected output.

## Start here: `expected_output.txt`

Every question folder has an **`expected_output.txt`**: the exact lines your program should print for the
data file in that folder. The same lines are copied into the comment at the top of each `main.c`, together
with the full rules of the question.

```
cd q1_islands
make run                 (Windows: mingw32-make run)
```
Compare what you see with `expected_output.txt`. When they match, run the autograder.

## The five questions

| Q | Folder / program | Data | Search | Interview twin | `.h` | `Makefile` | Points |
|---|---|---|---|---|---|---|---:|
| Q1 | `q1_islands` / `islands` | grid.txt | recursive DFS on a grid | Number of Islands, Max Area of Island | given | given | 15 |
| Q2 | `q2_oranges` / `oranges` | crate.txt | multi-source BFS on a grid | Rotting Oranges | given | given | 15 |
| Q3 | `q3_courses` / `schedule` | courses.txt | DFS with WHITE/GRAY/BLACK | Course Schedule I & II, Parallel Courses | given | **you write** | 20 |
| Q4 | `q4_brobank` / `network` | transfers.txt | BFS + parent[] path | Shortest path in an unweighted graph | **you add prototypes** | **you write** | 20 |
| Q5 | `q5_ladder` / `ladder` | words.txt, puzzles.txt | BFS on an implicit graph | Word Ladder | **you add prototypes** | **you write** | 25 |
| | `reflection.txt` | | | | | | 5 |
| | | | | | | **Total** | **100** |

In every question you write the function bodies in the `.c` file and finish `main.c`. The starter code
compiles as-is, so you can build and test one function at a time. Use `q1_islands/Makefile` as your pattern.

### What makes each one harder than the lecture

- **Q1** – the fill must be **recursive** (`dfs_fill` calls itself) and returns the island size.
- **Q2** – BFS starts from **every** rotten orange at once and counts **minutes** (BFS levels).
- **Q3** – a course reached twice is **not** a cycle; only a course that is still **GRAY** is. Any valid order passes.
- **Q4** – rebuild the path from `parent[]`; ties go to the account that appeared **first** in the file.
- **Q5** – you never build the graph: two words are neighbors when they differ in exactly one letter.

### Be ready to say it in an interview

| Q | Time | Extra memory |
|---|---|---|
| Q1, Q2 | O(R·C) – every cell is visited once | O(R·C) for the recursion / queue |
| Q3 | O(V²) with an adjacency matrix (O(V+E) with lists) | O(V) colors |
| Q4 | O(V²) per PATH with a matrix | O(V) queue + parent |
| Q5 | O(N²·L) – N words of length L | O(N) queue + parent |

---

## 1. Quick start

1. Open the folder in **VS Code** (*File > Open Folder*), then *Terminal > New Terminal*.
2. Check your tools: `gcc --version`, `make --version` (or `mingw32-make --version`), `py --version` (Mac: `python3 --version`).
3. Build and run one question:
   ```
   cd q1_islands
   make
   make run
   cd ..
   ```
4. Run the autograder:
   - Windows: double-click **`run_tests.bat`** or type `py tests\run_all_tests.py`
   - Mac/Linux: `python3 tests/run_all_tests.py` or `make test`

**No `make` on your PC?** The autograder still compiles every `.c` file in each folder, so you can test your
output. Your Makefiles are checked on GitHub.

## 2. Run one question or one test

```
py tests\run_all_tests.py q3            all Q3 tests
py tests\run_all_tests.py q3_cycle      one test, always shows full details
py tests\run_all_tests.py q4_organize   check your Makefile + network.h for Q4
py tests\run_all_tests.py -v            everything, with details for PASS too
py tests\run_all_tests.py --list        every test and its points
```

## 3. How to read a FAIL

```
 FAIL   0/5  Q3 cycles (GRAY), self-loop, diamond is no cycle   [q3_cycle]
      INPUT FILE courses.txt:            <- the file your program was given
      EXPECTED:  [FAIL] CYCLE=NO   <- you printed CYCLE=YES
      YOUR PROGRAM PRINTED:              <- what your program actually printed
      HINT: Only an edge to a GRAY course is a cycle ...
      Debug it yourself: open tests/debug/q3_cycle/HOW_TO_RUN.txt
```
The checks are forgiving: UPPER/lower case and extra spaces do not matter, and extra lines you print (debug
`printf`s) are ignored. Every failed test leaves a folder in `tests/debug/` with the exact input file, your
program, and `expected.txt`, so you can run it by hand.

## 4. Test cases at a glance

| Test | What it gives your program |
|---|---|
| `q1_second` | islands touching only at a corner, a snake, `\r\n` line ends, all water, a 20x20 all-land map |
| `q1_rules` | `dfs_fill` must call itself; missing file; rows too short/long, a '2', missing rows, 21 rows |
| `q2_second` | two rotten oranges spreading together, a wall of empty cells, no fresh (TIME=0), no rotten (TIME=-1) |
| `q3_cycle` | a cycle in the LAST courses, `PRE Z Z`, a diamond that is NOT a cycle |
| `q3_second` | `\r\n`, empty lines, repeated PRE, unknown courses, a 5-semester chain, no PRE lines at all |
| `q4_second` | ties, cycles in the money graph, self-sends, lower-case commands, unknown names, the 31st account |
| `q5_second` | bat/bats (different lengths), ties, NONE, NOT IN DICTIONARY, start == goal, a 3-word line |
| `q5_big` | a dictionary with exactly 300 words |

## 5. Submit

Fill in `reflection.txt`, then commit and push. GitHub runs the same tests (Actions tab).
