#include <iostream>
#include <vector>
#include <iomanip>
#include <algorithm>

using namespace std;

//  а) Рекурсивный поиск максимума массива 
int findMaxRecursive(const vector<int>& arr, int index, int& maxIndex, int currentMax = INT_MIN) {
    static int callCount = 0;
    callCount++;
    cout << "Рекурсивный вызов поиска максимума #" << callCount
        << ": index=" << index << ", currentMax=" << currentMax << endl;

    if (index == arr.size()) {
        return currentMax;
    }

    if (arr[index] > currentMax) {
        currentMax = arr[index];
        maxIndex = index;
        cout << "  Обновлен максимум: arr[" << index << "] = " << currentMax << endl;
    }

    return findMaxRecursive(arr, index + 1, maxIndex, currentMax);
}

void taskA() {
    cout << endl << " Рекурсивный поиск максимума массива " << endl;

    vector<int> arr = { 3, 7, 2, 9, 1, 4, 8, 5 };
    cout << "Массив: ";
    for (int num : arr) cout << num << " ";
    cout << endl;

    int maxIndex = -1;
    int maxValue = findMaxRecursive(arr, 0, maxIndex);

    cout << endl << "Результат:" << endl;
    cout << "Максимальный элемент: " << maxValue << endl;
    cout << "Его индекс: " << maxIndex << endl;
}

//  Ханойские башни 
void hanoi(int n, char from, char to, char aux, int& moveCount) {
    static int callCount = 0;
    callCount++;
    cout << "Рекурсивный вызов Ханой " << callCount
        << ": n=" << n << ", from=" << from << ", to=" << to << ", aux=" << aux << endl;

    if (n == 1) {
        moveCount++;
        cout << "  Перемещение " << moveCount << ": диск 1 с " << from << " на " << to << endl;
        return;
    }

    hanoi(n - 1, from, aux, to, moveCount);
    moveCount++;
    cout << "  Перемещение " << moveCount << ": диск " << n << " с " << from << " на " << to << endl;
    hanoi(n - 1, aux, to, from, moveCount);
}

void taskB() {
    cout << endl << ": Ханойские башни " << endl;

    int n;
    cout << "Введите кол-во дисков: ";
    cin >> n;

    int moveCount = 0;
    hanoi(n, 'A', 'C', 'B', moveCount);

    cout << endl << "Всего перемещений: " << moveCount << endl;
}

//  Ход коня 
bool isSafe(int x, int y, int n, const vector<vector<int>>& board) {
    return (x >= 0 && x < n && y >= 0 && y < n && board[x][y] == -1);
}

bool knightTourUtil(int x, int y, int movei, vector<vector<int>>& board,
    int n, const int moveX[], const int moveY[], int& callCount) {
    callCount++;
    cout << "Рекурсивный вызов коня " << callCount
        << ": x=" << x << ", y=" << y << ", move=" << movei << endl;

    if (movei == n * n) {
        return true;
    }

    for (int k = 0; k < 8; k++) {
        int next_x = x + moveX[k];
        int next_y = y + moveY[k];

        if (isSafe(next_x, next_y, n, board)) {
            board[next_x][next_y] = movei;

            // Промежуточный вывод
            if (movei % 5 == 0) {
                cout << "  Ход " << movei << ": (" << x << "," << y << ") -> ("
                    << next_x << "," << next_y << ")" << endl;
            }

            if (knightTourUtil(next_x, next_y, movei + 1, board, n, moveX, moveY, callCount)) {
                return true;
            }

            board[next_x][next_y] = -1; // backtracking
        }
    }
    return false;
}

void taskC() {
    cout << endl << " Ход коня " << endl;

    int n, startX, startY;
    cout << "Введите размер доски (n): ";
    cin >> n;
    cout << "Введите начальную позицию коня (строка столбец, от 0 до " << n - 1 << "): ";
    cin >> startX >> startY;

    vector<vector<int>> board(n, vector<int>(n, -1));

    // Возможные ходы коня
    int moveX[8] = { 2, 1, -1, -2, -2, -1, 1, 2 };
    int moveY[8] = { 1, 2, 2, 1, -1, -2, -2, -1 };

    board[startX][startY] = 0;
    int callCount = 0;

    if (knightTourUtil(startX, startY, 1, board, n, moveX, moveY, callCount)) {
        cout << endl << "Решение найдено" << endl;
        cout << "Матрица номеров ходов:" << endl;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << setw(3) << board[i][j] << " ";
            }
            cout << endl;
        }
        cout << "Всего рекурсивных вызовов: " << callCount << endl;
    }
    else {
        cout << "Решение не найдено" << endl;
    }
}


int main() {
    setlocale(LC_ALL, "Russian");

    int choice;
    do {
        cout << endl << "ЛАБОРАТОРНАЯ РАБОТА 2 " << endl;
        cout << "1. Рекурсивный поиск максимума массива" << endl;
        cout << "2. Ханойские башни" << endl;
        cout << "3. Ход коня" << endl;
        cout << "4. Все задачи по порядку" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите задачу: ";
        cin >> choice;

        switch (choice) {
        case 1:
            taskA();
            break;
        case 2:
            taskB();
            break;
        case 3:
            taskC();
            break;
        case 4:
            taskA();
            taskB();
            taskC();
            break;
        case 0:
            cout << "Выход из программы." << endl;
            break;
        default:
            cout << "Неверный выбор!" << endl;
        }

        if (choice != 0) {
            cout << endl << "Нажмите Enter для продолжения...";
            cin.ignore();
            cin.get();
        }
    } while (choice != 0);

    return 0;
}