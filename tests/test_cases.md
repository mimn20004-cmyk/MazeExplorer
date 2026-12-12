# Test Cases — CS212 Project #81 : Maze Exploration Console

كل ملف `input_*.txt` فيه أرقام المنيو بالترتيب (إدخال واحد في كل سطر).

## How to run

```bash
cd Source_Code
g++ -std=c++17 -Wall -Wextra -o MazeExplorer main.cpp
./MazeExplorer < ../Tests/input_1_crud.txt
```

**اختبر أي حالة باليد:** اكتب المفاتيح سطر ورا سطر (الإحداثيات كل واحدة في سطر):

```bash
./MazeExplorer
1        # display the maze
2        # DFS
5        # search in the BST
1        # row 1
1        # column 1
0        # exit
```

أو مرّرها كملف واحد: `printf '1\n2\n5\n1\n1\n0\n' | ./MazeExplorer`.

---

## Test table

| # | Category | Input file / menu keys | Expected output | Actual output | Result |
|---|---|---|---|---|---|
| T1 | Normal | `input_1_crud.txt` → `1` | المتاهة 7×9 مرسومة بالرموز | نفس المتاهة | PASS |
| T2 | Normal | `2` | DFS: 24 خلية · dead end واحد · مسار 16 | `[DFS] Visited cells = 24 , dead ends = 1 , path length = 16 cells.` | PASS |
| T3 | Normal | `3` (input_2) | BFS: 23 خلية · مسار 12 | `[BFS] Visited cells = 23 , path length = 12 cells.` | PASS |
| T4 | Normal | `4` | سجل 24 خلية بترتيب الزيارة | `[LIST] Visited cells in order (total 24)` | PASS |
| T5 | Normal | `5` ثم `1 1` | الخلية موجودة في الشجرة | `Cell (row 1, column 1, key 10) was VISITED` | PASS |
| T6 | Normal | `6` | Inorder / Preorder / Postorder | الـ inorder طالع مرتّب بالمفاتيح | PASS |
| T7 | Normal | `7` | حجم + peek + front لكل هيكل | `peek (top) = (6,7)` · `front = (1,1)` | PASS |
| T8 | Normal | `11` ثم `2 1` ثم `1 2` | تعديل السجل مع ثبات العدد | `Record moved ... List size = 24 , BST size = 24` | PASS |
| T9 | Normal | `10` ثم `2 1` | حذف من السجل والشجرة | `List size = 23 , BST size = 23 , visited cells = 23` | PASS |
| T10 | Empty | `input_6_empty_states.txt` → `4` | رسالة آمنة | `[LIST] The visited-cell record is empty.` | PASS |
| T11 | Empty | `6` | لا يوجد استكشاف | `[MAZE] No exploration has been recorded yet.` | PASS |
| T12 | Empty | `7` | كل الأعداد = 0 | `size = 0 , empty = yes` للستاك والطابور والسجل والشجرة | PASS |
| T13 | Empty | `5` ثم `1 1` | غير متزارة | `Cell (row 1, column 1, key 10) was NOT visited` | PASS |
| T14 | Empty | `10` ثم `1 1` | لا يوجد ما يُحذف | `was not visited , there is nothing to remove` | PASS |
| T15 | Boundary | `input_7_first_last.txt` → `10 1 1` | حذف أول نود | `List size = 23` | PASS |
| T16 | Boundary | ثم `10 6 7` | حذف آخر نود | `List size = 22` | PASS |
| T17 | Boundary | `5` ثم `9 9` | خارج حدود المتاهة | `Cell (9,9) is outside the maze (7x9)` | PASS |
| T18 | Boundary | `5` ثم `0 0` | حيطة (مفتاح 0) | `Cell (0,0, key 0) was NOT visited` | PASS |
| T19 | Boundary | `11` ثم `2 1` ثم `2 1` | نفس الخلية | `The new cell is the same as the current one , nothing changed` | PASS |
| T20 | Boundary | `7` | فحص السعة | `[BST] size = 24 , empty = no , full = no` (السعة 2500) | PASS |
| T21 | Invalid | `input_5_invalid.txt` → `abc` | رسالة خطأ ورجوع للمنيو | `[INPUT ERROR] "abc" is not a valid option. Please enter 0-11.` | PASS |
| T22 | Invalid | `99` | خيار غير موجود | `[INPUT ERROR] Option 99 does not exist. Please enter 0-11.` | PASS |
| T23 | Invalid | `11` ثم `2 1` ثم `1 1` | رفض المفتاح المكرر | `... is already in the record , duplicate rejected` | PASS |
| T24 | Invalid | `11` ثم `2 1` ثم `0 0` | رفض الحيطة | `... a record cannot move into a wall` | PASS |
| T25 | Invalid | `11` ثم `-3 -3` | إحداثيات خارج المتاهة | `Both cells must be inside the maze (7x9)` | PASS |
| T26 | Integration | `2` → `4` → `5` → `11` → `10` → `7` | سجل واحد متسق في كل الهياكل | `List size = BST size = visited cells` بعد كل خطوة | PASS |
| T27 | Algorithm | `input_2_dfs_bfs.txt` | DFS أول حل / BFS أقصر مسار | 16 خلية ضد 12 خلية | PASS |
| T28 | Algorithm | `input_3_no_solution.txt` | لا يوجد حل | `No solution ... 26 خلية , 7 dead ends` | PASS |

**النتيجة النهائية:** 28 / 28 PASS — مفيش حالة واحدة أدت لخروج غير متوقع أو رسالة غامضة.

---

## Scenarios beyond CRUD

1. **Backtracking** — DFS يوصل طريق مسدود ويرجع: `[DFS] Dead end at (1,3) -> backtracking.`
2. **Unsolvable maze** — المتاهة 3: `No solution` بعد 26 خلية و7 طرق مسدودة.
3. **DFS vs BFS** — نفس المتاهة: 16 خلية (أول حل) ضد 12 خلية (أقصر مسار).
4. **Record maintenance** — تحديث/حذف خلية في السجل والشجرة مع بقاء العدّادات متساوية.
