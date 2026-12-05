#!/usr/bin/env python3
"""
ESE 124 - lab autograder (friendly "easy pass" version)

  python3 tests/run_all_tests.py             -> run everything, show your score
  python3 tests/run_all_tests.py q2          -> run only the Q2 tests
  python3 tests/run_all_tests.py q6_memory   -> run one test (used by GitHub Actions)
  python3 tests/run_all_tests.py --list      -> list every test and its points

Exercise 12 = BFS / DFS with ARRAYS only (no linked lists).
The checks are forgiving: UPPER/lower case and extra spaces do not matter,
and extra lines you print (debug messages) are ignored.
Only the lines listed in the handout / expected_output.txt are checked.
"""
import os, re, subprocess, sys, tempfile, shutil

LAB = "Exercise 12"          # <- LAB-SPECIFIC: shown in the report header

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BUILD = os.path.join(ROOT, "tests", ".build")
DEBUG = os.path.join(ROOT, "tests", "debug")
REPORT = os.path.join(ROOT, "tests", "last_report.txt")
WINDOWS = os.name == "nt"
LINUX = sys.platform.startswith("linux")
EXE = ".exe" if WINDOWS else ""
PY = "py" if WINDOWS else "python3"

def find_compiler():
    if os.environ.get("CC"):
        return os.environ["CC"]
    for cc in ("gcc", "clang", "cc"):
        if shutil.which(cc):
            return cc
    return None

CC = find_compiler()
CFLAGS = ["-Wall", "-Wextra", "-std=c11"]
SANFLAGS = ["-fsanitize=address,undefined", "-fno-omit-frame-pointer", "-g"]
TIMEOUT = 5

# ============================================================================
# LAB-SPECIFIC (1/4): test data. Given data = the starter's .txt files; add a
# SECOND, different input per question so hard-coded answers fail.
# ============================================================================
def given(path):
    """The given data file of the KEY (copied here so editing it never breaks the tests)."""
    return GIVEN[path]

GIVEN = {
"q1": "6 8\n11000110\n11010011\n00110000\n00000111\n10000101\n11011101\n",
"q2": "5 7\n2110011\n1101002\n0111011\n0000010\n1100112\n",
"q3": "8\nESE124\nESE123\nAMS151\nAMS161\nESE224\nESE271\nESE345\nPHY131\n"
      "PRE ESE123 ESE124\nPRE AMS151 AMS161\nPRE ESE124 ESE224\nPRE AMS161 ESE271\nPRE PHY131 ESE271\n"
      "PRE ESE224 ESE345\nPRE ESE271 ESE345\nPRE ESE124 ESE345\nPRE CSE214 ESE345\n",
"q4": "SEND Alice Bro\nSEND Alice Chen\nSEND Bro Dana\nSEND Chen Dana\nSEND Dana Eli\nPATH Alice Eli\n"
      "SEND Chen Eli\nPATH Alice Eli\nPATH Eli Alice\nREACH Alice\nREACH Eli\nSEND Eli Fay\nSEND Fay Bro\n"
      "PATH Chen Bro\nPATH Alice Zed\nSEND Bro Bro\nREACH Fay\nPATH Dana Dana\n",
"q5w": "cold\ncord\ncard\nward\nwarm\nword\nworm\ncorm\nbold\nbolt\nboat\ncoat\ncost\ncast\ncase\ncave\ngave\n"
       "give\nlive\nlove\ncode\nnode\nnote\nnose\nrose\nlose\nlost\nhost\nmost\nmast\n",
"q5p": "cold warm\ncode rose\ncave love\ncoat cost\ncold cold\nbolt mast\nnote ward\ncold heat\nlost\n",
}

# Q1 second: islands that touch only at a CORNER are separate; a snake island (needs all 4 directions);
# \r\n line ends; all water; one cell; a 20 x 20 all-land map (deep recursion, size 400)
GRID2 = ("5 6\r\n101010\r\n010101\r\n111111\r\n000001\r\n111101\r\n")
GRID_SNAKE = "5 5\n11111\n00001\n11111\n10000\n11111\n"
GRID_WATER = "3 4\n0000\n0000\n0000\n"
GRID_ONE = "1 1\n1\n"
GRID_FULL = "20 20\n" + ("1" * 20 + "\n") * 20
GRIDS_BAD = [("0 5\n", "rows = 0"), ("2 3\n101\n10\n", "a row that is too short"), ("2 3\n1011\n101\n", "a row that is too long"),
             ("2 3\n101\n121\n", "a '2' in the map"), ("3 3\n111\n111\n", "only 2 of 3 rows"),
             ("21 2\n" + "11\n" * 21, "rows = 21 (more than MAX_N)")]

# Q2 second: two rotten oranges at opposite corners (ALL sources start at minute 0),
# no fresh oranges at all, fresh but no rotten, a wall of empty cells, a 1 x 20 row
CRATE2 = "3 6\n211111\n111111\n111112\n"
CRATE_NOFRESH = "2 3\n200\n020\n"
CRATE_NOROT = "2 2\n11\n10\n"
CRATE_WALL = "3 5\n21011\n11011\n11002\n"
CRATE_ROW = "1 20\n2" + "1" * 19 + "\n"
CRATES_BAD = [("2 2\n21\n13\n", "a '3' in the crate"), ("3 2\n21\n11\n", "only 2 of 3 rows"),
              ("0 0\n", "rows = 0")]

# Q3: a cycle hidden in the LAST courses (DFS must start from every white course), a self-loop,
# a diamond (a course reached twice is NOT a cycle: use GRAY, not just visited), duplicate PRE, \r\n
COURSES_CYCLE = "5\nA\nB\nC\nD\nE\nPRE A B\nPRE C D\nPRE D E\nPRE E C\n"
COURSES_SELF = "3\nX\nY\nZ\nPRE X Y\nPRE Z Z\n"
COURSES_DIAMOND = "5\nD\nC\nB\nA\nE\nPRE A B\nPRE A C\nPRE B D\nPRE C D\nPRE D E\nPRE A D\n"
COURSES2 = ("10\r\nMAT1\r\nMAT2\r\nMAT3\r\nMAT4\r\nMAT5\r\nART\r\nMUS\r\nPHY1\r\nPHY2\r\nLAB\r\n"
            "PRE MAT4 MAT5\r\nPRE MAT1 MAT2\r\nPRE MAT3 MAT4\r\nPRE MAT2 MAT3\r\nPRE PHY1 PHY2\r\n"
            "PRE MAT2 PHY2\r\n\r\nPRE PHY2 LAB\r\nPRE MAT1 MAT2\r\nPRE MAT9 LAB\r\nPRE LAB\r\nREQ ART MUS\r\n")
COURSES_NONE = "4\nW\nX\nY\nZ\n"
COURSES_BAD = [("0\n", "n = 0"), ("3\nA\nB\n", "3 courses promised, only 2 given"),
               ("21\n" + "".join(f"C{i}\n" for i in range(21)), "n = 21 (more than MAX_C)")]

# Q4: ties (smaller index = first seen wins), cycles in the money graph, a long chain,
# self-send, unknown names, PATH x x, bad commands, lower-case, the 31st account (network full)
TRANSFERS2 = ("SEND Ana Zoe\nSEND Ana Yan\nSEND Zoe Kim\nSEND Yan Kim\nSEND Kim Ana\nSEND Kim Lee\n"
              "PATH Ana Lee\nPATH Lee Ana\nREACH Kim\nREACH Lee\nSEND Lee Max\nSEND Max Ned\nSEND Ned Ona\n"
              "PATH Yan Ona\nPATH Zoe Yan\nSEND Ana Ana\nsend Ana Lee\nPATH Ana\nREACH Ghost\nPATH Ghost Ana\n"
              "PATH Ona Ona\nHELLO\n\nSEND Ana Ona\r\nPATH Zoe Ona\r\nREACH Ana\n")
TRANSFERS_FULL = ("".join(f"SEND P{i} P{i + 1}\n" for i in range(29)) + "SEND New P0\nSEND P0 P29\n"
                  "PATH P0 P29\nPATH P1 P29\nREACH P0\nREACH P29\n")

# Q5: words of other lengths are never neighbors, ties (file order), a goal you cannot reach,
# start == goal, a missing word, \r\n, an INVALID puzzle line
WORDS2 = ("bat\ncat\ncot\ncog\ndog\ndot\nhot\nhat\nbats\ncats\ncots\ncogs\nlog\nlot\nbit\nbig\nbag\n"
          "bug\nbog\nfig\nfit\nzzz\n")
PUZZLES2 = ("cat dog\r\nbat cogs\r\nbats cogs\nhat log\nzzz cat\nbig big\nbug bat\ncow dog\n\none two three\n"
            "dog cat\nfig dot\n")
WORDS_BIG = None    # built below: MAX_WORDS = 300 words exactly

def build_big():
    import random
    rnd = random.Random(124)
    words, seen = [], set()
    w = list("aaaa")
    while len(words) < 300:
        w[rnd.randrange(4)] = "abcdefgh"[rnd.randrange(8)]
        s = "".join(w)
        if s not in seen:
            seen.add(s)
            words.append(s)
    picks = [(words[0], words[-1]), (words[10], words[250]), (words[299], words[1]), (words[5], words[200])]
    return "\n".join(words) + "\n", "".join(f"{a} {b}\n" for a, b in picks)
WORDS_BIG, PUZZLES_BIG = build_big()
WORDS_301 = WORDS_BIG + "zzzz\n"

# ============================================================================
# LAB-SPECIFIC (2/4): Python reference answers, written independently of the C key.
# ============================================================================
def lines_of(text):
    return [l.rstrip("\r") for l in text.split("\n")]

def nonempty(text):
    return [l for l in lines_of(text) if l != ""]

def parse_map(text, allowed):
    """(rows, cols, list of row strings) or None if invalid."""
    ls = lines_of(text)
    try:
        r, c = (int(x) for x in ls[0].split()[:2])
    except (ValueError, IndexError):
        return None
    if not (1 <= r <= 20 and 1 <= c <= 20) or len(ls) < r + 1:
        return None
    rows = ls[1:r + 1]
    if any(len(row) != c or any(ch not in allowed for ch in row) for row in rows):
        return None
    return r, c, [list(row) for row in rows]

DIRS = [(-1, 0), (0, 1), (1, 0), (0, -1)]

def ref_islands(text):
    m = parse_map(text, "01")
    if m is None:
        return ["Invalid grid"]
    R, C, g = m
    out, sizes = [], []
    for r in range(R):
        for c in range(C):
            if g[r][c] == "1":
                size, todo = 0, [(r, c)]
                g[r][c] = "0"
                while todo:
                    y, x = todo.pop()
                    size += 1
                    for dy, dx in DIRS:
                        ny, nx = y + dy, x + dx
                        if 0 <= ny < R and 0 <= nx < C and g[ny][nx] == "1":
                            g[ny][nx] = "0"
                            todo.append((ny, nx))
                sizes.append(size)
                out.append(f"ISLAND {len(sizes)} AT ({r},{c}) SIZE={size}")
    return out + [f"ISLANDS={len(sizes)}", f"LARGEST={max(sizes, default=0)}"]

def ref_oranges(text):
    m = parse_map(text, "012")
    if m is None:
        return ["Invalid crate"]
    R, C, g = m
    fresh = sum(row.count("1") for row in g)
    rot = [(r, c) for r in range(R) for c in range(C) if g[r][c] == "2"]
    out = [f"FRESH={fresh}", f"ROTTEN={len(rot)}"]
    minute, frontier = 0, rot
    while True:
        nxt = []
        for y, x in frontier:
            for dy, dx in DIRS:
                ny, nx = y + dy, x + dx
                if 0 <= ny < R and 0 <= nx < C and g[ny][nx] == "1":
                    g[ny][nx] = "2"
                    nxt.append((ny, nx))
        if not nxt:
            break
        minute += 1
        out.append(f"MINUTE {minute} ROTTED={len(nxt)}")
        frontier = nxt
    left = sum(row.count("1") for row in g)
    return out + [f"FRESH_LEFT={left}", f"TIME={-1 if left else minute}"]

def ref_courses(text):
    """dict with names, edges (set), counts, cycle, semesters, unknown lines; or None if invalid."""
    ls = lines_of(text)
    try:
        n = int(ls[0].split()[0])
    except (ValueError, IndexError):
        return None
    if not 1 <= n <= 20 or len(ls) < n + 1 or any(not ls[1 + i].split() for i in range(n)):
        return None
    names = [ls[1 + i].split()[0] for i in range(n)]
    edges, accepted, unknown = set(), 0, []
    for l in ls[n + 1:]:
        if l == "":
            continue
        p = l.split()
        if len(p) == 3 and p[0] == "PRE" and p[1] in names and p[2] in names:
            edges.add((p[1], p[2]))
            accepted += 1
        else:
            unknown.append("UNKNOWN " + l)
    # Kahn's algorithm (a different method than the C key's DFS)
    indeg = {x: 0 for x in names}
    for a, b in edges:
        indeg[b] += 1
    level = {x: 1 for x in names}
    ready = [x for x in names if indeg[x] == 0]
    done = 0
    while ready:
        u = ready.pop()
        done += 1
        for a, b in edges:
            if a == u:
                level[b] = max(level[b], level[u] + 1)
                indeg[b] -= 1
                if indeg[b] == 0:
                    ready.append(b)
    cycle = done < n
    return dict(names=names, edges=edges, accepted=accepted, unknown=unknown, cycle=cycle,
                semesters=None if cycle else max(level.values()))

def ref_network(text):
    names, adj, out = [], set(), []
    sends = queries = 0
    def find(x):
        return names.index(x) if x in names else -1
    def get(x):
        if x in names:
            return names.index(x)
        if len(names) == 30:
            return -1
        names.append(x)
        return len(names) - 1
    def nbrs(u):
        return [v for v in range(len(names)) if (u, v) in adj]
    for l in nonempty(text):
        p = l.split()
        if len(p) == 3 and p[0] == "SEND":
            if p[1] == p[2]:
                out.append("INVALID " + l); continue
            u, v = get(p[1]), get(p[2])
            if u < 0 or v < 0:
                out.append("INVALID " + l); continue
            adj.add((u, v)); sends += 1
        elif len(p) == 3 and p[0] == "PATH":
            queries += 1
            u, v = find(p[1]), find(p[2])
            if u < 0 or v < 0:
                out.append(f"PATH {p[1]} {p[2]} UNKNOWN"); continue
            parent, level = {u: None}, [u]
            while level and v not in parent:
                nxt = []
                for x in level:
                    for y in nbrs(x):
                        if y not in parent:
                            parent[y] = x
                            nxt.append(y)
                level = nxt
            if v not in parent:
                out.append(f"PATH {p[1]} {p[2]} NONE"); continue
            path, x = [], v
            while x is not None:
                path.append(names[x]); x = parent[x]
            out.append("PATH " + "->".join(reversed(path)) + f" HOPS={len(path) - 1}")
        elif len(p) == 2 and p[0] == "REACH":
            queries += 1
            u = find(p[1])
            if u < 0:
                out.append(f"REACH {p[1]} UNKNOWN"); continue
            seen, todo = {u}, [u]
            while todo:
                x = todo.pop()
                for y in nbrs(x):
                    if y not in seen:
                        seen.add(y); todo.append(y)
            out.append(f"REACH {p[1]} COUNT={len(seen) - 1}")
        else:
            out.append("INVALID " + l)
    return out + [f"ACCOUNTS={len(names)}", f"SENDS={sends}", f"QUERIES={queries}"]

def ref_ladder(words_text, puzzles_text):
    words = nonempty(words_text)
    if len(words) > 300 or any(len(w) > 11 for w in words):
        return ["Invalid dictionary"]
    def close(a, b):
        return len(a) == len(b) and sum(x != y for x, y in zip(a, b)) == 1
    out, puzzles, solved = [f"WORDS={len(words)}"], 0, 0
    for l in nonempty(puzzles_text):
        p = l.split()
        if len(p) != 2:
            out.append("INVALID " + l); continue
        puzzles += 1
        a, b = p
        if a not in words or b not in words:
            out.append(f"LADDER {a} {b} NOT IN DICTIONARY"); continue
        s, t = words.index(a), words.index(b)
        parent, level = {s: None}, [s]
        while level and t not in parent:
            nxt = []
            for x in level:
                for y in range(len(words)):
                    if y not in parent and close(words[x], words[y]):
                        parent[y] = x; nxt.append(y)
            level = nxt
        if t not in parent:
            out.append(f"LADDER {a} {b} NONE"); continue
        path, x = [], t
        while x is not None:
            path.append(words[x]); x = parent[x]
        out.append("LADDER " + "->".join(reversed(path)) + f" STEPS={len(path) - 1}")
        solved += 1
    return out + [f"PUZZLES={puzzles}", f"SOLVED={solved}"]

# the tricky cases really are tricky (ties are real ties, the second data is different)
assert "ISLAND 3 AT (0,4) SIZE=1" in ref_islands(GRID2)            # corners do not connect
assert ref_islands(GRID_FULL)[-1] == "LARGEST=400"
assert ref_oranges(CRATE2)[-1] == "TIME=3"                          # from ONE source it would be 7
assert ref_oranges(CRATE2.replace("111112", "111111"))[-1] == "TIME=7"
assert ref_oranges(CRATE_NOFRESH)[-1] == "TIME=0" and ref_oranges(CRATE_NOROT)[-1] == "TIME=-1"
assert ref_courses(COURSES_CYCLE)["cycle"] and ref_courses(COURSES_SELF)["cycle"]
assert not ref_courses(COURSES_DIAMOND)["cycle"]
assert "PATH Ana->Zoe->Kim->Lee HOPS=3" in ref_network(TRANSFERS2)  # Ana->Yan->Kim->Lee is a tie
assert ref_ladder(GIVEN["q5w"], "cold warm\n")[1] == "LADDER cold->cord->card->ward->warm STEPS=4"  # tie with word/worm
assert len(nonempty(WORDS_BIG)) == 300

# ============================================================================
# ENGINE - keep as is (only QUESTIONS below is lab-specific)
# ============================================================================
# ----------------------------------------------------------------------------
# Helpers
# ----------------------------------------------------------------------------
class Fail(Exception):
    pass

# What the current test gave the program and what it expected. Printed on FAIL
# (or always with -v) so you can see exactly what was asked.
CTX = {}

def reset_ctx():
    CTX.clear()
    CTX.update(inputs=[], expected=[], output=None, files_out={}, hint="")


# LAB-SPECIFIC (3/4): folder / program / module / functions that must be prototyped
# Each question is a small project: main.c + <module>.h + <module>.c + Makefile
QUESTIONS = {
    "q1": dict(folder="q1_islands", prog="islands",  mod="grid",
               funcs=["load_grid", "dfs_fill", "count_islands"]),
    "q2": dict(folder="q2_oranges", prog="oranges",  mod="crate",
               funcs=["q_init", "q_is_empty", "q_push", "q_pop", "load_crate", "count_cells", "rot_all"]),
    "q3": dict(folder="q3_courses", prog="schedule", mod="graph",
               funcs=["load_courses", "find_course", "dfs_visit", "topo_order", "semesters"]),
    "q4": dict(folder="q4_brobank", prog="network",  mod="network",
               funcs=["net_init", "find_id", "get_id", "add_send", "bfs_path", "reach_count", "print_path"]),
    "q5": dict(folder="q5_ladder",  prog="ladder",   mod="ladder",
               funcs=["load_words", "find_word", "one_letter_apart", "ladder_bfs", "print_ladder"]),
}

_built = {}

def can_sanitize():
    """AddressSanitizer + leak checks run on Linux (that is: on GitHub)."""
    if not LINUX or CC is None:
        return False
    if "san" not in _built:
        tmp = tempfile.mkdtemp(prefix="labsan_")
        try:
            src = os.path.join(tmp, "t.c")
            with open(src, "w") as f:
                f.write("int main(void){return 0;}\n")
            r = subprocess.run([CC, *SANFLAGS, src, "-o", os.path.join(tmp, "t")], capture_output=True)
            _built["san"] = r.returncode == 0
        finally:
            shutil.rmtree(tmp, ignore_errors=True)
    return _built["san"]

def build(q, sanitize=False):
    """Compile every .c file in the question folder (works even if your Makefile is not done yet)."""
    key = (q, sanitize)
    if key in _built:
        return _built[key]
    info = QUESTIONS[q]
    folder = os.path.join(ROOT, info["folder"])
    srcs = sorted(f for f in os.listdir(folder) if f.endswith(".c")) if os.path.isdir(folder) else []
    if not srcs:
        raise Fail(f"No .c files found in {info['folder']}{os.sep}")
    if CC is None:
        raise Fail("No C compiler found (gcc).\n"
                   "Windows: install MinGW-w64 (e.g. from https://winlibs.com or MSYS2) and add its bin\n"
                   "folder to PATH, then open a NEW terminal and type: gcc --version\n"
                   "Mac: run  xcode-select --install   Linux: sudo apt install gcc")
    os.makedirs(BUILD, exist_ok=True)
    exe = os.path.join(BUILD, info["prog"] + ("_memcheck" if sanitize else "") + EXE)
    flags = CFLAGS + (SANFLAGS if sanitize else [])
    r = subprocess.run([CC, *flags, *srcs, "-o", exe], cwd=folder, capture_output=True, text=True)
    if r.returncode != 0:
        raise Fail(f"Your {info['folder']} code does not compile ( gcc {' '.join(srcs)} ).\n"
                   "Missing prototype in the .h file? Missing #include? First error(s):\n" + r.stderr[-1500:])
    _built[key] = exe
    return exe

SAN_ERRORS = ("ERROR: AddressSanitizer", "ERROR: LeakSanitizer", "runtime error:")

def run(q, files=None, sanitize=False):
    """Run the question's program in a fresh folder that contains `files`."""
    exe = build(q, sanitize)
    files = files or {}
    CTX["program"] = os.path.basename(exe).replace(EXE, "") if EXE else os.path.basename(exe)
    for name, content in files.items():
        CTX["inputs"].append((f"input file {name}", content))
    tmp = tempfile.mkdtemp(prefix="lab_")
    env = dict(os.environ)
    if sanitize:
        env["ASAN_OPTIONS"] = "detect_leaks=1:exitcode=23"
        env["UBSAN_OPTIONS"] = "halt_on_error=1:print_stacktrace=1:exitcode=23"
    try:
        for name, content in files.items():
            with open(os.path.join(tmp, name), "w", newline="\n") as f:
                f.write(content)
        def go():
            return subprocess.run([exe], cwd=tmp, input="", capture_output=True, env=env,
                                  text=True, encoding="utf-8", errors="replace", timeout=TIMEOUT * (4 if sanitize else 1))
        try:
            r = go()
            if sanitize and "LeakSanitizer has encountered a fatal error" in r.stderr:
                env["ASAN_OPTIONS"] = "detect_leaks=0:exitcode=23"   # leak checker unavailable here
                r = go()
        except subprocess.TimeoutExpired:
            raise Fail("Program took too long (infinite loop? waiting for input that never comes?)")
        out = r.stdout + r.stderr
        CTX["output"] = out
        produced = {}
        for name in os.listdir(tmp):
            if name not in files:
                with open(os.path.join(tmp, name), encoding="utf-8", errors="replace") as f:
                    produced[name] = f.read()
        CTX["files_out"] = produced
        return out, r.returncode, produced
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

def norm(s):
    return s.upper()

def get_value(out, key):
    """Find KEY=value (case/space-insensitive). Returns the LAST match or None."""
    k = r"\s+".join(re.escape(p) for p in key.upper().split())
    m = re.findall(r"(?<![A-Z_])" + k + r"\s*=\s*([^\s]+)", norm(out))
    return m[-1].replace(" ", "") if m else None

def fmt(v):
    return f"{v:.2f}" if isinstance(v, float) else str(v)

def same(got, want):
    if got is None:
        return False
    if isinstance(want, float):
        try:
            return abs(float(got) - want) < 0.011
        except ValueError:
            return False
    return got == str(want).upper().replace(" ", "")

def check_values(out, pairs):
    """pairs = [(KEY, value), ...]; every KEY=value line must appear in the output."""
    bad = False
    for key, want in pairs:
        got = get_value(out, key)
        ok = same(got, want)
        bad |= not ok
        note = "" if ok else ("   <- not found in your output" if got is None else f"   <- you printed {key}={got}")
        CTX["expected"].append((ok, f"{key}={fmt(want)}{note}"))
    if bad:
        raise Fail("Some expected lines are missing or have the wrong value (see EXPECTED).")

def nline(s):
    """Normalize one line: UPPER case, no spaces around = : , and single spaces."""
    s = s.upper()
    s = re.sub(r"\s*([=:,+])\s*", r"\1", s)
    return re.sub(r"\s+", " ", s).strip()

def check_out_lines(out, wants, where="your output"):
    """Every wanted line must appear (case/space-insensitive) as one line, or as the end of one."""
    have = [nline(l) for l in out.split("\n")]
    bad = False
    for w in wants:
        nw = nline(w)
        ok = any(h == nw or h.endswith(" " + nw) for h in have)
        bad |= not ok
        CTX["expected"].append((ok, w + ("" if ok else "   <- not found")))
    if bad:
        raise Fail(f"Some expected lines are missing from {where} (see EXPECTED).")

def check_in_order(out, wants, where="your output"):
    """Like check_out_lines, but the wanted lines must also come in THIS order (other lines may be between)."""
    have = [nline(l) for l in out.split("\n")]
    pos, bad = 0, False
    for w in wants:
        nw = nline(w)
        hit = next((i for i in range(pos, len(have)) if have[i] == nw or have[i].endswith(" " + nw)), None)
        if hit is None:
            anywhere = any(h == nw or h.endswith(" " + nw) for h in have)
            CTX["expected"].append((False, w + ("   <- printed too early (wrong order)" if anywhere else "   <- not found")))
            bad = True
        else:
            CTX["expected"].append((True, w))
            pos = hit + 1
    if bad:
        raise Fail(f"Some expected lines are missing from {where} or come in the wrong order (see EXPECTED).")

def check_word(text, word, must_have=True):
    ok = (word.upper() in norm(text)) == must_have
    CTX["expected"].append((ok, (f"a line containing '{word}'" if must_have else f"NO line containing '{word}'")
                                + ("" if ok else "   <- wrong")))
    if not ok:
        raise Fail("Unexpected output (see EXPECTED).")

def box(title, text, n=30):
    lines = text.rstrip("\n").split("\n") if text.strip() else ["(empty)"]
    s = f"      {title}:\n" + "\n".join("        | " + l for l in lines[:n])
    if len(lines) > n:
        s += "\n        | ..."
    return s

def report_details():
    parts = []
    for title, content in CTX.get("inputs", []):
        parts.append(box(title.replace("input file", "INPUT FILE"), content))
    if CTX.get("expected"):
        parts.append("      EXPECTED (extra lines in your output are OK; case and spaces do not matter):\n" +
                     "\n".join(f"        [{' OK ' if ok else 'FAIL'}] {line}" for ok, line in CTX["expected"]))
    if CTX.get("output") is not None:
        parts.append(box("YOUR PROGRAM PRINTED", CTX["output"], n=40))
    for name, content in CTX.get("files_out", {}).items():
        parts.append(box(f"YOUR PROGRAM WROTE {name}", content))
    if CTX.get("hint"):
        parts.append("      HINT: " + CTX["hint"])
    return "\n".join(parts)

def code_only(t):   # drop comments so TODO notes do not count
    t = re.sub(r"/\*.*?\*/", "", t, flags=re.S)
    return re.sub(r"//[^\n]*", "", t)

def read_src(q, name):
    path = os.path.join(ROOT, QUESTIONS[q]["folder"], name)
    return open(path, encoding="utf-8", errors="replace").read() if os.path.exists(path) else None

# ============================================================================
# LAB-SPECIFIC (4/4): test functions + TESTS list (points must total 100)
#   Use check_values() for unique KEY=VALUE lines (numbers are tolerant to 0.01)
#   Use check_out_lines() for repeated keys, values with spaces, or message lines
#   Use run_harness() to call your functions directly (unit tests of the ADT)
# ============================================================================
def missing_file_test(q, msg, files=None):
    CTX["expected"].append((True, "(the input file is missing)"))
    out, _, _ = run(q, files or {})
    check_word(out, msg)

def func_body(q, fname, mod_file):
    """The body of one function in your module (comments removed), or None."""
    src = read_src(q, mod_file)
    if src is None:
        return None
    t = code_only(src)
    m = re.search(r"\b" + fname + r"\s*\([^;{)]*\)\s*\{", t)
    if not m:
        return None
    depth, i = 0, m.end() - 1
    for j in range(i, len(t)):
        depth += t[j] == "{"
        depth -= t[j] == "}"
        if depth == 0:
            return t[i:j + 1]
    return t[i:]

def rule(ok, text):
    CTX["expected"].append((bool(ok), text + ("" if ok else "   <- no")))
    return bool(ok)

LINKED = re.compile(r"->\s*next\b|\*\s*next\b|\bstruct\s+\w*[Nn]ode\b|\b\w*[Nn]ode\s*\*")

def no_linked_list(q):
    """Exercise 12 rule: arrays / adjacency matrices only - no linked lists."""
    folder = os.path.join(ROOT, QUESTIONS[q]["folder"])
    used = []
    for name in sorted(os.listdir(folder)):
        if name.endswith((".c", ".h")):
            src = code_only(open(os.path.join(folder, name), encoding="utf-8", errors="replace").read())
            if LINKED.search(src):
                used.append(name)
    if not rule(not used, "no linked list (no node structs, no ->next): use arrays"
                + (f"   <- found in {', '.join(used)}" if used else "")):
        raise Fail("Exercise 12 does not allow linked lists - use arrays (see EXPECTED).")

def recursive(q, fname, mod_file):
    b = func_body(q, fname, mod_file) or ""
    body = b[1:] if b else ""
    if not rule(re.search(r"\b" + fname + r"\s*\(", body), f"{fname}() in {mod_file} calls itself (recursive DFS)"):
        raise Fail(f"{fname} must be recursive (see EXPECTED).")

def lines_test(q, files, want):
    out, _, _ = run(q, files)
    check_in_order(out, want)
    return out

# Q1 ---------------------------------------------------------------------------
def t_q1_given():
    CTX["hint"] = ("Scan row by row. At every '1' call dfs_fill(g, r, c): it returns 0 outside the map or on '0', "
                   "otherwise it turns the cell into '0' FIRST and returns 1 + the four recursive calls.")
    lines_test("q1", {"grid.txt": given("q1")}, ref_islands(given("q1")))
    no_linked_list("q1")

def t_q1_second():
    CTX["hint"] = ("Only up / right / down / left connect - corners do NOT. Strip '\\r' and '\\n' from each row "
                   "(line[strcspn(line, \"\\r\\n\")] = '\\0'). No land at all: ISLANDS=0 LARGEST=0.")
    for text in (GRID2, GRID_SNAKE, GRID_WATER, GRID_ONE, GRID_FULL):
        reset_ctx()
        lines_test("q1", {"grid.txt": text}, ref_islands(text))

def t_q1_rules():
    CTX["hint"] = ("dfs_fill must call itself. Missing file: Cannot open grid.txt. A bad header, a row with the "
                   "wrong length, a character that is not 0/1 or a missing row: Invalid grid.")
    recursive("q1", "dfs_fill", "grid.c")
    missing_file_test("q1", "Cannot open grid.txt")
    for text, why in GRIDS_BAD:
        reset_ctx()
        CTX["expected"].append((True, f"({why})"))
        out, _, _ = run("q1", {"grid.txt": text})
        check_word(out, "Invalid grid")

# Q2 ---------------------------------------------------------------------------
def t_q2_given():
    CTX["hint"] = ("Multi-source BFS: push EVERY '2' with minute 0 before the loop. When you push a fresh "
                   "neighbor, change it to '2' right away (so nobody pushes it twice) and give it minute + 1.")
    lines_test("q2", {"crate.txt": given("q2")}, ref_oranges(given("q2")))
    no_linked_list("q2")

def t_q2_second():
    CTX["hint"] = ("Two rotten oranges spread AT THE SAME TIME. No fresh oranges: TIME=0 and no MINUTE lines. "
                   "Fresh oranges that can never be reached: FRESH_LEFT=n and TIME=-1.")
    for text in (CRATE2, CRATE_WALL, CRATE_ROW, CRATE_NOROT):
        reset_ctx()
        lines_test("q2", {"crate.txt": text}, ref_oranges(text))
    reset_ctx()
    out = lines_test("q2", {"crate.txt": CRATE_NOFRESH}, ref_oranges(CRATE_NOFRESH))
    check_word(out, "MINUTE", must_have=False)

def t_q2_errors():
    CTX["hint"] = ("rot_all must use YOUR array queue (q_push / q_pop). Missing file: Cannot open crate.txt. "
                   "Bad data: Invalid crate.")
    b = func_body("q2", "rot_all", "crate.c") or ""
    if not rule(re.search(r"\bq_push\s*\(", b) and re.search(r"\bq_pop\s*\(", b),
                "rot_all() in crate.c uses the queue: q_push() and q_pop()"):
        raise Fail("rot_all must use the array queue (see EXPECTED).")
    missing_file_test("q2", "Cannot open crate.txt")
    for text, why in CRATES_BAD:
        reset_ctx()
        CTX["expected"].append((True, f"({why})"))
        out, _, _ = run("q2", {"crate.txt": text})
        check_word(out, "Invalid crate")

# Q3 ---------------------------------------------------------------------------
def courses_test(text):
    """Show EVERY expected line at once (do not stop at the first missing one)."""
    ref = ref_courses(text)
    out, _, _ = run("q3", {"courses.txt": text})
    bad = False
    def soft(fn, *a):
        nonlocal bad
        try:
            fn(*a)
        except Fail:
            bad = True
    soft(check_out_lines, out, ref["unknown"])
    soft(check_values, out, [("COURSES", len(ref["names"])), ("PREREQS", ref["accepted"]),
                             ("CYCLE", "YES" if ref["cycle"] else "NO")])
    if ref["cycle"]:
        soft(check_values, out, [("ORDER", "NONE"), ("SEMESTERS", "NONE")])
    else:
        got = get_value(out, "ORDER")
        order = got.split(",") if got else []
        names = [x.upper() for x in ref["names"]]
        pos = {x: i for i, x in enumerate(order)}
        wrong = [f"{a} before {b}" for a, b in sorted(ref["edges"]) if a.upper() in pos and b.upper() in pos
                 and pos[a.upper()] > pos[b.upper()]]
        ok = sorted(order) == sorted(names) and not wrong
        CTX["expected"].append((ok, "ORDER=<every course once, comma separated, each prerequisite BEFORE its course>"
                                + ("" if ok else ("   <- broken: " + ", ".join(wrong[:3]) if wrong else
                                                  "   <- not every course exactly once"))))
        bad |= not ok
        soft(check_values, out, [("SEMESTERS", ref["semesters"])])
    if bad:
        raise Fail("Some expected lines are missing or wrong (see EXPECTED). Any valid ORDER passes.")

def t_q3_given():
    CTX["hint"] = ("adj[a][b] = 1 for PRE a b. topo_order: run dfs_visit from EVERY white course; a course is "
                   "written to post[] when it turns BLACK; print post[] BACKWARDS. SEMESTERS = longest chain.")
    courses_test(given("q3"))
    no_linked_list("q3")

def t_q3_cycle():
    CTX["hint"] = ("Three colors: WHITE (new), GRAY (on the current DFS path), BLACK (done). Only an edge to a GRAY "
                   "course is a cycle - a BLACK one was just reached twice (a diamond is fine). PRE Z Z is a cycle. "
                   "Start DFS from every course, not only course 0.")
    for text in (COURSES_CYCLE, COURSES_SELF, COURSES_DIAMOND):
        reset_ctx()
        courses_test(text)

def t_q3_second():
    CTX["hint"] = ("Skip empty lines, strip '\\r'. A PRE line with an unknown course or the wrong number of words "
                   "prints UNKNOWN <line>. A repeated PRE line still counts in PREREQS. dfs_visit must call itself.")
    recursive("q3", "dfs_visit", "graph.c")
    for text in (COURSES2, COURSES_NONE):
        reset_ctx()
        courses_test(text)

def t_q3_errors():
    CTX["hint"] = "No file: Cannot open courses.txt. n not 1..20 or fewer names than n: Invalid course list."
    missing_file_test("q3", "Cannot open courses.txt")
    for text, why in COURSES_BAD:
        reset_ctx()
        CTX["expected"].append((True, f"({why})"))
        out, _, _ = run("q3", {"courses.txt": text})
        check_word(out, "Invalid course list")

# Q4 ---------------------------------------------------------------------------
def network_test(text):
    lines_test("q4", {"transfers.txt": text}, ref_network(text))

def t_q4_given():
    CTX["hint"] = ("BFS with an int queue[] + parent[]; scan v = 0, 1, 2, ... so the account seen FIRST wins a tie. "
                   "Rebuild the path by walking parent[] from the goal back to the start, then print it reversed.")
    network_test(given("q4"))
    no_linked_list("q4")

def t_q4_second():
    CTX["hint"] = ("The graph has cycles: mark seen[] when you ENQUEUE. SEND to yourself or a bad/lower-case "
                   "command: INVALID <line>. A name never seen: UNKNOWN. PATH x x: HOPS=0. The 31st account: INVALID.")
    network_test(TRANSFERS2)
    reset_ctx()
    network_test(TRANSFERS_FULL)

def t_q4_errors():
    CTX["hint"] = "No file: Cannot open transfers.txt. An empty file: ACCOUNTS=0 SENDS=0 QUERIES=0."
    missing_file_test("q4", "Cannot open transfers.txt")
    reset_ctx()
    network_test("\n")

# Q5 ---------------------------------------------------------------------------
def ladder_test(words, puzzles):
    lines_test("q5", {"words.txt": words, "puzzles.txt": puzzles}, ref_ladder(words, puzzles))

def t_q5_given():
    CTX["hint"] = ("Each word is a node; two words are neighbors when one_letter_apart() is true. BFS from the "
                   "start, trying words in FILE order, keep parent[], stop at the goal, print the path.")
    ladder_test(given("q5w"), given("q5p"))
    no_linked_list("q5")

def t_q5_second():
    CTX["hint"] = ("Words of different lengths are never neighbors (bat / bats). start == goal: STEPS=0. "
                   "A word not in words.txt: NOT IN DICTIONARY. Not 2 words on a line: INVALID (not a puzzle).")
    ladder_test(WORDS2, PUZZLES2)

def t_q5_big():
    CTX["hint"] = "words.txt may hold MAX_WORDS = 300 words. Arrays sized MAX_WORDS, no overflow, BFS visits each word once."
    ladder_test(WORDS_BIG, PUZZLES_BIG)

def t_q5_errors():
    CTX["hint"] = ("No words.txt: Cannot open words.txt. No puzzles.txt: Cannot open puzzles.txt. "
                   "More than 300 words: Invalid dictionary.")
    missing_file_test("q5", "Cannot open words.txt", {"puzzles.txt": "a b\n"})
    reset_ctx()
    missing_file_test("q5", "Cannot open puzzles.txt", {"words.txt": "cat\n"})
    reset_ctx()
    out, _, _ = run("q5", {"words.txt": WORDS_301, "puzzles.txt": "aaaa aaab\n"})
    check_word(out, "Invalid dictionary")



# ============================================================================
# ENGINE - organize / reflection tests (keep; they read QUESTIONS)
# ============================================================================
# organize: main.c + <mod>.h + <mod>.c + Makefile -----------------------------
def find_make():
    for m in ("make", "mingw32-make"):
        if shutil.which(m):
            return m
    return None

def organize_test(q):
    """Is the question organized as main.c + <mod>.h + <mod>.c + a working Makefile?"""
    info = QUESTIONS[q]
    folder = os.path.join(ROOT, info["folder"])
    mod, prog, f = info["mod"], info["prog"], info["folder"]
    CTX["hint"] = (f"Look at {QUESTIONS['q1']['folder']}/ for the pattern. In {f}/Makefile the line under each target must start "
                   f"with a TAB. Then run:  cd {f}   and   make")
    def item(ok, text):
        ok = bool(ok)
        CTX["expected"].append((ok, text))
        return ok
    h, c, m, mk = (read_src(q, n) for n in (mod + ".h", mod + ".c", "main.c", "Makefile"))
    ok = True
    hc = code_only(h) if h else ""
    ok &= item(h is not None and all(re.search(r"#\s*" + k, hc) for k in ("ifndef", "define", "endif")),
               f"{mod}.h has an include guard (#ifndef / #define / #endif)")
    missing = [fn for fn in info["funcs"] if not re.search(r"\b" + fn + r"\s*\([^;{]*\)\s*;", hc)]
    ok &= item(not missing, f"{mod}.h declares the prototypes: {', '.join(info['funcs'])}"
               + (f"   <- missing: {', '.join(missing)}" if missing else ""))
    ok &= item(c is not None and f'#include "{mod}.h"' in c and not re.search(r"\bmain\s*\(", code_only(c)),
               f'{mod}.c has #include "{mod}.h" and NO main()')
    ok &= item(m is not None and f'#include "{mod}.h"' in m and re.search(r"\bmain\s*\(", m),
               f'main.c has #include "{mod}.h" and main()')
    mkc = re.sub(r"#[^\n]*", "", mk or "")
    for target in (prog, "run", "clean"):
        ok &= item(bool(re.search(r"^" + re.escape(target) + r"\s*:", mkc, re.M)),
                   f"Makefile has a '{target}:' target")
    make = find_make()
    if make and mk is not None:
        tmp = tempfile.mkdtemp(prefix="labmk_")
        try:
            work = os.path.join(tmp, f)
            shutil.copytree(folder, work, ignore=shutil.ignore_patterns(prog, prog + ".exe", "*.o"))
            r = subprocess.run([make], cwd=work, capture_output=True, text=True, timeout=120)
            built = os.path.exists(os.path.join(work, prog)) or os.path.exists(os.path.join(work, prog + ".exe"))
            ok &= item(built, f"'make' builds the program {prog}" + ("" if built else
                       "   <- make said: " + (r.stderr or r.stdout).strip().split("\n")[-1][:150]))
            if built and not WINDOWS:
                subprocess.run([make, "clean"], cwd=work, capture_output=True, text=True, timeout=60)
                gone = not os.path.exists(os.path.join(work, prog))
                kept = all(os.path.exists(os.path.join(work, t)) for t in os.listdir(folder) if t.endswith(".txt"))
                ok &= item(gone and kept, "'make clean' removes the program and keeps the .txt files")
        finally:
            shutil.rmtree(tmp, ignore_errors=True)
    else:
        item(True, "(make is not installed on this computer: the Makefile build is checked on GitHub)")
    if not ok:
        raise Fail(f"{f} is not organized as main.c + {mod}.h + {mod}.c + Makefile yet.")

def t_reflection():
    CTX["hint"] = "Open reflection.txt, type a short answer after each label (same line), and put an x in one [ ] box."
    path = os.path.join(ROOT, "reflection.txt")
    if not os.path.exists(path):
        raise Fail("reflection.txt not found")
    text = open(path, encoding="utf-8", errors="replace").read()
    bad = False
    for field in REFLECTION_FIELDS:
        m = re.search(r"^\s*" + re.escape(field) + r"[^:\n]*:(.*)$", text, re.M | re.I)
        ok = bool(m) and len(re.findall(r"[A-Za-z0-9]+", m.group(1))) >= 1
        bad |= not ok
        CTX["expected"].append((ok, f"{field}: <your answer>" + ("" if ok else
                                ("   <- line missing (do not delete it)" if not m else "   <- still empty"))))
    marked = len(re.findall(r"\[\s*[xX]\s*\]", text)) >= 1
    bad |= not marked
    CTX["expected"].append((marked, "Result: one box marked [x]" + ("" if marked else "   <- no box marked")))
    if bad:
        raise Fail("reflection.txt is not finished.")

def t_q3_organize(): organize_test("q3")
def t_q4_organize(): organize_test("q4")
def t_q5_organize(): organize_test("q5")
REFLECTION_FIELDS = ["Name", "Hardest question", "One bug I fixed", "Big-O of my Q4 BFS",
                     "I helped", "Topic", "How I helped", "I learned"]

TESTS = [
    ("q1_given",       6, "Q1 islands: grid.txt",                             t_q1_given),
    ("q1_second",      5, "Q1 corners, snake, all water, 20x20 land",         t_q1_second),
    ("q1_rules",       4, "Q1 recursive dfs_fill + missing / invalid grid",   t_q1_rules),
    ("q2_given",       6, "Q2 rotting oranges: crate.txt",                    t_q2_given),
    ("q2_second",      5, "Q2 many sources, TIME=0, TIME=-1",                 t_q2_second),
    ("q2_errors",      4, "Q2 uses the array queue + missing / invalid crate", t_q2_errors),
    ("q3_given",       6, "Q3 course schedule: courses.txt",                  t_q3_given),
    ("q3_cycle",       5, "Q3 cycles (GRAY), self-loop, diamond is no cycle", t_q3_cycle),
    ("q3_second",      4, "Q3 second catalog, UNKNOWN lines, recursive DFS",  t_q3_second),
    ("q3_errors",      2, "Q3 missing / invalid courses.txt",                 t_q3_errors),
    ("q3_organize",    3, "Q3 your Makefile",                                 t_q3_organize),
    ("q4_given",       7, "Q4 BroBank transfer chains: transfers.txt",        t_q4_given),
    ("q4_second",      6, "Q4 ties, cycles, INVALID, UNKNOWN, 30 accounts",   t_q4_second),
    ("q4_errors",      3, "Q4 missing / empty transfers.txt",                 t_q4_errors),
    ("q4_organize",    4, "Q4 your Makefile + network.h prototypes",          t_q4_organize),
    ("q5_given",       8, "Q5 word ladder: words.txt + puzzles.txt",          t_q5_given),
    ("q5_second",      8, "Q5 lengths, ties, NONE, NOT IN DICTIONARY",        t_q5_second),
    ("q5_big",         4, "Q5 a 300-word dictionary",                         t_q5_big),
    ("q5_errors",      2, "Q5 missing files / too many words",                t_q5_errors),
    ("q5_organize",    3, "Q5 your Makefile + ladder.h prototypes",           t_q5_organize),
    ("reflection",     5, "reflection.txt (Peer Learning)",                   t_reflection),
]
assert sum(t[1] for t in TESTS) == 100



# ============================================================================
# ENGINE - debug folders, report, command line (keep)
# ============================================================================
def save_debug(name):
    """Write a folder with the exact inputs so the student can re-run the test by hand."""
    prog = CTX.get("program")
    if not prog or not CTX.get("inputs"):
        return None
    folder = os.path.join(DEBUG, name)
    shutil.rmtree(folder, ignore_errors=True)
    os.makedirs(folder, exist_ok=True)
    for title, content in CTX["inputs"]:
        with open(os.path.join(folder, title.split()[-1]), "w", newline="\n") as f:
            f.write(content)
    exe = os.path.join(BUILD, prog + EXE)
    if os.path.exists(exe):
        shutil.copy(exe, folder)
    with open(os.path.join(folder, "expected.txt"), "w") as f:
        f.write("Lines your program must print (case and spaces do not matter):\n\n")
        for ok, line in CTX.get("expected", []):
            f.write(("[ OK ] " if ok else "[FAIL] ") + line + "\n")
        if CTX.get("hint"):
            f.write("\nHINT: " + CTX["hint"] + "\n")
    rel = os.path.relpath(folder, ROOT)
    win_rel = rel.replace("/", "\\")
    with open(os.path.join(folder, "HOW_TO_RUN.txt"), "w") as f:
        f.write(f"""Re-run test '{name}' by hand with EXACTLY the same input
=============================================================
This folder has: the input file(s), your compiled program, expected.txt

Windows (Command Prompt):
    cd {win_rel}
    {prog}.exe

Windows (PowerShell):
    cd {win_rel}
    .\\{prog}.exe

Mac / Linux:
    cd {rel}
    ./{prog}

Then compare what you see with expected.txt.
(The program here was built from ALL the .c files in your question folder.)
Tip: add printf("p - s = %d\\n", (int)(p - s)); lines in your code to trace it,
recompile, and run:  {PY} tests/run_all_tests.py {name}
""")
    return rel

class Tee:
    def __init__(self):
        self.buf = []
    def __call__(self, *a):
        line = " ".join(str(x) for x in a)
        self.buf.append(line)
        try:
            print(line)
        except UnicodeEncodeError:
            print(line.encode("ascii", "replace").decode())

def write_markdown(path, results, earned, total):
    """A results page for GitHub Actions: score table + what was expected for every FAIL."""
    fence = "~~~~"
    out = [f"# {LAB} - your score: **{earned} / {total}**", ""]
    if earned == total:
        out += ["All tests pass. Remember reflection.txt and to push your last version.", ""]
    out += ["| | Test | Points | What it checks |", "|---|---|---:|---|"]
    for name, pts, desc, ok, _ in results:
        out.append(f"| {'✅' if ok else '❌'} | `{name}` | {pts if ok else 0} / {pts} | {desc} |")
    fails = [r for r in results if not r[3]]
    if fails:
        out += ["", "## What to fix", "",
                "Click a test: you see the INPUT, every EXPECTED line marked `[ OK ]` or `[FAIL]`, "
                "what YOUR PROGRAM PRINTED, and a HINT. Upper/lower case and extra spaces do not matter.", ""]
        for name, pts, desc, ok, detail in fails:
            out += [f"<details><summary>❌ <b>{name}</b> ({pts} pts) - {desc}</summary>", "",
                    fence + "text", detail.strip(), fence, "",
                    f"Run it on your computer:  `py tests\\run_all_tests.py {name}`"
                    f"  (Mac: `python3 tests/run_all_tests.py {name}`)", "", "</details>", ""]
    try:
        with open(path, "a", encoding="utf-8") as f:
            f.write("\n".join(out) + "\n")
    except OSError:
        pass

def main():
    if "--list" in sys.argv[1:]:
        for name, pts, desc, _ in TESTS:
            sys.stdout.write(f"{name}\t{pts}\t{desc}\n")
        return 0
    md_path = sys.argv[sys.argv.index("--markdown") + 1] if "--markdown" in sys.argv[1:-1] else None
    args = [a for a in sys.argv[1:] if not a.startswith("-") and a != md_path]
    results = []
    verbose = "-v" in sys.argv[1:]
    want = args[0].lower() if args else ""
    chosen = [t for t in TESTS if t[0] == want] or [t for t in TESTS if t[0].startswith(want)]
    if not chosen:
        print("Unknown test:", want); print("Tests:", ", ".join(t[0] for t in TESTS)); return 2
    if len(chosen) == 1:
        verbose = True          # running a single test: always show the details
    print = Tee()
    total = earned = 0
    print("=" * 66)
    print(f" ESE 124 {LAB} - autograder      (add -v to see details for PASS too)")
    print("=" * 66)
    for name, pts, desc, fn in chosen:
        total += pts
        reset_ctx()
        try:
            fn()
            earned += pts
            print(f" PASS  {pts:>2}/{pts:<2} {desc}   [{name}]")
            results.append((name, pts, desc, True, ""))
            if verbose:
                print(report_details())
        except Fail as e:
            print(f" FAIL   0/{pts:<2} {desc}   [{name}]")
            print("      PROBLEM: " + str(e).replace("\n", "\n        "))
            print(report_details())
            results.append((name, pts, desc, False, "PROBLEM: " + str(e) + "\n" + report_details()))
            print(f"      Re-run just this test:  {PY} tests/run_all_tests.py {name}")
            folder = save_debug(name)
            if folder:
                print(f"      Debug it yourself: open {folder}{os.sep}HOW_TO_RUN.txt")
        except Exception as e:
            print(f" FAIL   0/{pts:<2} {desc}   [{name}]")
            print(f"      Test crashed: {e!r}")
            results.append((name, pts, desc, False, f"Test crashed: {e!r}"))
        print()
    print("-" * 66)
    print(f" SCORE: {earned} / {total}")
    if md_path:
        write_markdown(md_path, results, earned, total)
    print("=" * 66)
    try:
        with open(REPORT, "w", encoding="utf-8") as f:
            f.write("\n".join(print.buf) + "\n")
        print(f" Full report saved to tests{os.sep}last_report.txt (open it in VS Code to scroll).")
    except OSError:
        pass
    return 0 if earned == total else 1

if __name__ == "__main__":
    sys.exit(main())
