#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

void showLines(const vector<string>& lines) {
    if (lines.empty()) {
        cout << "Файл пуст." << endl;
        return;
    }
    int num = 1;
    for (vector<string>::const_iterator it = lines.begin(); it != lines.end(); ++it, ++num) {
        cout << num << ": " << *it << endl;
    }
}

int main() {
    vector<string> lines;
    string fileName;
    string line;

    cout << "Введите имя файла: ";
    getline(cin, fileName);

    ifstream in(fileName);
    if (!in) {
        cerr << "Не удалось открыть файл. Будет создан новый файл при сохранении." << endl;
    } else {
        while (getline(in, line)) {
            lines.push_back(line);
        }
        in.close();
        cout << "Файл загружен. Количество строк: " << lines.size() << endl;
    }

    int choice = -1;
    while (choice != 0) {
        cout << endl <<"~~~ МЕНЮ РЕДАКТОРА ~~~" << endl;
        cout << "1. Показать все строки" << endl;
        cout << "2. Изменить строку" << endl;
        cout << "3. Удалить строку" << endl;
        cout << "4. Вставить новую строку" << endl;
        cout << "5. Сохранить изменения в файл" << endl;
        cout << "0. Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                showLines(lines);
                break;

            case 2: {
                if (lines.empty()) {
                    cout << "Нет строк для редактирования." << endl;
                    break;
                }
                showLines(lines);
                int num;
                cout << "Введите номер строки для изменения: ";
                cin >> num;
                cin.ignore();
                if (num >= 1 && num <= static_cast<int>(lines.size())) {
                    cout << "Введите новый текст: ";
                    getline(cin, line);
                    vector<string>::iterator it = lines.begin();
                    advance(it, num - 1);
                    *it = line;
                    cout << "Строка изменена." << endl;
                } else {
                    cout << "Неверный номер строки." << endl;
                }
                break;
            }

            case 3: {
                if (lines.empty()) {
                    cout << "Нет строк для удаления." << endl;
                    break;
                }
                showLines(lines);
                int num;
                cout << "Введите номер строки для удаления: ";
                cin >> num;
                cin.ignore();
                if (num >= 1 && num <= static_cast<int>(lines.size())) {
                    vector<string>::iterator it = lines.begin();
                    advance(it, num - 1);
                    lines.erase(it);
                    cout << "Строка удалена." << endl;
                } else {
                    cout << "Неверный номер строки."<< endl;
                }
                break;
            }

            case 4: {
                int pos;
                cout << "Введите позицию для вставки (0 - в начало, " 
                     << lines.size() << " - в конец): ";
                cin >> pos;
                cin.ignore();
                if (pos < 0 || pos > static_cast<int>(lines.size())) {
                    cout << "Недопустимая позиция." << endl;
                    break;
                }
                cout << "Введите текст новой строки: ";
                getline(cin, line);
                vector<string>::iterator it = lines.begin();
                advance(it, pos);
                lines.insert(it, line);
                cout << "Строка вставлена." << endl;
                break;
            }

            case 5: {
                ofstream out(fileName);
                if (!out) {
                    cerr << "Ошибка при открытии файла для записи." << endl;
                    break;
                }
                for (vector<string>::iterator it = lines.begin(); it != lines.end(); ++it) {
                    out << *it;
                    if (it + 1 != lines.end()) {
                        out << endl;
                    }
                }
                out.close();
                cout << "Изменения сохранены в файл \"" << fileName << "\"." << endl;
                break;
            }

            case 0:
                cout << "Выход из редактора." << endl;
                break;

            default:
                cout << "Неверный пункт меню. Попробуйте снова." << endl;
                break;
        }
    }

    return 0;
}