#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "Set.h"

using namespace std;

// --- Обработка одной команды ---
void processSet(Set& s) {
    cout << "===== Меню работы с SET =====\n"
        << "Команды:\n"
        << "  SETADD <val>       - добавить элемент\n"
        << "  SETDEL <i>       - удалить элемент\n"
        << "  SET_AT <i>       - Проверка, является ли элемент частью множества\n"
        << "  PRINT            - вывести SET\n"
        << "  EXIT             - выход в главное меню\n"
        << "==============================================\n";
    
    string line;
    while (true) {
        cout << "> ";
        getline(cin, line);
        stringstream ss(line);
        string cmd; ss >> cmd;

        if (cmd == "SETADD") {
            string v; ss >> v;
            s.add(v);
        }

        else if (cmd == "SETDEL") {
            string v; ss >> v;
            s.del(v);
        }

        else if (cmd == "PRINT") {
            s.print();
        }

        else if (cmd == "SET_AT") {
            string v; ss >> v;
            if (s.set_at(v)) cout << "yes" << endl;
            else cout << "no" << endl;
        }

        else if (cmd == "EXIT") {
            cout << "Выход из программы.\n";
            break;
        }

        else {
            cout << "Неизвестная команда: " << cmd << endl;
        }
    }
}


int main() {
    setlocale(0, "");

    while (true) {
        int choice;
        cout << "1 - set\n2 - genom_z\n0 - exit\n";
        cin >> choice;
        if (choice == 1) {
            Set cat;
            processSet(cat);

        }

        else if (choice == 2) {
            string gen1, gen2;
            cin >> gen1 >> gen2;

            Set setGen2; // множество пар второго генома

            // формируем множество пар второго генома
            for (size_t i = 0; i + 1 < gen2.size(); i++) {
                setGen2.add(gen2.substr(i, 2)); //извлекает подстроку из строки, начиная с
                //указанной позиции и заканчивая определённым количеством символов
            }

            int closeness = 0; //степень близости первого генома ко второму

            // считаем степень близости
            for (size_t i = 0; i + 1 < gen1.size(); i++) {
                if (setGen2.set_at(gen1.substr(i, 2))) {
                    closeness++;
                }
            }

            cout << closeness << endl;

            cout << "Proverka:" << endl;
            setGen2.print();
        }
        else if (choice == 0) {
            cout << "Выход из программы.\n";
            exit(0);
        }
        else {
            cout << "Неверный выбор.\n";
        }
    }
    return 0;
}
