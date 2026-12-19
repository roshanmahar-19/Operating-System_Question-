# Operating Systems Lab — C Programs & Shell Scripts

This repository contains 16 lab programs for an Operating Systems / Unix Programming course:

- **Part A — C Programs (8):** process synchronization, CPU scheduling, deadlock avoidance, and page replacement.
- **Part B — Shell Scripts (8):** Bash fundamentals — I/O, string/file handling, arithmetic, and sorting.

> File names below follow common lab conventions. If your actual file names in this repo differ, rename the headings/code blocks to match — the explanations still apply.

## Repository Structure

```
.
├── c-programs/
│   ├── producer_consumer.c
│   ├── fcfs.c
│   ├── sjf.c
│   ├── priority.c
│   ├── round_robin.c
│   ├── bankers.c
│   ├── fifo.c
│   └── lru.c
└── shell-scripts/
    ├── marksheet.sh
    ├── fibonacci.sh
    ├── sort_descending.sh
    ├── compare_files.sh
    ├── file_age.sh
    ├── palindrome.sh
    ├── arithmetic.sh
    └── file_exists.sh
```

## How to Compile & Run

**C programs**
```bash
gcc <filename>.c -o <output> -lpthread   # -lpthread only needed for producer_consumer.c
./<output>
```

**Shell scripts**
```bash
chmod +x <filename>.sh
./<filename>.sh            # or ./<filename>.sh arg1 arg2 ... where noted below
```

---

## Part A — C Programs

### 1. Producer–Consumer Problem (Semaphores)

**Aim:** Synchronize a producer and a consumer sharing a fixed-size buffer so neither overruns it nor reads empty slots.

**Concept:** Three semaphores coordinate access:
| Semaphore | Type | Purpose |
|---|---|---|
| `mutex` | binary (1) | mutual exclusion on the buffer |
| `empty` | counting (= buffer size) | counts free slots; producer waits here |
| `full`  | counting (= 0) | counts filled slots; consumer waits here |

**Logic:**
- Producer: `wait(empty)` → `wait(mutex)` → insert item → `signal(mutex)` → `signal(full)`
- Consumer: `wait(full)` → `wait(mutex)` → remove item → `signal(mutex)` → `signal(empty)`

This prevents the producer from adding to a full buffer and the consumer from removing from an empty one, while `mutex` stops both from touching the buffer at the same instant.

**Sample Output:**
```
Producer produced item: 1
Consumer consumed item: 1
Producer produced item: 2
Producer produced item: 3
Consumer consumed item: 2
...
```

---

### 2. FCFS (First Come First Served) Scheduling

**Aim:** Schedule processes strictly in the order they arrive and compute turnaround and waiting time.

**Logic:**
1. Sort processes by arrival time.
2. Each process starts as soon as the CPU is free *and* it has arrived — `start = max(CPU_free_time, arrival_time)`.
3. `Completion Time = start + Burst Time`
4. `Turnaround Time = Completion Time − Arrival Time`
5. `Waiting Time = Turnaround Time − Burst Time`

**Sample Input / Output:**
```
Process  AT  BT  | CT  TAT  WT
P1        0   5  |  5   5   0
P2        1   3  |  8   7   4
P3        2   8  | 16  14   6

Average Waiting Time    = 3.33
Average Turnaround Time = 8.67
```

---

### 3. SJF (Shortest Job First) Scheduling — Non-preemptive

**Aim:** Among all processes that have arrived, always run the one with the smallest burst time next.

**Logic:**
1. At each scheduling point, look only at processes that have arrived and aren't finished.
2. Pick the one with the smallest burst time (ties broken by arrival time).
3. Compute `CT`, `TAT = CT − AT`, `WT = TAT − BT` as in FCFS.

SJF minimizes average waiting time for a given batch but can starve longer jobs if short jobs keep arriving.

**Sample Input / Output:**
```
Process  AT  BT  | CT  TAT  WT
P1        0   6  |  6   6   0
P2        1   2  |  8   7   5   (runs before P3: shorter burst, both available)
P3        2   8  | 16  14   6
```

---

### 4. Priority Scheduling — Non-preemptive

**Aim:** Run the process with the highest priority (commonly: lowest priority number = highest priority) among those that have arrived.

**Logic:**
1. At each step, select the arrived, unfinished process with the best priority value.
2. Break ties by arrival time (or FCFS order).
3. `CT`, `TAT`, `WT` computed exactly as above.

**Note:** Pure priority scheduling can starve low-priority processes indefinitely; aging is a common fix (not usually implemented in the lab version).

**Sample Input / Output:**
```
Process  AT  BT  Priority | CT  TAT  WT
P1        0   4     2     |  4   4   0
P2        1   3     1     |  7   6   3
P3        2   5     3     | 12  10   5
```

---

### 5. Round Robin (RR) Scheduling

**Aim:** Give every process a fixed CPU slice (time quantum) in circular order — fair, preemptive scheduling.

**Logic:**
1. Maintain a ready queue (FIFO) of arrived processes.
2. Dequeue the front process; run it for `min(remaining burst, time quantum)`.
3. If it still has remaining burst time, re-enqueue it at the back (after enqueuing any new arrivals that occurred during its slice).
4. If it finishes, record `Completion Time`.
5. Repeat until the ready queue is empty.
6. `TAT = CT − AT`, `WT = TAT − BT` as usual.

RR trades some average waiting time (vs. SJF) for much better response time and fairness — no process waits indefinitely.

**Sample Input / Output (Quantum = 2):**
```
Process  AT  BT | CT  TAT  WT
P1        0   5 | 11  11   6
P2        1   4 | 12  11   7
P3        2   2 |  7   5   3

Average Waiting Time = 5.33
```

---

### 6. Banker's Algorithm (Deadlock Avoidance)

**Aim:** Decide, before granting a resource request, whether the system will remain in a **safe state** — i.e., whether a sequence exists in which all processes can finish.

**Data Structures:**
- `Allocation[n][m]` — resources of each type currently held by each process.
- `Max[n][m]` — maximum demand of each process.
- `Available[m]` — free resources of each type.
- `Need[n][m] = Max − Allocation` — remaining resources each process may still request.

**Safety Algorithm:**
1. `Work = Available`, all processes marked unfinished.
2. Find an unfinished process `i` where `Need[i] ≤ Work`.
3. If found: `Work += Allocation[i]`, mark `i` finished, repeat from step 2.
4. If no such process exists and some remain unfinished → **unsafe state**.
5. If all finish → the order in which they finished is a **safe sequence**.

**Resource-Request Algorithm** (for a request `Request[i]` from process `i`):
1. If `Request[i] > Need[i]` → error (exceeds claim).
2. If `Request[i] > Available` → process must wait.
3. Else, tentatively allocate: `Available -= Request`, `Allocation[i] += Request`, `Need[i] -= Request`, then run the Safety Algorithm. If the resulting state is safe, grant the request; otherwise roll back and make the process wait.

**Sample Output:**
```
Enter number of processes, resource types, Allocation, Max, Available...

System is in a SAFE state.
Safe sequence: P1 -> P3 -> P0 -> P2 -> P4
```

---

### 7. FIFO Page Replacement

**Aim:** When a page fault occurs and memory (frames) is full, evict the page that has been in memory the **longest**.

**Logic:**
1. Maintain a queue of pages currently in frames.
2. For each page reference:
   - If the page is already in a frame → **hit**, no change.
   - Else → **fault**. If free frames exist, place it in one. Otherwise, remove the page at the front of the queue (oldest) and insert the new page at the back.
3. Count total page faults.

FIFO is simple but can suffer from **Belady's Anomaly** — increasing the number of frames can sometimes *increase* page faults.

**Sample Input / Output:**
```
Reference string: 1 2 3 4 1 2 5 1 2 3 4 5
Frames: 3

Total Page Faults: 9
```

---

### 8. LRU (Least Recently Used) Page Replacement

**Aim:** When a fault occurs with full memory, evict the page that was used **least recently**.

**Logic:**
1. Track the time (or position in the reference string) each page in memory was last used.
2. For each page reference:
   - If already present → **hit**; update its "last used" time.
   - Else → **fault**. If a free frame exists, use it. Otherwise, evict the page with the oldest "last used" time and load the new page.
3. Count total page faults.

LRU approximates the optimal algorithm by assuming recently used pages are likely to be used again soon, and (unlike FIFO) never suffers Belady's Anomaly.

**Sample Input / Output:**
```
Reference string: 1 2 3 4 1 2 5 1 2 3 4 5
Frames: 3

Total Page Faults: 10
```

---

## Part B — Shell Scripts

### 1. Student Mark-Sheet Generator — `marksheet.sh`

**Aim:** Read marks for 5 subjects, compute total, percentage, and class/division.

**Logic:**
- Read 5 integer marks via `read`.
- `total = sum of 5 marks` (out of 500); `percentage = total / 5`.
- Classify using `if-elif`: typically ≥60% → Distinction/First Class, ≥50% → Second Class, ≥40% → Pass Class, else → Fail.

**Run:** `./marksheet.sh` (interactive prompts)

```
Enter marks for 5 subjects: 85 78 90 65 72
Total Marks   : 390/500
Percentage    : 78.00%
Class Obtained: First Class with Distinction
```

---

### 2. First N Fibonacci Numbers — `fibonacci.sh`

**Aim:** Display the first `n` Fibonacci numbers.

**Logic:** Initialize `a=0, b=1`; loop `n` times printing `a`, then set `a=b; b=$((a_old+b))` each iteration (two temp variables, since shell arithmetic can't update both at once).

**Run:** `./fibonacci.sh` then enter `n`, or `./fibonacci.sh 10`

```
Enter n: 8
Fibonacci Series: 0 1 1 2 3 5 8 13
```

---

### 3. Sort N Numbers (Command-Line Args) — Descending — `sort_descending.sh`

**Aim:** Accept numbers as command-line arguments and sort them in descending order.

**Logic:** Copy `$@` into an array; run a bubble-sort (nested `for` loops) swapping adjacent elements whenever `arr[j] < arr[j+1]`; print the sorted array.

**Run:** `./sort_descending.sh 45 12 89 3 67`

```
Numbers entered : 45 12 89 3 67
Sorted (desc)    : 89 67 45 12 3
```

---

### 4. Compare Two Files by Word Count — `compare_files.sh`

**Aim:** Read two file names and report which has more words (can be adapted to lines/characters).

**Logic:** Use `wc -w "$file1"` and `wc -w "$file2"` to get word counts, store in variables, compare with `if`/`elif`/`else` (`-gt`, `-lt`, `-eq`). Swap `-w` for `-l` (lines) or `-c` (characters) as needed.

**Run:** `./compare_files.sh file1.txt file2.txt`

```
file1.txt has 120 words
file2.txt has 95 words
file1.txt has more words.
```

---

### 5. Find the Older File — `file_age.sh`

**Aim:** Given two file names, determine which was modified earlier.

**Logic:** Bash's `test` command supports direct file-time comparison operators:
- `[ "$file1" -ot "$file2" ]` → true if file1 is **o**lder **t**han file2
- `[ "$file1" -nt "$file2" ]` → true if file1 is **n**ewer **t**han file2

No need to parse timestamps manually.

**Run:** `./file_age.sh file1.txt file2.txt`

```
file1.txt is older than file2.txt
```

---

### 6. Palindrome Check — `palindrome.sh`

**Aim:** Check whether a user-entered string reads the same forwards and backwards.

**Logic:** Reverse the string — either with `rev` (`reversed=$(echo "$str" | rev)`) or by looping through characters from the last index to the first and concatenating them — then compare `"$str" = "$reversed"`.

**Run:** `./palindrome.sh`

```
Enter a string: malayalam
malayalam is a PALINDROME

Enter a string: hello
hello is NOT a palindrome
```

---

### 7. Basic Arithmetic Operations (`case` statement) — `arithmetic.sh`

**Aim:** Perform `+ − × ÷ %` on two numbers based on a user-chosen operator, using a `case` block.

**Logic:**
```bash
read -p "Enter first number: " a
read -p "Enter second number: " b
read -p "Choose operation (+ - * / %): " op

case $op in
  +) echo "Result: $((a + b))" ;;
  -) echo "Result: $((a - b))" ;;
  \*) echo "Result: $((a * b))" ;;
  /) echo "Result: $((a / b))" ;;
  %) echo "Result: $((a % b))" ;;
  *) echo "Invalid operator" ;;
esac
```
`*` is escaped as `\*` so the shell doesn't treat it as a glob pattern in the `case` label.

**Run:** `./arithmetic.sh`

```
Enter first number: 15
Enter second number: 4
Choose operation (+ - * / %): %
Result: 3
```

---

### 8. Check If a File Exists — `file_exists.sh`

**Aim:** Determine whether a file supplied as a command-line argument exists.

**Logic:** Use the `test` operator `-f` (regular file) or `-e` (any file type including directories) on `$1`:
```bash
if [ -f "$1" ]; then
    echo "File '$1' exists."
else
    echo "File '$1' does not exist."
fi
```

**Run:** `./file_exists.sh notes.txt`

```
File 'notes.txt' exists.
```

---

## Author's Notes

- All C programs were compiled and tested with `gcc` on Linux (Ubuntu).
- All shell scripts were tested with `bash` — run with `bash script.sh` if `./script.sh` gives a permission error, or `chmod +x script.sh` first.
- Scheduling programs assume non-preemptive FCFS/SJF/Priority unless stated otherwise; Round Robin is preemptive by nature of the algorithm.
