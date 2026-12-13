#include "TextProcessor.h"
#include "Exceptions.h"
#include <cctype>
#include <fstream>
#include <sstream>

using namespace std;

namespace {
    // Закрывающие символы, которые относятся к только что закончившемуся предложению
    bool isClosingChar(char c) {
        return c == '"' || c == '\'' || c == ')' || c == ']';
    }
}

// ---------- Конструкторы и деструктор ----------

TextProcessor::TextProcessor() : source_(""), result_(""), sentences_(0) {
    cout << "[TEXT] Вызван конструктор без параметров" << endl;
}

TextProcessor::TextProcessor(const string& text) : source_(""), result_(""), sentences_(0) {
    setSource(text);
    cout << "[TEXT] Вызван конструктор с параметрами (символов: " << source_.size() << ")" << endl;
}

TextProcessor::TextProcessor(const TextProcessor& other)
    : source_(other.source_), result_(other.result_), sentences_(other.sentences_) {
    cout << "[TEXT] Вызван конструктор копирования (символов: " << source_.size() << ")" << endl;
}

TextProcessor::~TextProcessor() {
    cout << "[TEXT] Вызван деструктор (символов в результате: " << result_.size() << ")" << endl;
}

TextProcessor& TextProcessor::operator=(const TextProcessor& other) {
    if (this != &other) {
        source_ = other.source_;
        result_ = other.result_;
        sentences_ = other.sentences_;
    }
    return *this;
}

// ---------- get ----------

const string& TextProcessor::getSource() const { return source_; }
const string& TextProcessor::getResult() const { return result_; }
int TextProcessor::getSentenceCount() const { return sentences_; }
bool TextProcessor::isEmpty() const { return source_.empty(); }
bool TextProcessor::isProcessed() const { return !result_.empty(); }

// ---------- set ----------

void TextProcessor::setSource(const string& text) {
    if (text.empty()) throw EmptyTextException("исходный текст не может быть пустым");
    source_ = text;
    result_.clear();
    sentences_ = 0;
}

void TextProcessor::setResult(const string& result) {
    result_ = result;
    sentences_ = 0;
    for (size_t i = 0; i < result_.size(); i++) {
        if (result_[i] == '\n') sentences_++;
    }
}

void TextProcessor::clear() {
    source_.clear();
    result_.clear();
    sentences_ = 0;
}

// ---------- Файловые потоки ----------

void TextProcessor::loadFromFile(const string& fileName) {
    if (fileName.empty()) throw EmptyFieldException("Имя файла");
    ifstream file(fileName.c_str());
    if (!file) {
        throw FileException("не удалось открыть файл \"" + fileName + "\" для чтения");
    }
    ostringstream buffer;
    buffer << file.rdbuf();   // файловый поток -> строковый поток
    if (file.bad()) {
        throw FileException("ошибка чтения файла \"" + fileName + "\"");
    }
    if (buffer.str().empty()) {
        throw EmptyTextException("файл \"" + fileName + "\" пуст");
    }
    setSource(buffer.str());
}

void TextProcessor::saveToFile(const string& fileName) const {
    if (fileName.empty()) throw EmptyFieldException("Имя файла");
    if (result_.empty()) throw EmptyTextException("нет результата обработки для сохранения");
    ofstream file(fileName.c_str());
    if (!file) {
        throw FileException("не удалось открыть файл \"" + fileName + "\" для записи");
    }
    file << result_;
    file.flush();
    if (!file) {
        throw FileException("ошибка записи в файл \"" + fileName + "\"");
    }
}

// ---------- Обработка ----------

void TextProcessor::process() {
    if (source_.empty()) throw EmptyTextException("нечего обрабатывать: исходный текст пуст");
    string normalized = normalizeSpaces(source_);
    if (normalized.empty()) throw EmptyTextException("текст состоит только из пробельных символов");
    result_.clear();
    sentences_ = 0;
    replaceAndSplit(normalized, result_, sentences_);
}

// Файловый/строковый поток: читаем слова, собираем строку с одиночными пробелами
string TextProcessor::normalizeSpaces(const string& text) {
    istringstream input(text);
    string word;
    string normalized;
    while (input >> word) {
        if (!normalized.empty()) normalized += ' ';
        normalized += word;
    }
    return normalized;
}

const char* TextProcessor::digitToWord(char digit) {
    static const char* words[10] = {"ноль", "один", "два", "три", "четыре",
                                    "пять", "шесть", "семь", "восемь", "девять"};
    return words[digit - '0'];
}

void TextProcessor::replaceAndSplit(const string& text, string& result, int& sentences) {
    string sentence;
    size_t i = 0;
    while (i < text.size()) {
        char symbol = text[i];
        // 1) замена цифры словом (слова отделяются пробелами, чтобы текст читался)
        if (symbol >= '0' && symbol <= '9') {
            if (!sentence.empty() && sentence[sentence.size() - 1] != ' ') sentence += ' ';
            sentence += digitToWord(symbol);
            if (i + 1 < text.size()) {
                char next = text[i + 1];
                bool nextIsWordChar = (next >= '0' && next <= '9') ||
                                      (next >= 'A' && next <= 'Z') || (next >= 'a' && next <= 'z') ||
                                      static_cast<unsigned char>(next) >= 0x80;
                if (nextIsWordChar) sentence += ' ';
            }
        } else {
            sentence += symbol;
        }
        // 2) конец предложения: знак . ! ? (с учётом закрывающих кавычек и скобок)
        if (symbol == '.' || symbol == '!' || symbol == '?') {
            size_t j = i + 1;
            while (j < text.size() && isClosingChar(text[j])) {
                sentence += text[j];
                j++;
            }
            result += sentence;   // каждое предложение - с новой строки
            result += '\n';
            sentences++;
            sentence.clear();
            i = j;
            // пробелы между предложениями не переносим: новое предложение начинается с новой строки
            while (i < text.size() && text[i] == ' ') i++;
            continue;
        }
        i++;
    }
    // текст без завершающего знака тоже считается предложением
    if (!sentence.empty()) {
        result += sentence;
        result += '\n';
        sentences++;
    }
}

// ---------- Вывод ----------

ostream& operator<<(ostream& os, const TextProcessor& processor) {
    if (processor.result_.empty()) {
        os << "(текст не обработан)" << endl;
        return os;
    }
    os << processor.result_;
    return os;
}
