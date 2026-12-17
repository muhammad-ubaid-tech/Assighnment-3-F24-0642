// DSA Assignment 3 - University Laboratory Printer Queue
// Roll No: F24-0642  ->  RR = 42, T = 4, U = 2
// Data structures: Queue (linked list), Priority Queue (sorted linked list),
// Deque (doubly linked list), Linear Search, Binary Search.
// No STL containers are used for the DSA parts.

#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// ---------------- Personalized parameters ----------------
const int RR = 42;
const int T_DIGIT = RR / 10;          // T = 4
const int U_DIGIT = RR % 10;          // U = 2
const int N = 8 + (RR % 5);           // N = 10
const string STUDENT_NAME = "Muhammad Ubaid Khan";
const string ROLL_NO = "F24-0642";

// ---------------- Record ----------------
struct Record {
    string id;        // e.g. 4201
    string student;   // student who sends the print job
    string document;  // document to print
    int pages;
    int priority;     // 1 = highest, 3 = normal
};

string twoDigit(int x) { return (x < 10 ? "0" : "") + to_string(x); }

int priorityOf(int k) { return ((k * (U_DIGIT + 2) + T_DIGIT) % 3) + 1; }

Record original[N];   // the N generated records
Record vipRecord;

void generateRecords() {
    string names[10] = {STUDENT_NAME, "Ali Raza", "Hina Malik", "Usman Tariq", "Sana Gul",
                        "Bilal Ahmed", "Maryam Khan", "Hamza Shah", "Ayesha Noor", "Zain Abbas"};
    string docs[10] = {"DSA Assignment 3", "OS Lab Report", "COAL Notes", "Maths Assignment",
                       "Project Poster", "Agile Slides", "Database Lab", "Thesis Draft",
                       "Resume", "Physics Lab Sheet"};
    int pages[10] = {12, 8, 15, 5, 1, 20, 10, 30, 2, 6};
    for (int k = 1; k <= N; k++) {
        Record &r = original[k - 1];
        r.id = to_string(RR) + twoDigit(k);
        r.student = names[k - 1];
        r.document = docs[k - 1];
        r.pages = pages[k - 1];
        r.priority = priorityOf(k);
    }
    vipRecord.id = to_string(RR) + "99";
    vipRecord.student = "Head of Department (VIP)";
    vipRecord.document = "Exam Question Paper";
    vipRecord.pages = 4;
    vipRecord.priority = 1;
}

void printRecord(const Record &r) {
    cout << "[" << r.id << " | " << r.student << " | " << r.document << " | "
         << r.pages << " pages | P" << r.priority << "]";
}

// ---------------- Banner ----------------
void banner() {
    time_t now = time(0);
    tm *lt = localtime(&now);
    char d[32], t[32];
    strftime(d, sizeof(d), "%d-%m-%Y", lt);
    strftime(t, sizeof(t), "%H:%M:%S", lt);
    cout << "========================================================\n";
    cout << "              DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                     ASSIGNMENT 3\n\n";
    cout << "Student Name : " << STUDENT_NAME << "\n";
    cout << "Roll Number  : " << ROLL_NO << "\n";
    cout << "Date         : " << d << "\n";
    cout << "Time         : " << t << "\n\n";
    cout << "========================================================\n";
}

// =====================================================
// PART 1: QUEUE USING A SINGLY LINKED LIST (FIFO)
// =====================================================
struct QNode { Record data; QNode *next; };

class LinkedQueue {
    QNode *head, *tail;
    int count;
public:
    LinkedQueue() : head(0), tail(0), count(0) {}
    bool isEmpty() { return head == 0; }
    int size() { return count; }
    void enqueue(const Record &r) {
        QNode *n = new QNode{r, 0};
        if (tail == 0) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }
    bool dequeue(Record &out) {
        if (isEmpty()) return false;
        QNode *n = head;
        out = n->data;
        head = head->next;
        if (head == 0) tail = 0;
        delete n;
        count--;
        return true;
    }
    bool front(Record &out) { if (isEmpty()) return false; out = head->data; return true; }
    bool rear(Record &out) { if (isEmpty()) return false; out = tail->data; return true; }
    void display() {
        if (isEmpty()) { cout << "  Queue is EMPTY\n"; return; }
        cout << "  FRONT -> ";
        for (QNode *p = head; p; p = p->next) { cout << p->data.id; if (p->next) cout << " -> "; }
        cout << " <- REAR   (size = " << count << ")\n";
    }
    void displayFull() {
        for (QNode *p = head; p; p = p->next) { cout << "  "; printRecord(p->data); cout << "\n"; }
        cout << "  Size = " << count << "\n";
    }
};

void showFrontRearSize(LinkedQueue &q) {
    Record f, r;
    if (q.front(f)) { cout << "  Front record : "; printRecord(f); cout << "\n"; }
    else cout << "  Front record : none (queue empty)\n";
    if (q.rear(r)) { cout << "  Rear record  : "; printRecord(r); cout << "\n"; }
    else cout << "  Rear record  : none (queue empty)\n";
    cout << "  Queue size   : " << q.size() << "\n";
}

void part1() {
    cout << "\n------ PART 1: QUEUE USING LINKED LIST (FIFO) ------\n";
    LinkedQueue q;
    cout << "\nStep 1: Enqueue all " << N << " records in original order\n";
    for (int i = 0; i < N; i++) { q.enqueue(original[i]); cout << "  enqueue(" << original[i].id << ")\n"; }
    cout << "\nStep 2: Complete queue\n";
    q.displayFull();
    q.display();
    cout << "\nStep 3: Dequeue first three records one at a time\n";
    for (int i = 1; i <= 3; i++) {
        Record r;
        q.dequeue(r);
        cout << "\n  Dequeue #" << i << " removed: "; printRecord(r); cout << "\n";
        showFrontRearSize(q);
    }
    cout << "\nStep 4: Remaining queue\n";
    q.display();
    cout << "\nStep 5: Empty the queue, then try dequeue on an empty queue\n";
    while (!q.isEmpty()) { Record r; q.dequeue(r); cout << "  served " << r.id << "\n"; }
    q.display();
    Record r;
    if (!q.dequeue(r)) cout << "  UNDERFLOW: cannot dequeue, the queue is empty.\n";
    cout << "  isEmpty() = " << (q.isEmpty() ? "true" : "false") << "\n";
}

// =====================================================
// PART 2: PRIORITY QUEUE USING SORTED LINKED LIST
// =====================================================
class PriorityQueueLL {
    QNode *head;
public:
    PriorityQueueLL() : head(0) {}
    bool isEmpty() { return head == 0; }
    // Insert AFTER all nodes with priority <= new priority.
    // Equal priority => new node goes behind the older ones (FIFO among equals).
    void insert(const Record &r) {
        QNode *n = new QNode{r, 0};
        if (head == 0 || r.priority < head->data.priority) {
            n->next = head; head = n; return;
        }
        QNode *p = head;
        while (p->next && p->next->data.priority <= r.priority) p = p->next;
        n->next = p->next;
        p->next = n;
    }
    bool removeFirst(Record &out) {
        if (!head) return false;
        QNode *n = head; out = n->data; head = head->next; delete n; return true;
    }
    void display() {
        cout << "  HEAD -> ";
        for (QNode *p = head; p; p = p->next)
            cout << "(" << p->data.id << ", P" << p->data.priority << ") -> ";
        cout << "NULL\n";
    }
};

void part2() {
    cout << "\n------ PART 2: PRIORITY QUEUE (SORTED LINKED LIST) ------\n";
    PriorityQueueLL pq;
    cout << "\nInserting records one by one (queue shown after every insertion):\n";
    for (int i = 0; i < N; i++) {
        cout << "\nInsert " << original[i].id << " (priority " << original[i].priority << ")\n";
        pq.insert(original[i]);
        pq.display();
    }
    cout << "\nServing all records (highest priority first, earlier arrival first among equals):\n";
    int order = 1;
    string serving = "";
    while (!pq.isEmpty()) {
        Record r; pq.removeFirst(r);
        cout << "  " << order << ". Served "; printRecord(r); cout << "\n";
        serving += r.id + (pq.isEmpty() ? "" : ", ");
        order++;
    }
    cout << "\nServing order: " << serving << "\n";
}

// =====================================================
// PART 3: DEQUE USING DOUBLY LINKED LIST
// =====================================================
struct DNode { Record data; DNode *prev, *next; };

class Deque {
    DNode *head, *tail;
    int count;
public:
    Deque() : head(0), tail(0), count(0) {}
    bool isEmpty() { return head == 0; }
    void insertFront(const Record &r) {
        DNode *n = new DNode{r, 0, head};
        if (head) head->prev = n; else tail = n;
        head = n; count++;
    }
    void insertRear(const Record &r) {
        DNode *n = new DNode{r, tail, 0};
        if (tail) tail->next = n; else head = n;
        tail = n; count++;
    }
    bool deleteFront(Record &out) {
        if (!head) return false;
        DNode *n = head; out = n->data;
        head = head->next;
        if (head) head->prev = 0; else tail = 0;
        delete n; count--; return true;
    }
    bool deleteRear(Record &out) {
        if (!tail) return false;
        DNode *n = tail; out = n->data;
        tail = tail->prev;
        if (tail) tail->next = 0; else head = 0;
        delete n; count--; return true;
    }
    void display() {
        cout << "  FRONT <-> ";
        for (DNode *p = head; p; p = p->next) { cout << p->data.id; if (p->next) cout << " <-> "; }
        cout << " <-> REAR   (size = " << count << ")\n";
    }
};

void part3() {
    cout << "\n------ PART 3: DEQUE (DOUBLY LINKED LIST) ------\n";
    Deque d;
    cout << "\nStep 1: insertRear() all original records in arrival order\n";
    for (int i = 0; i < N; i++) {
        d.insertRear(original[i]);
        cout << "\n  insertRear(" << original[i].id << ")\n";
        d.display();
    }
    cout << "\nStep 2: insertFront() the VIP record " << vipRecord.id << "\n";
    d.insertFront(vipRecord);
    d.display();
    Record r;
    cout << "\nStep 3: deleteRear() removes the most recently arrived original record\n";
    d.deleteRear(r);
    cout << "  Removed from rear: " << r.id << "\n";
    d.display();
    cout << "\nStep 4: Extra demonstration of both ends\n";
    d.deleteFront(r);
    cout << "  deleteFront() removed: " << r.id << " (the VIP record)\n";
    d.display();
    d.insertFront(r);
    cout << "  insertFront(" << r.id << ") put the VIP record back at the front\n";
    d.display();
    d.insertRear(original[N - 1]);
    cout << "  insertRear(" << original[N - 1].id << ") put the removed record back at the rear\n";
    d.display();
}

// =====================================================
// PART 4: LINEAR AND BINARY SEARCH
// =====================================================
int linearSearch(Record arr[], int n, const string &key, int &comparisons) {
    comparisons = 0;
    for (int i = 0; i < n; i++) {
        comparisons++;
        if (arr[i].id == key) return i;
    }
    return -1;
}

int binarySearch(Record arr[], int n, const string &key, int &comparisons) {
    comparisons = 0;
    int low = 0, high = n - 1, iteration = 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        comparisons++;                       // one comparison of key with arr[mid]
        cout << "    Iteration " << iteration++ << ": low = " << low << ", mid = " << mid
             << ", high = " << high << "  (arr[mid].id = " << arr[mid].id << ")\n";
        if (arr[mid].id == key) return mid;
        else if (arr[mid].id < key) low = mid + 1;
        else high = mid - 1;
    }
    cout << "    low (" << low << ") > high (" << high << "), search stops.\n";
    return -1;
}

void insertionSortById(Record arr[], int n) {
    for (int i = 1; i < n; i++) {
        Record key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].id > key.id) { arr[j + 1] = arr[j]; j--; }
        arr[j + 1] = key;
    }
}

void part4() {
    cout << "\n------ PART 4: SEARCHING ------\n";
    string existing = to_string(RR) + twoDigit((RR % N) + 1);   // 4203
    string missing = to_string(RR) + "00";                      // 4200
    cout << "Existing SearchID = " << existing << "   MissingID = " << missing << "\n";

    Record arr[N];
    for (int i = 0; i < N; i++) arr[i] = original[i];

    cout << "\nA. LINEAR SEARCH (unsorted array)\n";
    int c;
    int pos = linearSearch(arr, N, existing, c);
    cout << "  Search " << existing << ": " << (pos >= 0 ? "FOUND at index " + to_string(pos) : "NOT FOUND")
         << ", comparisons = " << c << "\n";
    pos = linearSearch(arr, N, missing, c);
    cout << "  Search " << missing << ": " << (pos >= 0 ? "FOUND at index " + to_string(pos) : "NOT FOUND")
         << ", comparisons = " << c << "\n";

    cout << "\nB. BINARY SEARCH (array sorted by record ID)\n";
    insertionSortById(arr, N);
    cout << "  Sorted IDs: ";
    for (int i = 0; i < N; i++) cout << arr[i].id << " ";
    cout << "\n";
    cout << "\n  Search " << existing << ":\n";
    pos = binarySearch(arr, N, existing, c);
    cout << "  Result: " << (pos >= 0 ? "FOUND at index " + to_string(pos) : "NOT FOUND")
         << ", comparisons = " << c << "\n";
    cout << "\n  Search " << missing << ":\n";
    pos = binarySearch(arr, N, missing, c);
    cout << "  Result: " << (pos >= 0 ? "FOUND at index " + to_string(pos) : "NOT FOUND")
         << ", comparisons = " << c << "\n";

    cout << "\nC. Search any ID you want (enter 0 to skip): ";
    string key; cin >> key;
    if (key != "0") {
        pos = linearSearch(arr, N, key, c);
        cout << "  Linear : " << (pos >= 0 ? "FOUND" : "NOT FOUND") << ", comparisons = " << c << "\n";
        cout << "  Binary:\n";
        pos = binarySearch(arr, N, key, c);
        cout << "  Result : " << (pos >= 0 ? "FOUND" : "NOT FOUND") << ", comparisons = " << c << "\n";
    }
}

// =====================================================
// MAIN (menu driven)
// =====================================================
void showParameters() {
    cout << "\nPersonalized parameters (roll number " << ROLL_NO << "):\n";
    cout << "  RR = " << RR << ", T = " << T_DIGIT << ", U = " << U_DIGIT << "\n";
    cout << "  Assigned system : University Laboratory Printer Queue (U = 2)\n";
    cout << "  N = 8 + (RR mod 5) = 8 + " << (RR % 5) << " = " << N << " records\n";
    cout << "  VIP ID = " << vipRecord.id << " (priority 1)\n\n";
    cout << "  Generated records:\n";
    for (int i = 0; i < N; i++) { cout << "   "; printRecord(original[i]); cout << "\n"; }
    cout << "   VIP: "; printRecord(vipRecord); cout << "\n";
}

int main() {
    generateRecords();
    banner();
    int choice;
    do {
        cout << "\n=========== MENU ===========\n";
        cout << "1. Show personalized parameters and records\n";
        cout << "2. Part 1 - Queue (linked list)\n";
        cout << "3. Part 2 - Priority Queue (sorted linked list)\n";
        cout << "4. Part 3 - Deque (doubly linked list)\n";
        cout << "5. Part 4 - Linear and Binary Search\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: showParameters(); break;
            case 2: part1(); break;
            case 3: part2(); break;
            case 4: part3(); break;
            case 5: part4(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice, try again.\n";
        }
    } while (choice != 0);
    return 0;
}