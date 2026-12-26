#include <iostream>
#include <string>
#include <sstream>
#include <windows.h>
#include <cstdlib>

using namespace std;

const int MAX = 5;
const int MAX_SIZE = 50;
const int H = 20;
const int W = 78;

// ================= STRUCTURES =================

struct Delivery {
    int id;
    string customer;
    int destination;
    string items[3];
    int quantity[3];
    int itemCount;
};

struct Node {
    Delivery data;
    Node* next;
};

struct Tree {
    Delivery data;
    Tree* left;
    Tree* right;
};

// ================= CLASS =================

class DeliverySystem {

private:

    string locations[MAX];
    int graph[MAX][MAX];

    // Circular Queue
    Delivery q[MAX_SIZE];
    int front, rear, count;

    // Stack
    int stack[MAX_SIZE];
    int top;

    // Linked List
    Node* head;

    // BST
    Tree* root;

    int nextID;

    // Map coordinates
    int X[MAX];
    int Y[MAX];

    // ================= BASIC FUNCTIONS =================

    void color(int c) {
        SetConsoleTextAttribute(
            GetStdHandle(STD_OUTPUT_HANDLE), c
        );
    }

    void clear() {
        system("cls");
    }

    void setPos(int x, int y) {
        COORD p;
        p.X = (SHORT)x;
        p.Y = (SHORT)y;

        SetConsoleCursorPosition(
            GetStdHandle(STD_OUTPUT_HANDLE), p
        );
    }

    void line() {
        color(11);
        cout << "\n====================================================\n";
        color(7);
    }

    void pauseScreen() {
        cout << "\nPress Enter to continue...";
        string s;
        getline(cin, s);
    }

    void header(string title) {
        clear();
        color(11);
        line();
        cout << "             " << title << "\n";
        line();
        color(7);
    }

    // ================= INPUT VALIDATION =================

    int input(string message, int low, int high) {

        int value;
        string s;
        char extra;

        while (true) {

            cout << message;
            getline(cin, s);

            stringstream ss(s);

            if (ss >> value && !(ss >> extra)) {

                if (value >= low && value <= high)
                    return value;
            }

            color(12);
            cout << "Invalid input! Try again.\n";
            color(7);
        }
    }

    string getText(string message) {

        string s;

        while (true) {

            cout << message;
            getline(cin, s);

            if (s.find_first_not_of(" \t") != string::npos)
                return s;

            color(12);
            cout << "Input cannot be empty!\n";
            color(7);
        }
    }

    // ================= INITIALIZATION =================

    void initialize() {

        locations[0] = "Office";
        locations[1] = "University";
        locations[2] = "Hospital";
        locations[3] = "Mall";
        locations[4] = "Station";

        int temp[MAX][MAX] = {
            {0,4,0,0,7},
            {4,0,2,5,0},
            {0,2,0,2,0},
            {0,5,2,0,3},
            {7,0,0,3,0}
        };

        for (int i = 0; i < MAX; i++)
            for (int j = 0; j < MAX; j++)
                graph[i][j] = temp[i][j];

        X[0] = 4;  Y[0] = 3;
        X[1] = 33; Y[1] = 3;
        X[2] = 62; Y[2] = 3;
        X[3] = 62; Y[3] = 16;
        X[4] = 33; Y[4] = 16;
    }

    void showLocations() {

        cout << "\nAVAILABLE LOCATIONS\n";

        for (int i = 0; i < MAX; i++)
            cout << i + 1 << ". " << locations[i] << "\n";
    }

    // ================= PRODUCT MODULE =================

    void addProducts(Delivery &d) {

        cout << "\nHow many products? (1-3): ";

        d.itemCount = input("", 1, 3);

        for (int i = 0; i < d.itemCount; i++) {

            cout << "\nProduct " << i + 1 << "\n";

            d.items[i] = getText("Product Name: ");

            d.quantity[i] = input(
                "Quantity: ", 1, 10000
            );
        }

        color(10);
        cout << "\nProducts added successfully!\n";
        color(7);
    }

    void showProducts(Delivery d) {

        cout << "\nProducts:\n";

        for (int i = 0; i < d.itemCount; i++) {

            cout << "  " << i + 1 << ". "
                 << d.items[i]
                 << " | Quantity: "
                 << d.quantity[i] << "\n";
        }
    }

    // ================= QUEUE =================

    void addDelivery() {

        header("ADD NEW DELIVERY");

        if (count == MAX_SIZE) {
            cout << "\nDelivery Queue is Full!\n";
            return;
        }

        Delivery d;

        d.id = nextID++;

        d.customer = getText("\nCustomer Name: ");

        showLocations();

        d.destination = input(
            "\nSelect Destination: ", 1, MAX
        ) - 1;

        addProducts(d);

        // Enqueue

        rear = (rear + 1) % MAX_SIZE;

        q[rear] = d;

        count++;

        color(10);

        cout << "\nDelivery Added Successfully!\n";
        cout << "Delivery ID: " << d.id << "\n";

        color(7);
    }

    void pendingDeliveries() {

        header("PENDING DELIVERIES");

        if (count == 0) {
            cout << "\nNo Pending Deliveries!\n";
            return;
        }

        for (int i = 0; i < count; i++) {

            int index = (front + i) % MAX_SIZE;

            line();

            cout << "Delivery ID: " << q[index].id;

            cout << "\nCustomer: " << q[index].customer;

            cout << "\nDestination: "
                 << locations[q[index].destination];

            showProducts(q[index]);
        }
    }

    // ================= STACK =================

    void push(int distance) {

        if (top < MAX_SIZE - 1) {
            stack[++top] = distance;
        }
        else {

            for (int i = 0; i < MAX_SIZE - 1; i++)
                stack[i] = stack[i + 1];

            stack[top] = distance;
        }
    }

    void showStack() {

        header("ROUTE HISTORY - STACK");

        if (top == -1) {
            cout << "\nNo Route History!\n";
            return;
        }

        cout << "\nLatest Route First (LIFO):\n";

        for (int i = top; i >= 0; i--)
            cout << "\n" << stack[i] << " KM";

        cout << "\n";
    }

    // ================= LINKED LIST =================

    void addHistory(Delivery d) {

        Node* n = new Node;

        n->data = d;
        n->next = head;

        head = n;
    }

    void showHistory() {

        header("COMPLETED DELIVERIES");

        Node* temp = head;

        if (temp == NULL) {
            cout << "\nNo Completed Deliveries!\n";
            return;
        }

        while (temp != NULL) {

            line();

            cout << "Delivery ID: " << temp->data.id;

            cout << "\nCustomer: " << temp->data.customer;

            cout << "\nDestination: "
                 << locations[temp->data.destination];

            showProducts(temp->data);

            temp = temp->next;
        }
    }

    // ================= BST =================

    Tree* insert(Tree* r, Delivery d) {

        if (r == NULL) {

            Tree* n = new Tree;

            n->data = d;
            n->left = NULL;
            n->right = NULL;

            return n;
        }

        if (d.id < r->data.id)
            r->left = insert(r->left, d);
        else
            r->right = insert(r->right, d);

        return r;
    }

    void searchDelivery() {

        header("SEARCH DELIVERY - BST");

        if (root == NULL) {
            cout << "\nNo Records Available!\n";
            return;
        }

        int key = input("\nEnter Delivery ID: ", 1, 1000000);

        Tree* temp = root;

        while (temp != NULL) {

            if (temp->data.id == key) {

                color(10);
                cout << "\nDelivery Found!\n";
                color(7);

                cout << "Customer: " << temp->data.customer;

                cout << "\nDestination: "
                     << locations[temp->data.destination];

                showProducts(temp->data);

                return;
            }

            if (key < temp->data.id)
                temp = temp->left;
            else
                temp = temp->right;
        }

        color(12);
        cout << "\nDelivery Not Found!\n";
        color(7);
    }

    void inorder(Tree* r) {

        if (r == NULL)
            return;

        inorder(r->left);

        cout << "\nID: " << r->data.id
             << " | Customer: " << r->data.customer;

        inorder(r->right);
    }

    void showBST() {

        header("BST DELIVERY RECORDS");

        if (root == NULL) {
            cout << "\nBST is Empty!\n";
            return;
        }

        cout << "\nInorder Traversal:\n";

        inorder(root);

        cout << "\n";
    }

    // ================= MAP DRAWING =================

    void drawRoad(
        char map[][W],
        int x1, int y1,
        int x2, int y2,
        char symbol
    ) {

        int dx = abs(x2 - x1);
        int dy = abs(y2 - y1);

        int sx = (x1 < x2) ? 1 : -1;
        int sy = (y1 < y2) ? 1 : -1;

        int error = dx - dy;

        while (true) {

            if (x1 >= 0 && x1 < W &&
                y1 >= 0 && y1 < H) {

                map[y1][x1] = symbol;
            }

            if (x1 == x2 && y1 == y2)
                break;

            int e2 = 2 * error;

            if (e2 > -dy) {
                error -= dy;
                x1 += sx;
            }

            if (e2 < dx) {
                error += dx;
                y1 += sy;
            }
        }
    }

    void putText(
        char map[][W],
        int x, int y,
        string s
    ) {

        for (int i = 0; i < (int)s.length(); i++) {

            if (x + i >= 0 && x + i < W &&
                y >= 0 && y < H) {

                map[y][x + i] = s[i];
            }
        }
    }

    void buildMap(
        char map[][W],
        int path[],
        int n
    ) {

        // Clear map

        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++)
                map[y][x] = ' ';

        // Draw all roads

        for (int i = 0; i < MAX; i++) {

            for (int j = i + 1; j < MAX; j++) {

                if (graph[i][j] > 0) {

                    drawRoad(
                        map,
                        X[i], Y[i],
                        X[j], Y[j],
                        '.'
                    );
                }
            }
        }

        // Highlight shortest path

        for (int i = n - 1; i > 0; i--) {

            drawRoad(
                map,
                X[path[i]], Y[path[i]],
                X[path[i - 1]], Y[path[i - 1]],
                '*'
            );
        }

        // Distance labels

        putText(map, 14, 1, "4 KM");
        putText(map, 43, 1, "2 KM");
        putText(map, 65, 9, "2 KM");
        putText(map, 43, 17, "3 KM");
        putText(map, 11, 10, "7 KM");
        putText(map, 44, 10, "5 KM");

        // Location names

        putText(map, 6, 3, "OFFICE");
        putText(map, 35, 3, "UNI");
        putText(map, 64, 3, "HOSP");
        putText(map, 64, 16, "MALL");
        putText(map, 35, 16, "STATION");

        // Location markers

        for (int i = 0; i < MAX; i++)
            map[Y[i]][X[i]] = 'O';
    }

    void displayMap(char map[][W]) {

        for (int y = 0; y < H; y++) {

            for (int x = 0; x < W; x++) {

                if (map[y][x] == '*')
                    color(10);

                else if (map[y][x] == 'O')
                    color(11);

                else if (map[y][x] == '.')
                    color(8);

                else
                    color(7);

                cout << map[y][x];
            }

            cout << "\n";
        }

        color(7);
    }

    // ================= TRUCK ANIMATION =================

    void animateTruck(
        int path[],
        int n,
        int distance
    ) {

        char map[H][W];

        buildMap(map, path, n);

        clear();

        color(11);

        line();

        cout << "              LIVE DELIVERY NAVIGATION\n";

        line();

        color(14);

        cout << "\nShortest Route: ";

        for (int i = n - 1; i >= 0; i--) {

            cout << locations[path[i]];

            if (i > 0)
                cout << " ---> ";
        }

        cout << "\nTotal Distance: " << distance << " KM\n";

        color(10);
        cout << "\n* Shortest Path  ";

        color(8);
        cout << ". Other Roads  ";

        color(14);
        cout << "@ Moving Truck\n\n";

        color(7);

        // Map starts at console row 10

        const int MAP_START = 10;

        displayMap(map);

        HANDLE console = GetStdHandle(
            STD_OUTPUT_HANDLE
        );

        CONSOLE_CURSOR_INFO oldInfo, newInfo;

        GetConsoleCursorInfo(console, &oldInfo);

        newInfo = oldInfo;
        newInfo.bVisible = FALSE;

        SetConsoleCursorInfo(console, &newInfo);

        int currentX = X[path[n - 1]];
        int currentY = Y[path[n - 1]];

        // Starting point

        setPos(currentX, MAP_START + currentY);

        color(14);
        cout << "@";

        // Move through every route segment

        for (int i = n - 1; i > 0; i--) {

            int from = path[i];
            int to = path[i - 1];

            int x1 = X[from];
            int y1 = Y[from];

            int x2 = X[to];
            int y2 = Y[to];

            int dx = abs(x2 - x1);
            int dy = abs(y2 - y1);

            int steps = (dx > dy) ? dx : dy;

            setPos(0, 7);

            color(14);

            cout << "Moving: "
                 << locations[from]
                 << " ---> "
                 << locations[to]
                 << "                         ";

            color(7);

            if (steps == 0)
                continue;

            for (int j = 1; j <= steps; j++) {

                int nx = x1 + (x2 - x1) * j / steps;
                int ny = y1 + (y2 - y1) * j / steps;

                // Restore previous map character

                setPos(currentX, MAP_START + currentY);

                color(10);
                cout << map[currentY][currentX];

                // Draw moving truck

                setPos(nx, MAP_START + ny);

                color(14);
                cout << "@";

                currentX = nx;
                currentY = ny;

                Sleep(40);
            }

            // Arrival message

            setPos(0, 8);

            color(10);

            cout << "Reached Location: "
                 << locations[to]
                 << "                              ";

            Sleep(500);
        }

        // Final destination

        setPos(0, 8);

        color(10);

        cout << "DESTINATION REACHED SUCCESSFULLY!";

        setPos(0, MAP_START + H + 1);

        line();

        color(10);

        cout << "\nDelivery Route Completed!\n";

        cout << "Final Location: "
             << locations[path[0]] << "\n";

        cout << "Total Distance: "
             << distance << " KM\n";

        color(7);

        SetConsoleCursorInfo(console, &oldInfo);
    }

    // ================= PROGRESS BAR =================

    void progressBar() {

        cout << "\n\nDelivery Progress:\n[";

        color(10);

        for (int i = 0; i < 30; i++) {

            cout << "#";
            Sleep(30);
        }

        cout << "] 100%\n";

        color(7);
    }

    // ================= DIJKSTRA =================

    bool shortestPath(int source, int destination) {

        int dist[MAX];
        int parent[MAX];

        bool visited[MAX] = {false};

        for (int i = 0; i < MAX; i++) {

            dist[i] = 9999;
            parent[i] = -1;
        }

        dist[source] = 0;

        // Dijkstra algorithm

        for (int i = 0; i < MAX; i++) {

            int u = -1;

            for (int j = 0; j < MAX; j++) {

                if (!visited[j] &&
                    (u == -1 || dist[j] < dist[u])) {

                    u = j;
                }
            }

            if (u == -1 || dist[u] == 9999)
                break;

            visited[u] = true;

            for (int v = 0; v < MAX; v++) {

                if (graph[u][v] > 0 &&
                    dist[u] + graph[u][v] < dist[v]) {

                    dist[v] = dist[u] + graph[u][v];

                    parent[v] = u;
                }
            }
        }

        if (dist[destination] == 9999) {

            cout << "\nNo route available!\n";

            return false;
        }

        // Build shortest path

        int path[MAX];
        int n = 0;

        for (int i = destination; i != -1; i = parent[i])
            path[n++] = i;

        // Display route

        clear();

        color(11);

        line();

        cout << "               SHORTEST ROUTE FOUND\n";

        line();

        color(10);

        for (int i = n - 1; i >= 0; i--) {

            cout << locations[path[i]];

            if (i > 0)
                cout << " ---> ";
        }

        color(14);

        cout << "\n\nTotal Distance: "
             << dist[destination] << " KM\n";

        color(7);

        Sleep(700);

        // Animate complete map and truck

        animateTruck(path, n, dist[destination]);

        // Save route in Stack

        push(dist[destination]);

        return true;
    }

    // ================= PROCESS DELIVERY =================

    void processDelivery() {

        header("PROCESS DELIVERY");

        if (count == 0) {

            cout << "\nQueue is Empty!\n";

            return;
        }

        Delivery d = q[front];

        cout << "\nDelivery ID: " << d.id;

        cout << "\nCustomer: " << d.customer;

        cout << "\nDestination: "
             << locations[d.destination] << "\n";

        showProducts(d);

        showLocations();

        int source = input(
            "\nStarting Location: ", 1, MAX
        ) - 1;

        cout << "\nFinding Shortest Route...\n";

        Sleep(500);

        if (shortestPath(source, d.destination)) {

            // Remove from Queue

            front = (front + 1) % MAX_SIZE;

            count--;

            // Add to Linked List

            addHistory(d);

            // Add to BST

            root = insert(root, d);

            // Delivery progress

            progressBar();

            color(10);

            line();

            cout << "             DELIVERY COMPLETED!\n";

            cout << "Customer: " << d.customer << "\n";

            cout << "Delivery ID: " << d.id << "\n";

            line();

            color(7);
        }
    }

    // ================= MEMORY CLEANUP =================

    void deleteList() {

        while (head != NULL) {

            Node* temp = head;

            head = head->next;

            delete temp;
        }
    }

    void deleteTree(Tree* r) {

        if (r == NULL)
            return;

        deleteTree(r->left);
        deleteTree(r->right);

        delete r;
    }

    // ================= WELCOME ANIMATION =================

    void welcome() {

        clear();

        color(11);

        line();

        cout << "          DELIVERY ROUTE OPTIMIZATION\n";
        cout << "                    SYSTEM\n";

        line();

        color(14);

        cout << "\n              DELIVERY TRUCK\n\n";

        cout << "          _____________\n";
        cout << "     ____| DELIVERY   |____\n";
        cout << "    |    |   SYSTEM   |    |\n";
        cout << "    |____|____________|____|\n";
        cout << "       O              O\n";

        color(10);

        cout << "\nInitializing System...\n\n";

        cout << "[";

        for (int i = 0; i < 30; i++) {

            cout << "#";
            Sleep(25);
        }

        cout << "] 100%\n";

        color(10);

        cout << "\nSYSTEM READY!\n";

        color(7);

        Sleep(800);
    }

public:

    // ================= CONSTRUCTOR =================

    DeliverySystem() {

        front = 0;
        rear = -1;
        count = 0;

        top = -1;

        head = NULL;
        root = NULL;

        nextID = 1;

        initialize();
    }

    // ================= DESTRUCTOR =================

    ~DeliverySystem() {

        deleteList();

        deleteTree(root);
    }

    // ================= MAIN MENU =================

    void menu() {

        welcome();

        int choice;

        do {

            header("DELIVERY ROUTE OPTIMIZATION SYSTEM");

            color(14);

            cout << "\n 1. Show Locations";

            cout << "\n 2. Find Shortest Route";

            cout << "\n 3. Add New Delivery";

            cout << "\n 4. Show Pending Deliveries";

            cout << "\n 5. Process Delivery";

            cout << "\n 6. Completed Deliveries";

            cout << "\n 7. Search Delivery (BST)";

            cout << "\n 8. Route History (Stack)";

            cout << "\n 9. Display BST";

            cout << "\n 10. Exit";

            color(11);

            line();

            color(7);

            choice = input("\nEnter Your Choice: ", 1, 10);

            switch (choice) {

                case 1:

                    header("AVAILABLE LOCATIONS");

                    showLocations();

                    break;

                case 2: {

                    header("FIND SHORTEST ROUTE");

                    showLocations();

                    int s = input(
                        "\nStarting Location: ", 1, MAX
                    );

                    int d = input(
                        "Destination: ", 1, MAX
                    );

                    shortestPath(s - 1, d - 1);

                    break;
                }

                case 3:

                    addDelivery();

                    break;

                case 4:

                    pendingDeliveries();

                    break;

                case 5:

                    processDelivery();

                    break;

                case 6:

                    showHistory();

                    break;

                case 7:

                    searchDelivery();

                    break;

                case 8:

                    showStack();

                    break;

                case 9:

                    showBST();

                    break;

                case 10:

                    header("THANK YOU");

                    color(10);

                    cout << "\nSystem Closed Successfully!\n";

                    color(7);

                    break;
            }

            if (choice != 10)
                pauseScreen();

        } while (choice != 10);
    }
};

// ================= MAIN FUNCTION =================

int main() {

    DeliverySystem obj;

    obj.menu();

    return 0;
}

