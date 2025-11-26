#include <iostream>
#include <stdexcept>
#include <fstream>
#include <chrono>
#include <iomanip>

class DynamicArray {
protected:
    int* data;
    size_t size;

    bool isValidIndex(size_t index) const {
        return index < size;
    }

    bool isValidValue(int value) const {
        return value >= -100 && value <= 100;
    }

public:
    explicit DynamicArray(size_t initialSize) : size(initialSize) {
        data = new int[size]();
    }

    DynamicArray(const DynamicArray& other) : size(other.size) {
        data = new int[size];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }

    virtual ~DynamicArray() {
        delete[] data;
    }

    int get(size_t index) const {
        if (!isValidIndex(index)) {
            throw std::out_of_range("Индекс вне диапазона");
        }
        return data[index];
    }

    void set(size_t index, int value) {
        if (!isValidIndex(index)) {
            throw std::out_of_range("Индекс вне диапазона");
        }
        if (!isValidValue(value)) {
            throw std::invalid_argument("Значение должно быть от -100 до 100");
        }
        data[index] = value;
    }

    virtual void print() const {
        std::cout << "[";
        for (size_t i = 0; i < size; ++i) {
            std::cout << data[i];
            if (i < size - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
    }

    void pushBack(int value) {
        if (!isValidValue(value)) {
            throw std::invalid_argument("Значение должно быть от -100 до 100");
        }

        int* newData = new int[size + 1];
        for (size_t i = 0; i < size; ++i) {
            newData[i] = data[i];
        }
        newData[size] = value;
        delete[] data;
        data = newData;
        ++size;
    }

    DynamicArray add(const DynamicArray& other) const {
        size_t maxSize = std::max(size, other.size);
        DynamicArray result(maxSize);

        for (size_t i = 0; i < maxSize; ++i) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            result.data[i] = val1 + val2;
        }
        return result;
    }

    DynamicArray subtract(const DynamicArray& other) const {
        size_t maxSize = std::max(size, other.size);
        DynamicArray result(maxSize);

        for (size_t i = 0; i < maxSize; ++i) {
            int val1 = (i < size) ? data[i] : 0;
            int val2 = (i < other.size) ? other.data[i] : 0;
            result.data[i] = val1 - val2;
        }
        return result;
    }

    size_t getSize() const { return size; }
};

class ArrTxt : public DynamicArray {
public:
    using DynamicArray::DynamicArray;

    void print() const override {
        auto filename = getCurrentDateTime() + ".txt";
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Не удалось открыть файл для записи");
        }

        file << "[";
        for (size_t i = 0; i < size; ++i) {
            file << data[i];
            if (i < size - 1) file << ", ";
        }
        file << "]";
    }

private:
    std::string getCurrentDateTime() const {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        std::stringstream ss;
        ss << std::put_time(std::localtime(&time), "%Y-%m-%d_%H-%M-%S");
        return ss.str();
    }
};

class ArrCSV : public DynamicArray {
public:
    using DynamicArray::DynamicArray;

    void print() const override {
        auto filename = getCurrentDateTime() + ".csv";
        std::ofstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Не удалось открыть файл для записи");
        }

        for (size_t i = 0; i < size; ++i) {
            file << data[i];
            if (i < size - 1) file << ",";
        }
    }

private:
    std::string getCurrentDateTime() const {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);
        std::stringstream ss;
        ss << std::put_time(std::localtime(&time), "%Y-%m-%d_%H-%M-%S");
        return ss.str();
    }
};

int main() {
    try {
        // Демонстрация работы ArrTxt
        ArrTxt arrTxt(3);
        arrTxt.set(0, 5);
        arrTxt.set(1, -50);
        arrTxt.set(2, 100);
        arrTxt.print(); // Создаст txt-файл с текущей датой/временем

        // Демонстрация работы ArrCSV
        ArrCSV arrCSV(3);
        arrCSV.set(0, 10);
        arrCSV.set(1, 20);
        arrCSV.set(2, 30);
        arrCSV.print(); // Создаст csv-файл с текущей датой/временем

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}