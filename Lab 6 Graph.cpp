#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <windows.h>
using namespace std;

class Graph {
private:
    int n;  
    vector<vector<int>> adjMatrix;
    vector<vector<int>> adjList;   

    bool validVertex(int v) const {
        return v >= 1 && v <= n;
    }

public:
    Graph(int vertices = 0) {
        setVertexCount(vertices);
    }

    void setVertexCount(int vertices) {
        if (vertices < 0) vertices = 0;
        n = vertices;
        adjMatrix.assign(n, vector<int>(n, 0));
        adjList.assign(n, vector<int>());
    }

    int getVertexCount() const {
        return n;
    }

    void addEdge(int u, int v) {
        if (!validVertex(u) || !validVertex(v)) {
            cout << "Помилка: некоректні номери вершин.\n";
            return;
        }
        if (u == v) {
            cout << "Попередження: петлі (u = v) не додаються.\n";
            return;
        }

        int a = u - 1;
        int b = v - 1;

        if (adjMatrix[a][b] == 1) {
            cout << "Ребро між вершинами " << u << " і " << v << " вже існує.\n";
            return;
        }

        adjMatrix[a][b] = 1;
        adjMatrix[b][a] = 1;

        adjList[a].push_back(v);
        adjList[b].push_back(u);

        cout << "Ребро (" << u << ", " << v << ") додано.\n";
    }

    void removeEdge(int u, int v) {
        if (!validVertex(u) || !validVertex(v)) {
            cout << "Помилка: некоректні номери вершин.\n";
            return;
        }
        int a = u - 1;
        int b = v - 1;

        if (adjMatrix[a][b] == 0) {
            cout << "Ребро між вершинами " << u << " і " << v << " відсутнє.\n";
            return;
        }

        adjMatrix[a][b] = 0;
        adjMatrix[b][a] = 0;

        auto eraseFromList = [](vector<int>& lst, int val) {
            lst.erase(remove(lst.begin(), lst.end(), val), lst.end());
            };
        eraseFromList(adjList[a], v);
        eraseFromList(adjList[b], u);

        cout << "Ребро (" << u << ", " << v << ") видалено.\n";
    }

    void printAdjMatrix() const {
        if (n == 0) {
            cout << "Граф порожній (немає вершин).\n";
            return;
        }

        cout << "Матриця суміжності (" << n << " x " << n << "):\n  ";
        for (int j = 1; j <= n; ++j) {
            cout << j << " ";
        }
        cout << "\n";

        for (int i = 0; i < n; ++i) {
            cout << i + 1 << " ";
            for (int j = 0; j < n; ++j) {
                cout << adjMatrix[i][j] << " ";
            }
            cout << "\n";
        }
    }

    void printAdjList() const {
        if (n == 0) {
            cout << "Граф порожній (немає вершин).\n";
            return;
        }

        cout << "Списки суміжності:\n";
        for (int i = 0; i < n; ++i) {
            cout << (i + 1) << ": ";
            vector<int> neighbors = adjList[i];
            sort(neighbors.begin(), neighbors.end());
            for (int v : neighbors) {
                cout << v << " ";
            }
            cout << "\n";
        }
    }

    void bfs(int start) const {
        if (!validVertex(start)) {
            cout << "Помилка: некоректний номер вершини.\n";
            return;
        }
        if (n == 0) {
            cout << "Граф порожній.\n";
            return;
        }

        vector<bool> visited(n, false);
        queue<int> q;

        int s = start - 1;
        visited[s] = true;
        q.push(s);

        cout << "Порядок обходу в ширину, починаючи з вершини " << start << ": ";

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            cout << (u + 1) << " ";

            vector<int> neighbors = adjList[u];
            sort(neighbors.begin(), neighbors.end());
            for (int v : neighbors) {
                int idx = v - 1;
                if (!visited[idx]) {
                    visited[idx] = true;
                    q.push(idx);
                }
            }
        }
        cout << "\n";
    }

    void dfsUtil(int u, vector<bool>& visited) const {
        visited[u] = true;
        cout << (u + 1) << " ";

        vector<int> neighbors = adjList[u];
        sort(neighbors.begin(), neighbors.end());
        for (int v : neighbors) {
            int idx = v - 1;
            if (!visited[idx]) {
                dfsUtil(idx, visited);
            }
        }
    }

    void dfs(int start) const {
        if (!validVertex(start)) {
            cout << "Помилка: некоректний номер вершини.\n";
            return;
        }
        if (n == 0) {
            cout << "Граф порожній.\n";
            return;
        }

        vector<bool> visited(n, false);
        cout << "Порядок обходу в глибину, починаючи з вершини " << start << ": ";
        dfsUtil(start - 1, visited);
        cout << "\n";
    }

    void buildSpanningTree(int start) const {
        if (!validVertex(start)) {
            cout << "Помилка: некоректний номер вершини.\n";
            return;
        }
        if (n == 0) {
            cout << "Граф порожній.\n";
            return;
        }

        vector<bool> visited(n, false);
        vector<int> parent(n, -1);
        queue<int> q;

        int s = start - 1;
        visited[s] = true;
        q.push(s);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            vector<int> neighbors = adjList[u];
            sort(neighbors.begin(), neighbors.end());
            for (int v : neighbors) {
                int idx = v - 1;
                if (!visited[idx]) {
                    visited[idx] = true;
                    parent[idx] = u;
                    q.push(idx);
                }
            }
        }

        cout << "Кістякове дерево (ребра), побудоване з вершини " << start << ":\n";
        bool hasEdges = false;
        for (int i = 0; i < n; ++i) {
            if (parent[i] != -1) {
                cout << (parent[i] + 1) << " - " << (i + 1) << "\n";
                hasEdges = true;
            }
        }

        if (!hasEdges) {
            cout << "Кістякове дерево відсутнє (або в графі лише одна вершина, або вершина ізольована).\n";
        }
    }
};

void menu() {
    Graph g;
    int choice;

    while (true) {
        cout << "\n===== МЕНЮ ГРАФА =====\n";
        cout << "1. Задати кількість вершин (очистити граф)\n";
        cout << "2. Додати ребро\n";
        cout << "3. Видалити ребро\n";
        cout << "4. Вивести матрицю суміжності\n";
        cout << "5. Вивести списки суміжності\n";
        cout << "6. Пошук у ширину\n";
        cout << "7. Пошук у глибину\n";
        cout << "8. Побудувати кістякове дерево\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";

        if (!(cin >> choice)) {
            cout << "Помилка вводу. Завершення роботи.\n";
            break;
        }

        if (choice == 0) {
            cout << "Завершення роботи програми.\n";
            break;
        }

        switch (choice) {
        case 1: {
            int n;
            cout << "Введіть кількість вершин графа: ";
            cin >> n;
            g.setVertexCount(n);
            cout << "Граф перебудовано. Кількість вершин: " << g.getVertexCount() << "\n";
            break;
        }
        case 2: {
            int u, v;
            cout << "Введіть дві вершини (u v) для додавання ребра: ";
            cin >> u >> v;
            g.addEdge(u, v);
            break;
        }
        case 3: {
            int u, v;
            cout << "Введіть дві вершини (u v) для видалення ребра: ";
            cin >> u >> v;
            g.removeEdge(u, v);
            break;
        }
        case 4: {
            g.printAdjMatrix();
            break;
        }
        case 5: {
            g.printAdjList();
            break;
        }
        case 6: {
            int start;
            cout << "Введіть стартову вершину: ";
            cin >> start;
            g.bfs(start);
            break;
        }
        case 7: {
            int start;
            cout << "Введіть стартову вершину: ";
            cin >> start;
            g.dfs(start);
            break;
        }
        case 8: {
            int start;
            cout << "Введіть стартову вершину для кістякового дерева: ";
            cin >> start;
            g.buildSpanningTree(start);
            break;
        }
        default:
            cout << "Невірний вибір. Спробуйте ще раз.\n";
        }
    }
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    menu();
    return 0;
}
