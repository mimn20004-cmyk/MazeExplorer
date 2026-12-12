CS212 — مشروع #81 : Maze Exploration Console
برنامج Console بـ ++C بيستكشف متاهة ثنائية الأبعاد (2D Grid)، وفيه 4 هياكل بيانات معمولين بإيدينا
من الأول:

الهيكل	الملف
Stack	Stack.h
Queue	Queue.h
Linked List	LinkedList.h
Binary Search Tree (BST)	BST.h
وبيستخدم خوارزميتين للبحث عن الطريق: DFS (بحث بالعمق) و BFS (بحث بالعرض).

إحنا عايزينه يعمل إيه؟ كل هيكل يشتغل في الشغل اللي هو أصلح له، ونفهم المتاهة بتتستكشف إزاي، ونسجّل كل خلية
البرنامج زارها، ونحاول نوصل من البداية للنهاية لو فيه طريق أصلًا.

خد بالك: الهياكل كلها معمولة بإيدينا بـ Arrays و Pointers، مفيش std::stack ولا std::queue ولا
std::list ولا std::map ولا أي شجرة جاهزة.

الكود مكتوب بنفس أسلوب الشكاشن: struct ودوال حرّة (مفيش class ولا this->)، أسماء lowerCamelCase،
وتعليقات إنجليزي قصيرة زي //create a link.

1. الفولدرات شكلها إيه
text

CS212_MazeExplorer/
├── README.md                  الملف ده
├── Source_Code/               main.cpp + 7 ملفات هيدر
├── Report/                    project_report.pdf (إنجليزي) + project_report_ar.pdf (عربي)
├── Screenshots/               صور تشغيل البرنامج
└── Tests/                     حالات الاختبار وملفات الإدخال
2. تجهيز المشروع (Setup)
محتاج إيه؟ أي مُصرِّف ++C عادي (g++ 5+ أو Visual Studio 2015+ أو Clang) — مفيش أي مكتبة برا ولا
حاجة تتنصّب: المشروع كله ملفات .cpp و .h على بعضها.

نزّل/افتح فولدر CS212_MazeExplorer/ (أو git clone <repo>).
الكود كله جوه Source_Code/ — الـ 8 ملفات كفاية لوحدهم، مفيش ملف بيتنصّب ولا DLL.
خلّي Tests/ و Screenshots/ جنب Source_Code/ (بس عشان ترجع للاختبارات والصور).
3. بتصرفه إزاي (Compile)
من الـ command line:

Bash

cd Source_Code
g++ -std=c++17 -Wall -Wextra -o MazeExplorer main.cpp
وبيتصرف كمان على -std=c++11 و -std=c++98 من غير أي تحذير على -Wall -Wextra.

على Visual Studio:

File → New → Project → Empty Project (C++).
ضيف main.cpp + الـ 7 ملفات .h اللي في Source_Code/.
Build → Build Solution وبعدها Ctrl + F5.
⚠️ مهم جدًا: الملفات مفيهاش include guards (ده شرط في المشروع)، فترتيب الـ include إجباري وهو
جاهز في أول main.cpp:
BST.h → Stack.h → Queue.h → LinkedList.h → Maze.h → DFS.h → BFS.h

4. بتشغّله إزاي (Run)
Bash

cd Source_Code
./MazeExplorer          # على ويندوز: MazeExplorer.exe
البرنامج بيطلّع القائمة ويستنى منك رقم من 0 لـ 11، ويفضل شغّال لحد ما تختار 0.

5. أول حاجة تعملها (30 ثانية)
جرّب السلسلة دي بالترتيب — كل سطر اختيار، والأرقام اللي تحته بتتكتب كل واحد في سطر:

تكتب	بيحصل إيه	اللي هيطلعلك بالظبط
1	يرسم المتاهة 7×9	S البداية · E النهاية · # حيطة
2	DFS بالـ Stack	[DFS] Visited cells = 24 , dead ends = 1 , path length = 16 cells.
4	سجل الزيارات (Linked List)	[LIST] Visited cells in order (total 24)
5 ثم 1 ثم 1	تدوّر عن خلية بالـ BST	[BST] Cell (row 1, column 1, key 10) was VISITED during the exploration.
11 ثم 2 ثم 1 ثم 1 ثم 2	تعدّل سجل خلية	Record moved from (2,1, key 19) to (1,2, key 11) وبعدها List size = 24 , BST size = 24
10 ثم 1 ثم 2	تحذف خلية	Cell (1,2, key 11) removed from the list = yes , removed from the BST = yes. وبعدها List size = 23 , BST size = 23
3	BFS بالـ Queue (بيبدأ سجل جديد)	[BFS] Visited cells = 23 , path length = 12 cells.
0	تخرج	البرنامج بيقفل بأمان
خد بالك: أي تشغيل لـ DFS أو BFS بيمسح السجل القديم ويبدأ واحد جديد، فالأرقام بتتحسب من الأول.
الأرقام دي هي نفسها اللي في Tests/input_*.txt (مثلًا input_1_crud.txt = 1 → 2 → 4 → 5 1 1 → 7 → 0).

ولو دخلت حاجة غلط (abc أو رقم بره المدى) البرنامج بيطلّع [INPUT ERROR] وبيرجعك للقائمة، مش بيقفل.

6. مين عمل إيه في المشروع
#	الملف	العضو	جواه إيه
1	Stack.h	M1	push · pop · peek · isStackEmpty · stackSize · resetStack — مصفوفة ثابتة و top
2	Queue.h	M2	enqueue · dequeue · getFront · isQueueEmpty · queueSize · resetQueue — مصفوفة دائرية و front / rear
3	LinkedList.h	M3	insertAtEnd · deleteByKey · updateByKey · searchList · displayList · listSize · isListEmpty · clearList
4	BST.h	M4	struct cell و calculateKey و insertTree · deleteTree (3 حالات) · searchTree · findCell · inorder / preorder / postorder · treeSize · isTreeEmpty · isTreeFull · clearTree
5	Maze.h	M5	الشبكة والرموز و getNeighbors · markVisited · markPath · recordCell · searchVisited · resetMaze · loadMaze (3 متاهات)
6	DFS.h	M1	runDFS (بالرجوع) · buildDFSPath · printDFSPath · resetDFS
7	BFS.h	M2	runBFS (أقصر مسار) · buildBFSPath · printBFSPath · resetBFS
8	main.cpp	M5	displayMenu · readInt · handleDFS · handleBFS · handleSearch · handleRemove · handleUpdate · handleLoad · main
7. الهياكل وليه اخترناها بالظبط
الهيكل	بيشتغل في إيه عندنا	ليه هو أنسب حاجة
Stack	بيخزّن الخلايا اللي لسه هتتستكشف في DFS	شغال LIFO: آخر خلية دخلت هي أول واحدة نرجع لها، وده اللي بيخلّينا نرجع (Backtracking) لما نلاقي طريق مسدود
Queue	بيخزّن الخلايا اللي مستنية دورها في BFS	شغال FIFO: بيمشي في المتاهة مستوى ورا مستوى، وده اللي بيضمن إننا نلاقي أقصر طريق في متاهة مفيهاش أوزان
Linked List	بتحتفظ بسجل الخلايا اللي البرنامج زارها بترتيب الزيارة	عدد الخلايا اللي هتتزار مش معروف مقدّمًا وبيتغير، والقائمة بتسمح نضيف ونحذف عدد متغير ونحافظ على الترتيب
Binary Search Tree (BST)	تدوّر عن خلية بالمفتاح cellKey، وتعرض الخلايا مرتبة بالمفتاح	البحث والإضافة والحذف متوسطهم O(log n) لو الشجرة متوازنة، والمرور Inorder بيطلّع العناصر مرتبة بالمفتاح
حاجة مهمة: حجم الشجرة (treeSize) بيرجع في O(1) لأنه بيقرأ عدّاد محفوظ (treeCount) بيتحدّث مع كل
إضافة أو حذف — مش بيلف على العقد.

8. مفتاح الخلية الموحّد (cellKey)
كل خلية ليها مفتاح واحد بنحسبه بالمعادلة دي:

text

cellKey = row * numberOfColumns + column        // zero based
ترقيم الصفوف والأعمدة بيبدأ من الصفر (Zero-Based).
المفتاح بيتحسب جوه دالة calculateKey() اللي في BST.h.
كل حتة في المشروع (السجل، الشجرة، البحث، الحذف، التعديل) بتستخدم نفس المفتاح، فكلنا بنتكلم نفس اللغة.
مثال: في متاهة 7×9 → الخلية (1,1) مفتاحها 1*9 + 1 = 10، والخلية (6,7) مفتاحها 6*9 + 7 = 61.

9. القائمة (Menu)
text

+-------------------------------------------------------------+
|      CS212 - PROJECT #81 : MAZE EXPLORATION CONSOLE         |
+-------------------------------------------------------------+
|  1. Display Maze                                            |
|  2. Run DFS                                                 |
|  3. Run BFS                                                 |
|  4. Display Visited Cells (Linked List)                     |
|  5. Search for Cell Using BST                               |
|  6. Display BST Traversals                                  |
|  7. Structure Status (size, peek, front)                    |
|  8. Reset Maze Exploration                                  |
|  9. Load a Maze  (1 small / 2 big / 3 no solution)          |
| 10. Remove a Visited Cell (List + BST)                      |
| 11. Update a Visited Cell Record                            |
|  0. Exit                                                    |
+-------------------------------------------------------------+
الاختيار	بيعمل إيه
1	يرسم المتاهة الحالية
2	يشغّل DFS
3	يشغّل BFS
4	يعرض الخلايا اللي اتزارت والمسجّلة في الـ Linked List
5	يدوّر عن خلية بالـ BST
6	يعرض مرور الشجرة: Inorder و Preorder و Postorder
7	يعرض حالة الهياكل: الحجم و peek و front
8	يعمل Reset لاستكشاف المتاهة
9	يحمّل متاهة: صغيرة (7×9) / كبيرة (15×21) / مش ليها حل
10	يحذف خلية من السجل في الـ Linked List والـ BST مع بعض
11	يعدّل سجل خلية موجودة
0	يخرج من البرنامج
بعد كل اختيار القائمة بترجع تطلع تاني، وده شغال لحد ما تختار 0.

10. رموز المتاهة وشكلها
الرمز	معناه
#	حيطة — مينفعش تعدي منها
.	خلية فاضية عادي تمشي فيها
S	البداية
E	النهاية
v	خلية البرنامج زارها
*	خلية في المسار النهائي
البرنامج بيبص على الجيران في 4 اتجاهات بس: فوق · تحت · شمال · يمين.

المتاهة الافتراضية الأولى 7 صفوف × 9 أعمدة:

text

     012345678
  0  #########
  1  #S......#
  2  #.#####.#
  3  #.#...#.#
  4  #.#.#.#.#
  5  #...#...#
  6  #######E#
11. أرقام من تشغيل حقيقي (المتاهات التلاتة)
text

[DFS] Dead end at (1,3) -> backtracking.
[DFS] Visited cells = 24 , dead ends = 1 , path length = 16 cells.

[BFS] Visited cells = 23 , path length = 12 cells.        <- أقصر مسار
المتاهة (اختيار 9)	DFS	BFS
1 — صغيرة 7×9	24 خلية · مسار 16	23 خلية · مسار 12
2 — كبيرة 15×21	87 خلية · مسار 79	163 خلية · مسار 31
3 — مش ليها حل	No solution · 26 خلية · 7 طرق مسدودة	No solution
12. حاجات المشروع بيعملها غير الـ CRUD
الرجوع (Backtracking) — DFS بيخش طريق مسدود ويرجع بفضل الـ Stack:
[DFS] Dead end at (1,3) -> backtracking.
متاهة مش ليها حل — المتاهة 3 نهايتها مقفولة → No solution من غير أي كراش.
نفس المتاهة، خوارزميتين — DFS بيوصل بمسار 16، و BFS بيوصل بمسار 12 (الأقصر).
صيانة السجل — الاختيار 11 بيعدّل سجل خلية (القائمة بتتحدث في مكانها والشجرة بتحذف وتضيف) والعدد
بيفضل زي ما هو، والاختيار 10 بيحذف من الهيكلين مع بعض، والاختيار 7 بيثبت إن
List size = BST size = visited cells.
13. التعقيد (Big-O)
العملية	المتوسط	الأسوأ
push / pop / peek	O(1)	O(1)
enqueue / dequeue / getFront	O(1)	O(1)
insertAtEnd / searchList / deleteByKey	O(n)	O(n)
insertTree / searchTree / deleteTree	O(log n)	O(n)
inorder / preorder / postorder	O(n)	O(n)
runDFS / runBFS	O(V + E)	O(V + E)
treeSize	O(1)	O(1)
حاجة وحشة حصلت فعلًا: ترتيب تسجيل DFS غالبًا طالع (بينزل عمود ورا عمود)، فالشجرة بتميل — 24 عقدة طلع
ارتفاعها 11 (المفروض ≈ 5) و87 عقدة طلع ارتفاعها 25 (المفروض ≈ 7)، يعني البحث بقى قريب من O(n)
مش O(log n). الحل: شجرة متوازنة (AVL) أو نخلط ترتيب الإدخال.

14. الاختبارات
كل حالات الاختبار مكتوبة في 
test_cases.md
: 28 حالة (Normal / Empty / Boundary / Invalid /
Integration / Algorithm) وفيها Input و Expected و Actual و Result — و28/28 PASS. وملفات الإدخال جاهزة
في نفس الفولدر:

Bash

cd Source_Code
./MazeExplorer < ../Tests/input_1_crud.txt        # CRUD كامل
./MazeExplorer < ../Tests/input_5_invalid.txt     # إدخال غلط
أو اكتب إنت أي سلسلة بإيدك: printf '6\n2\n4\n0\n' | ./MazeExplorer.

15. الخلاصة
المشروع ده بيجمع الهياكل الأساسية وخوارزميات البحث في برنامج واحد شغال: الـ Stack في DFS، والـ Queue
في BFS، والـ Linked List والـ BST في تسجيل الخلايا اللي اتزارت والبحث عنها والتحكم في بياناتها.
الهدف الحقيقي إننا نفهم كل Data Structure بتشتغل إزاي ونعملها بإيدينا، ونقارن DFS و BFS وهما بيستكشفوا نفس
المتاهة.

16. الفريق
العضو	الاسم	ID	Section	شغلته
M1	---	---	---	Stack.h و DFS.h
M2	---	---	---	Queue.h و BFS.h
M3	---	---	---	LinkedList.h
M4	---	---	---	BST.h
M5	---	---	---	Maze.h و main.cpp ودمج الشغل