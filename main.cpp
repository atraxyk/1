#include <windows.h>
#include <commdlg.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#pragma comment(lib, "Comdlg32.lib")

using Matrix = std::vector<std::vector<double>>;

std::vector<std::string> parseCSVLine(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, ',')) {
        fields.push_back(field);
    }
    return fields;
}

bool readCSV(const std::string& fileName, Matrix& data) {
    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл.\n";
        return false;
    }
    std::string line;
    if (!std::getline(file, line)) {
        std::cout << "Файл пустой.\n";
        return false;
    }
    std::vector<std::string> header = parseCSVLine(line);
    std::string required[4] = {
        "SepalLengthCm",
        "SepalWidthCm",
        "PetalLengthCm",
        "PetalWidthCm"
    };
    std::vector<int> indices;
    for (int i = 0; i < 4; i++) {
        bool found = false;
        for (int j = 0; j < (int)header.size(); j++) {
            if (header[j] == required[i]) {
                indices.push_back(j);
                found = true;
                break;
            }
        }
        if (!found) {
            std::cout << "В CSV отсутствует столбец: " << required[i] << '\n';
            return false;
        }
    }
    int lineNumber = 1;

    while (std::getline(file, line)) {
        lineNumber++;
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> fields = parseCSVLine(line);
        std::vector<double> row;
        for (int i = 0; i < 4; i++) {
            if (indices[i] >= (int)fields.size()) {
                std::cout << "Ошибка в строке " << lineNumber << ": недостаточно столбцов.\n";
                return false;
            }
            double number;
            std::stringstream numberStream(fields[indices[i]]);
            if (!(numberStream >> number)) {
                std::cout << "Ошибка чтения числа в строке " << lineNumber << ".\n";
                return false;
            }
            row.push_back(number);
        }
        data.push_back(row);
    }
    if (data.empty()) {
        std::cout << "В файле нет данных.\n";
        return false;
    }
    return true;
}

Matrix transpose(const Matrix& a) {
    if (a.empty()) {
        return Matrix();
    }

    int rows = (int)a.size();
    int cols = (int)a[0].size();

    Matrix result(cols, std::vector<double>(rows));

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = a[i][j];
        }
    }

    return result;
}

// Проверка возможности умножения двух матриц.
bool canMultiply(const Matrix& a, const Matrix& b) {
    if (a.empty() || b.empty()) {
        return false;
    }

    if (a[0].empty() || b[0].empty()) {
        return false;
    }

    return (int)a[0].size() == (int)b.size();
}

// Умножение матриц.
Matrix multiply(const Matrix& a, const Matrix& b) {
    if (!canMultiply(a, b)) {
        return Matrix();
    }

    int rowsA = (int)a.size();
    int colsA = (int)a[0].size();
    int colsB = (int)b[0].size();

    Matrix result(rowsA, std::vector<double>(colsB, 0.0));

    for (int i = 0; i < rowsA; i++) {
        for (int k = 0; k < colsA; k++) {
            for (int j = 0; j < colsB; j++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    return result;
}

// Вывод матрицы в консоль.
void printMatrix(const Matrix& matrix) {
    for (int i = 0; i < (int)matrix.size(); i++) {
        for (int j = 0; j < (int)matrix[i].size(); j++) {
            std::cout << matrix[i][j] << '\t';
        }

        std::cout << '\n';
    }
}

// Открытие окна выбора CSV-файла.
bool selectCSVFile(char fileName[MAX_PATH]) {
    OPENFILENAMEA dialog = {};

    dialog.lStructSize = sizeof(dialog);
    dialog.lpstrFile = fileName;
    dialog.nMaxFile = MAX_PATH;
    dialog.lpstrFilter = "CSV files (*.csv)\0*.csv\0All files (*.*)\0*.*\0";
    dialog.nFilterIndex = 1;
    dialog.lpstrTitle = "Select CSV file";
    dialog.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
    dialog.lpstrDefExt = "csv";

    return GetOpenFileNameA(&dialog);
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    char fileName[MAX_PATH] = "";

    std::cout << "Выберите CSV-файл с данными Iris.\n";

    if (!selectCSVFile(fileName)) {
        std::cout << "Файл не выбран. Программа завершена.\n";
        std::cout << "Нажмите Enter для выхода...";
        std::cin.get();
        return 0;
    }

    Matrix x;

    if (!readCSV(fileName, x)) {
        std::cout << "Нажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    Matrix xt = transpose(x);

    if (!canMultiply(xt, x)) {
        std::cout << "Невозможно выполнить умножение матриц.\n";
        std::cout << "Нажмите Enter для выхода...";
        std::cin.get();
        return 1;
    }

    Matrix product = multiply(xt, x);

    std::cout << std::fixed << std::setprecision(10);

    std::cout << "\nРазмер исходной матрицы X: "
              << x.size() << " x " << x[0].size() << "\n";

    std::cout << "\nТранспонированная матрица X^T ("
              << xt.size() << " x " << xt[0].size() << "):\n";
    printMatrix(xt);

    std::cout << "\nПроизведение X^T * X ("
              << product.size() << " x " << product[0].size() << "):\n";
    printMatrix(product);

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.get();

    return 0;
}
