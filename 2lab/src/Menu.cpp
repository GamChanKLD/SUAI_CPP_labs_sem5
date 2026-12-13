#include "Menu.h"
#include "Exceptions.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

using namespace std;

// ---------- Конструкторы и деструктор ----------

Menu::Menu() : list_(), textProcessor_() {
    cout << "[MENU] Вызван конструктор без параметров" << endl;
}

Menu::Menu(int capacity) : list_(capacity), textProcessor_() {
    cout << "[MENU] Вызван конструктор с параметрами (вместимость списка: " << capacity << ")" << endl;
}

Menu::Menu(const Menu& other) : list_(other.list_), textProcessor_(other.textProcessor_) {
    cout << "[MENU] Вызван конструктор копирования" << endl;
}

Menu::~Menu() {
    cout << "[MENU] Вызван деструктор" << endl;
}

// ---------- Главный цикл ----------

void Menu::run() {
    int choice = -1;
    while (choice != 0) {
        printMainMenu();
        try {
            choice = readInt("Ваш выбор: ");
            switch (choice) {
                case 1: showAll(); break;
                case 2: addToEnd(); break;
                case 3: insertAtPosition(); break;
                case 4: editNote(); break;
                case 5: removeNote(); break;
                case 6: sortNotes(); break;
                case 7: findBySurname(); break;
                case 8: processTextFile(); break;
                case 9: copyDemo(); break;
                case 0: cout << "Завершение работы" << endl; break;
                default: cout << "Нет такого пункта меню" << endl;
            }
        } catch (const NoteException& e) {
            // после ошибки программа продолжает работу и снова показывает меню
            cout << "\nИсключение: " << e.what() << endl;
        }
    }
}

void Menu::printMainMenu() {
    cout << "\n========== МЕНЮ ==========\n"
         << "1. Показать все записи\n"
         << "2. Добавить запись в конец списка\n"
         << "3. Вставить запись на заданную позицию\n"
         << "4. Редактировать запись\n"
         << "5. Удалить запись\n"
         << "6. Упорядочить по первым трём цифрам телефона\n"
         << "7. Найти человека по фамилии\n"
         << "8. Обработать текстовый файл (цифры словами, предложения с новой строки)\n"
         << "9. Показать работу конструктора копирования списка\n"
         << "0. Выход\n";
}

// ---------- Пункты меню ----------

void Menu::showAll() const {
    cout << "\n" << list_;
}

void Menu::addToEnd() {
    Note note;
    readNote(note);
    list_ += note;
    cout << "Запись добавлена" << endl;
}

void Menu::insertAtPosition() {
    int maxNumber = list_.getSize() + 1;
    int index = readIndex("Позиция новой записи (от 1 до " + to_string(maxNumber) + "): ", maxNumber);
    Note note;
    readNote(note);
    list_.insert(index, note);
    cout << "Запись вставлена" << endl;
}

void Menu::editNote() {
    if (list_.isEmpty()) throw EmptyListException();
    showAll();
    int index = readIndex("Номер редактируемой записи: ", list_.getSize());
    Note& note = list_[index];

    cout << "\nРедактируется: " << note << "\n"
         << "1. Фамилия\n"
         << "2. Имя\n"
         << "3. Номер телефона\n"
         << "4. Дата рождения\n"
         << "5. Все поля\n"
         << "0. Отмена\n";

    switch (readInt("Что изменить: ")) {
        case 1: note.setSurname(readWord("Новая фамилия: ")); break;
        case 2: note.setName(readWord("Новое имя: ")); break;
        case 3: note.setPhone(readWord("Новый номер телефона: ")); break;
        case 4: {
            istringstream input(readLine("Новая дата (день месяц год через пробел): "));
            int day, month, year;
            string extra;
            if (!(input >> day >> month >> year) || (input >> extra)) {
                throw InvalidInputException("дата рождения должна состоять из трёх чисел");
            }
            note.setBirthday(day, month, year);
            break;
        }
        case 5: readNote(note); break;
        case 0: cout << "Изменения отменены" << endl; return;
        default: cout << "Нет такого пункта меню" << endl; return;
    }
    cout << "Запись изменена: " << note << endl;
}

void Menu::removeNote() {
    if (list_.isEmpty()) throw EmptyListException();
    showAll();
    int index = readIndex("Номер удаляемой записи: ", list_.getSize());
    list_.remove(index);
    cout << "Запись удалена" << endl;
}

void Menu::sortNotes() {
    list_.sortByPhonePrefix();
    cout << "Записи упорядочены:\n" << list_;
}

void Menu::findBySurname() const {
    if (list_.isEmpty()) throw EmptyListException();
    string surname = readWord("Фамилия для поиска: ");
    if (surname.empty()) throw EmptyFieldException("Фамилия");

    // выводим всех однофамильцев
    int index = list_.findBySurname(surname);
    if (index < 0) {
        cout << "Человек с фамилией \"" << surname << "\" не найден" << endl;
        return;
    }
    while (index >= 0) {
        cout << list_[index] << endl;
        index = list_.findBySurname(surname, index + 1);
    }
}

// ---------- Обработка текста (файловые и строковые потоки) ----------

void Menu::processTextFile() {
    string fileName = readLine("Имя файла с текстом: ");
    if (fileName.empty()) throw EmptyFieldException("Имя файла");

    textProcessor_.loadFromFile(fileName);
    cout << "\nИсходный текст прочитан (символов: " << textProcessor_.getSource().size() << ")" << endl;

    textProcessor_.process();
    cout << "\nТекст после обработки (предложений: " << textProcessor_.getSentenceCount() << "):\n"
         << "--------------------------------------------------------------" << endl;
    cout << textProcessor_;
    cout << "--------------------------------------------------------------" << endl;

    if (readInt("Сохранить результат в файл? (1 - да, 0 - нет): ") == 1) {
        string outName = readLine("Имя файла для результата: ");
        if (outName.empty()) throw EmptyFieldException("Имя файла");
        textProcessor_.saveToFile(outName);
        cout << "Результат сохранён в файл \"" << outName << "\"" << endl;
    }
}

// ---------- Демонстрация конструктора копирования ----------

void Menu::copyDemo() const {
    if (list_.isEmpty()) throw EmptyListException();
    cout << "\n--- Создание копии списка (конструктор копирования) ---" << endl;
    NoteList copy(list_);   // глубокая копия: для каждой записи вызывается конструктор копирования Note
    cout << "\nКопия содержит записей: " << copy.getSize() << "\n" << copy;
    cout << "--- Конец демонстрации: сейчас будет вызван деструктор копии ---" << endl;
}

// ---------- Ввод ----------

string Menu::readLine(const string& prompt) {
    cout << prompt;
    string line;
    // если поток ввода закрыт, продолжать работу нельзя (иначе меню зациклится)
    if (!getline(cin, line)) throw runtime_error("поток ввода закрыт");
    return line;
}

// Читает строку, в которой должно быть не более одного слова
string Menu::readWord(const string& prompt) {
    istringstream input(readLine(prompt));
    string word, extra;
    input >> word;
    if (input >> extra) throw InvalidInputException("нужно ввести одно слово без пробелов");
    return word;   // пустое значение проверяется в методах set
}

int Menu::readInt(const string& prompt) {
    istringstream input(readLine(prompt));
    int value;
    string extra;
    if (!(input >> value) || (input >> extra)) {
        throw InvalidInputException("ожидалось одно целое число");
    }
    return value;
}

// Ввод записи с помощью перегруженной операции >>
void Menu::readNote(Note& note) {
    try {
        cin >> note;
    } catch (const InvalidInputException&) {
        throw;   // операция >> уже очистила строку ввода
    } catch (const NoteException&) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');   // убираем остаток строки
}

int Menu::readIndex(const string& prompt, int maxNumber) const {
    int number = readInt(prompt);
    if (number < 1 || number > maxNumber) {
        throw IndexOutOfRangeException(number, list_.getSize());
    }
    return number - 1;
}
