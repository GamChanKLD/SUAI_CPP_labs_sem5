#ifndef TEXTPROCESSOR_H
#define TEXTPROCESSOR_H

#include <iostream>
#include <string>

// Обработка текста с использованием файловых и строковых потоков.
// Задача (вариант 14): считать текст из файла, заменить цифры 0..9 словами
// ("ноль", "один", ..., "девять") и вывести каждое предложение с новой строки.
class TextProcessor {
private:
    std::string source_;   // исходный текст, прочитанный из файла (или заданный строкой)
    std::string result_;   // текст после обработки
    int sentences_;        // количество предложений в результате

    // Нормализует пробельные символы: любые последовательности пробелов,
    // табуляций и переводов строк заменяются одним пробелом
    static std::string normalizeSpaces(const std::string& text);

    // Слово, которым заменяется цифра '0'..'9'
    static const char* digitToWord(char digit);

    // Заменяет цифры словами и разбивает текст на предложения (каждое с новой строки)
    static void replaceAndSplit(const std::string& text, std::string& result, int& sentences);

public:
    // Конструкторы и деструктор (каждый вызов сопровождается сообщением)
    TextProcessor();
    explicit TextProcessor(const std::string& text);
    TextProcessor(const TextProcessor& other);
    ~TextProcessor();

    TextProcessor& operator=(const TextProcessor& other);

    // Методы просмотра (get)
    const std::string& getSource() const;
    const std::string& getResult() const;
    int getSentenceCount() const;
    bool isEmpty() const;
    bool isProcessed() const;

    // Методы установки (set)
    void setSource(const std::string& text);   // пустая строка недопустима
    void setResult(const std::string& result);
    void clear();

    // Файловые потоки: чтение исходного текста из файла и запись результата в файл
    void loadFromFile(const std::string& fileName);
    void saveToFile(const std::string& fileName) const;

    // Основная обработка: замена цифр словами и разбиение на предложения
    void process();

    // Перегруженная операция вставки: выводит результат обработки
    friend std::ostream& operator<<(std::ostream& os, const TextProcessor& processor);
};

#endif
