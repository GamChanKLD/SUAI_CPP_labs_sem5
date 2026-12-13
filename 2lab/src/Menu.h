#ifndef MENU_H
#define MENU_H

#include <string>
#include "NoteList.h"
#include "TextProcessor.h"

// Пользовательское меню для работы со списком записей NOTE
// и для обработки текста из файла (файловые и строковые потоки)
class Menu {
private:
    NoteList list_;                 // композиция: меню содержит список записей
    TextProcessor textProcessor_;   // композиция: меню содержит обработчик текста

    // Пункты меню
    void showAll() const;
    void addToEnd();
    void insertAtPosition();
    void editNote();
    void removeNote();
    void sortNotes();
    void findBySurname() const;
    void processTextFile();
    void copyDemo() const;

    // Вспомогательные методы ввода
    static void printMainMenu();
    static std::string readLine(const std::string& prompt);
    static std::string readWord(const std::string& prompt);
    static int readInt(const std::string& prompt);
    static void readNote(Note& note);
    int readIndex(const std::string& prompt, int maxNumber) const;   // номер с 1 -> индекс с 0

public:
    // Конструкторы и деструктор (с выводом сообщений)
    Menu();
    explicit Menu(int capacity);
    Menu(const Menu& other);
    ~Menu();

    void run();   // главный цикл программы
};

#endif
