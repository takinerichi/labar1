#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>
#include <algorithm>
#include <clocale>
#include <windows.h>
#include <stdexcept>
#include <sstream>
#include <map>

using namespace std;

void setupRussianLocale() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");
}

bool isValidFIOChar(unsigned char c) {
    if (c >= '0' && c <= '9') return false;
    if (c < 32 || c == 127) return false;
    if (c == ' ' || c == '-') return true;

    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        return true;

    if (c >= 128) return true;

    return false;
}

string inputName(const string& msg) {
    while (true) {
        cout << msg;
        string s;
        getline(cin, s);

        size_t start = s.find_first_not_of(" \t\r\n");
        size_t end = s.find_last_not_of(" \t\r\n");

        if (start == string::npos) {
            cout << "Ошибка: строка не может быть пустой.\n";
            continue;
        }

        s = s.substr(start, end - start + 1);

        bool ok = true;
        for (unsigned char c : s) {
            if (!isValidFIOChar(c)) {
                ok = false;
                break;
            }
        }

        if (!ok) {
            cout << "Ошибка: ФИО может содержать только буквы, пробелы и дефисы.\n";
            continue;
        }

        return s;
    }
}

string inputPassport(const string& msg, bool& shouldCheckUnique, bool checkUnique = false) {
    while (true) {
        cout << msg;
        string s;
        getline(cin, s);

        while (!s.empty() && isspace((unsigned char)s.front())) s.erase(s.begin());
        while (!s.empty() && isspace((unsigned char)s.back()))  s.pop_back();

        if (s.empty()) {
            cout << "Ошибка: паспорт не может быть пустым.\n";
            continue;
        }

        bool digits = true;
        for (char c : s)
            if (!isdigit((unsigned char)c)) digits = false;

        if (!digits) {
            cout << "Ошибка: паспорт должен состоять только из цифр.\n";
            continue;
        }

        if (s.size() != 10) {
            cout << "Ошибка: длина паспорта должна быть ровно 10 цифр.\n";
            continue;
        }

        shouldCheckUnique = checkUnique;
        return s;
    }
}

string inputDirection(const string& msg) {
    while (true) {
        cout << msg;
        string s;
        getline(cin, s);

        size_t start = s.find_first_not_of(" \t\r\n");
        size_t end = s.find_last_not_of(" \t\r\n");

        if (start == string::npos) {
            cout << "Ошибка: направление не может быть пустым.\n";
            continue;
        }

        s = s.substr(start, end - start + 1);

        return s;
    }
}

double inputPositiveDouble(const string& prompt, double maxValue = 1e9, double minValue = 0) {
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);

        input.erase(0, input.find_first_not_of(" \t"));
        input.erase(input.find_last_not_of(" \t") + 1);

        if (input.empty()) {
            cout << "Ошибка: введите число.\n";
            continue;
        }

        for (char& c : input) {
            if (c == ',') c = '.';
        }

        stringstream ss(input);
        double x;

        if (!(ss >> x)) {
            cout << "Ошибка: введите корректное число.\n";
            continue;
        }

        string remaining;
        if (ss >> remaining) {
            cout << "Ошибка: обнаружены лишние символы: '" << remaining << "'\n";
            continue;
        }

        if (x <= minValue) {
            cout << "Ошибка: число должно быть > " << minValue << ".\n";
            continue;
        }

        if (x > maxValue) {
            cout << "Ошибка: число не должно превышать "
                << fixed << setprecision(2) << maxValue << ".\n";
            continue;
        }

        return x;
    }
}

int inputInt(const string& msg, int a, int b) {
    while (true) {
        cout << msg;
        string input;
        getline(cin, input);

        size_t start = input.find_first_not_of(" \t\r\n");
        size_t end = input.find_last_not_of(" \t\r\n");

        if (start == string::npos) {
            cout << "Ошибка: требуется ввести число.\n";
            continue;
        }

        input = input.substr(start, end - start + 1);

        bool valid = true;
        for (size_t i = 0; i < input.length(); i++) {
            char c = input[i];
            if (i == 0 && c == '-' && input.length() > 1) {
                continue;
            }
            if (!isdigit((unsigned char)c)) {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "Ошибка: вводить можно только целые числа.\n";
            continue;
        }

        try {
            int x = stoi(input);
            if (x < a || x > b) {
                cout << "Ошибка: число должно быть от " << a << " до " << b << "\n";
                continue;
            }
            return x;
        }
        catch (const out_of_range&) {
            cout << "Ошибка: число слишком большое.\n";
        }
        catch (const invalid_argument&) {
            cout << "Ошибка: некорректный ввод.\n";
        }
        catch (...) {
            cout << "Ошибка: не удалось распознать число.\n";
        }
    }
}

class AirportException : public std::exception {
protected:
    string message;
public:
    explicit AirportException(const string& msg) : message(msg) {}
    const char* what() const noexcept override { return message.c_str(); }
};

class DuplicateDirectionException : public AirportException {
public:
    explicit DuplicateDirectionException(const string& dir)
        : AirportException("Ошибка: тариф для направления '" + dir + "' уже существует") {
    }
};

class DirectionNotFoundException : public AirportException {
public:
    explicit DirectionNotFoundException(const string& dir)
        : AirportException("Ошибка: направление '" + dir + "' не найдено") {
    }
};

class PassengerNotFoundException : public AirportException {
public:
    explicit PassengerNotFoundException(const string& passport)
        : AirportException("Ошибка: пассажир с паспортом '" + passport + "' не найден") {
    }
};

class InvalidPriceException : public AirportException {
public:
    InvalidPriceException()
        : AirportException("Ошибка: цена должна быть положительной") {
    }
};

class IDiscountStrategy {
public:
    virtual ~IDiscountStrategy() = default;
    virtual double applyDiscount(double price) const = 0;
    virtual string getStrategyName() const = 0;
    virtual IDiscountStrategy* clone() const = 0;
    virtual bool hasFixedDiscount() const { return false; }
    virtual double getDiscountAmount() const { return 0.0; }
};

class NoDiscountStrategy : public IDiscountStrategy {
public:
    double applyDiscount(double price) const override {
        return price;
    }

    string getStrategyName() const override {
        return "Без скидки";
    }

    NoDiscountStrategy* clone() const override {
        return new NoDiscountStrategy(*this);
    }
};

class FixedDiscountStrategy : public IDiscountStrategy {
private:
    double discountAmount;
public:
    explicit FixedDiscountStrategy(double amount) : discountAmount(amount) {
        if (amount < 0) {
            throw AirportException("Ошибка: скидка не может быть отрицательной");
        }
    }

    double applyDiscount(double price) const override {
        double result = price - discountAmount;
        return (result > 0) ? result : 0;
    }

    string getStrategyName() const override {
        stringstream ss;
        ss << fixed << setprecision(2) << discountAmount;
        return "Фиксированная скидка " + ss.str() + " RUB";
    }

    FixedDiscountStrategy* clone() const override {
        return new FixedDiscountStrategy(*this);
    }

    bool hasFixedDiscount() const override { return true; }
    double getDiscountAmount() const override { return discountAmount; }
};

class Tariff {
private:
    string direction;
    double basePrice;
    unique_ptr<IDiscountStrategy> discountStrategy;

public:
    Tariff(const string& dir, double price, IDiscountStrategy* strategy = nullptr)
        : direction(dir), basePrice(price) {
        if (price <= 0) throw InvalidPriceException();

        if (strategy) {
            if (strategy->hasFixedDiscount()) {
                double discount = strategy->getDiscountAmount();
                if (discount >= price) {
                    throw AirportException("Ошибка: скидка не может быть больше или равна цене");
                }
            }
            discountStrategy.reset(strategy->clone());
        }
        else {
            discountStrategy.reset(new NoDiscountStrategy());
        }
    }

    Tariff(const Tariff& other)
        : direction(other.direction), basePrice(other.basePrice),
        discountStrategy(other.discountStrategy ? other.discountStrategy->clone() : nullptr) {
    }

    Tariff& operator=(const Tariff& other) {
        if (this != &other) {
            direction = other.direction;
            basePrice = other.basePrice;
            discountStrategy.reset(other.discountStrategy ? other.discountStrategy->clone() : nullptr);
        }
        return *this;
    }

    string getDirection() const { return direction; }
    double getBasePrice() const { return basePrice; }

    double getFinalPrice() const {
        return discountStrategy->applyDiscount(basePrice);
    }

    string getDiscountInfo() const {
        return discountStrategy->getStrategyName();
    }

    bool hasDiscount() const {
        return discountStrategy->hasFixedDiscount();
    }

    double getDiscountAmount() const {
        return discountStrategy->getDiscountAmount();
    }
};

class Passenger {
private:
    string passport;
    string fullName;

public:
    Passenger(const string& pass, const string& name)
        : passport(pass), fullName(name) {
        if (pass.empty() || name.empty()) {
            throw AirportException("Ошибка: паспорт и ФИО не могут быть пустыми");
        }
    }

    string getPassport() const { return passport; }
    string getName() const { return fullName; }
};

class Ticket {
private:
    string passengerPassport;
    string direction;
    double price;

public:
    Ticket(const string& passport, const string& dir, double cost)
        : passengerPassport(passport), direction(dir), price(cost) {
        if (cost <= 0) throw InvalidPriceException();
    }

    string getPassengerPassport() const { return passengerPassport; }
    string getDirection() const { return direction; }
    double getPrice() const { return price; }
};

class Airport {
private:
    vector<Tariff> tariffs;
    vector<Passenger> passengers;
    vector<Ticket> tickets;

public:
    Airport() = default;

    bool directionExists(const string& dir) const {
        for (const auto& t : tariffs)
            if (t.getDirection() == dir)
                return true;
        return false;
    }

    void addTariff(const string& direction, double price, IDiscountStrategy* strategy = nullptr) {
        if (directionExists(direction)) {
            throw DuplicateDirectionException(direction);
        }

        tariffs.emplace_back(direction, price, strategy);
    }

    const Tariff* findMaxPriceTariff() const {
        if (tariffs.empty()) {
            return nullptr;
        }

        const Tariff* maxTariff = &tariffs[0];
        double maxPrice = maxTariff->getFinalPrice();

        for (const auto& tariff : tariffs) {
            double currentPrice = tariff.getFinalPrice();
            if (currentPrice > maxPrice) {
                maxPrice = currentPrice;
                maxTariff = &tariff;
            }
        }

        return maxTariff;
    }

    const Tariff* findTariffByDirection(const string& direction) const {
        for (const auto& tariff : tariffs) {
            if (tariff.getDirection() == direction) {
                return &tariff;
            }
        }
        return nullptr;
    }

    bool passengerExists(const string& passport) const {
        for (const auto& p : passengers)
            if (p.getPassport() == passport)
                return true;
        return false;
    }

    void addPassenger(const string& passport, const string& name) {
        if (passengerExists(passport)) {
            throw AirportException("Ошибка: пассажир с таким паспортом уже существует");
        }

        passengers.emplace_back(passport, name);
    }

    const Passenger* findPassengerByPassport(const string& passport) const {
        for (const auto& passenger : passengers) {
            if (passenger.getPassport() == passport) {
                return &passenger;
            }
        }
        return nullptr;
    }

    void buyTicket(const string& passport, const string& direction) {
        const Passenger* passenger = findPassengerByPassport(passport);
        if (!passenger) {
            throw PassengerNotFoundException(passport);
        }

        const Tariff* tariff = findTariffByDirection(direction);
        if (!tariff) {
            throw DirectionNotFoundException(direction);
        }

        double price = tariff->getFinalPrice();
        tickets.emplace_back(passport, direction, price);
    }

    double getTotalForPassenger(const string& passport) const {
        double sum = 0;
        for (const auto& ticket : tickets) {
            if (ticket.getPassengerPassport() == passport) {
                sum += ticket.getPrice();
            }
        }
        return sum;
    }

    double getTotalAllTickets() const {
        double sum = 0;
        for (const auto& ticket : tickets) {
            sum += ticket.getPrice();
        }
        return sum;
    }



    void listDirectionsWithFixedDiscount() const {
        cout << "\n=== Направления с фиксированной скидкой ===\n";
        bool found = false;

        for (const auto& tariff : tariffs) {
            if (tariff.hasDiscount()) {
                found = true;
                cout << "Направление: " << tariff.getDirection() << "\n"
                    << "  Базовая цена: " << fixed << setprecision(2) << tariff.getBasePrice() << " RUB\n"
                    << "  Скидка: " << fixed << setprecision(2) << tariff.getDiscountAmount() << " RUB\n"
                    << "  Итоговая цена: " << fixed << setprecision(2) << tariff.getFinalPrice() << " RUB\n"
                    << "  Экономия: " << fixed << setprecision(2)
                    << (tariff.getBasePrice() - tariff.getFinalPrice()) << " RUB\n";
            }
        }

        if (!found) {
            cout << "Направления с фиксированной скидкой отсутствуют.\n";
        }
    }

    void listTariffs() const {
        if (tariffs.empty()) {
            cout << "Тарифы отсутствуют.\n";
            return;
        }
        cout << "\n=== Список всех тарифов ===\n";
        for (size_t i = 0; i < tariffs.size(); i++) {
            const auto& tariff = tariffs[i];
            cout << i + 1 << ". " << tariff.getDirection()
                << "\n   Базовая цена: " << fixed << setprecision(2) << tariff.getBasePrice() << " RUB"
                << "\n   Скидка: " << tariff.getDiscountInfo()
                << "\n   Итоговая цена: " << fixed << setprecision(2) << tariff.getFinalPrice() << " RUB\n";
        }
    }

    void listPassengers() const {
        if (passengers.empty()) {
            cout << "Пассажиры отсутствуют.\n";
            return;
        }
        cout << "\n=== Список всех пассажиров ===\n";
        for (size_t i = 0; i < passengers.size(); i++) {
            const auto& passenger = passengers[i];
            int ticketCount = 0;
            for (const auto& ticket : tickets) {
                if (ticket.getPassengerPassport() == passenger.getPassport()) {
                    ticketCount++;
                }
            }
            cout << i + 1 << ". " << passenger.getName()
                << " — паспорт: " << passenger.getPassport()
                << " — билетов: " << ticketCount << "\n";
        }
    }

    void displayMaxPriceTariff() const {
        const Tariff* maxTariff = findMaxPriceTariff();
        if (!maxTariff) {
            cout << "Тарифы отсутствуют.\n";
            return;
        }

        cout << "\n=== Тариф с максимальной стоимостью ===\n";
        cout << "Направление: " << maxTariff->getDirection() << "\n";
        cout << "Базовая цена: " << fixed << setprecision(2) << maxTariff->getBasePrice() << " RUB\n";
        cout << "Стратегия скидки: " << maxTariff->getDiscountInfo() << "\n";
        cout << "Итоговая цена: " << fixed << setprecision(2) << maxTariff->getFinalPrice() << " RUB\n";

        if (maxTariff->hasDiscount()) {
            cout << "Размер скидки: " << fixed << setprecision(2) << maxTariff->getDiscountAmount() << " RUB\n";
            cout << "Экономия: " << fixed << setprecision(2)
                << (maxTariff->getBasePrice() - maxTariff->getFinalPrice()) << " RUB\n";
        }
    }

    size_t getTariffCount() const { return tariffs.size(); }
    size_t getPassengerCount() const { return passengers.size(); }
    size_t getTicketCount() const { return tickets.size(); }
};

void printMenu() {
    cout << "\n======================================\n";
    cout << "       СИСТЕМА УПРАВЛЕНИЯ АЭРОПОРТОМ\n";
    cout << "======================================\n";
    cout << "1. Добавить тариф\n";
    cout << "2. Зарегистрировать пассажира\n";
    cout << "3. Купить билет\n";
    cout << "4. Найти направление с максимальной стоимостью\n";
    cout << "5. Показать сумму билетов пассажира\n";
    cout << "6. Показать суммарную стоимость всех билетов\n";
    cout << "7. Показать все тарифы\n";
    cout << "8. Показать всех пассажиров\n";
    cout << "9. Статистика системы\n";
    cout << "10. Показать направления с фиксированной скидкой\n";
    cout << "0. Выход\n";
    cout << "======================================\n";
}

void printDiscountMenu() {
    cout << "\nВыберите тип скидки:\n"
        << "1. Без скидки\n"
        << "2. Фиксированная скидка\n";
}

int main() {
    setupRussianLocale();

    Airport airport;

    cout << "Добро пожаловать в систему управления аэропортом!\n";
    cout << "Вариант 4: Аэропорт с фиксированными скидками на направления\n";

    try {
        while (true) {
            printMenu();
            int choice = inputInt("Выберите действие: ", 0, 10);

            if (choice == 0) {
                cout << "Выход из системы.\n";
                break;
            }

            switch (choice) {
            case 1: {
                string dir = inputDirection("Введите направление: ");
                double price = inputPositiveDouble("Введите базовую цену билета (RUB): ", 1000000.0, 0.01);

                printDiscountMenu();
                int discountType = inputInt("Ваш выбор: ", 1, 2);

                IDiscountStrategy* strategy = nullptr;
                try {
                    switch (discountType) {
                    case 1:
                        strategy = new NoDiscountStrategy();
                        break;
                    case 2: {
                        double maxDiscount = price - 0.01;
                        if (maxDiscount <= 0) {
                            cout << "Ошибка: цена слишком низкая для фиксированной скидки.\n";
                            break;
                        }

                        double amount = inputPositiveDouble("Введите фиксированную скидку (RUB): ", maxDiscount, 0);
                        strategy = new FixedDiscountStrategy(amount);
                        break;
                    }
                    }

                    if (strategy) {
                        airport.addTariff(dir, price, strategy);
                        cout << "Тариф добавлен.\n";
                    }
                }
                catch (const AirportException& e) {
                    cout << e.what() << "\n";
                }

                delete strategy;
                break;
            }

            case 2: {
                bool shouldCheckUnique = false;
                string passport = inputPassport("Введите номер паспорта (10 цифр): ", shouldCheckUnique, true);
                string name = inputName("Введите имя пассажира: ");

                try {
                    airport.addPassenger(passport, name);
                    cout << "Пассажир зарегистрирован.\n";
                }
                catch (const AirportException& e) {
                    cout << e.what() << "\n";
                }
                break;
            }

            case 3: {
                bool shouldCheckUnique = false;
                string passport = inputPassport("Введите паспорт пассажира: ", shouldCheckUnique);

                if (!airport.passengerExists(passport)) {
                    cout << "Ошибка: пассажира с таким паспортом нет.\n";
                    break;
                }

                string dir = inputDirection("Введите направление: ");

                if (!airport.directionExists(dir)) {
                    cout << "Ошибка: направление \"" << dir << "\" отсутствует.\n";
                    break;
                }

                try {
                    airport.buyTicket(passport, dir);

                    const Tariff* tariff = airport.findTariffByDirection(dir);
                    if (tariff) {
                        cout << "Билет куплен успешно!\n";
                        cout << "Направление: " << dir << "\n";
                        cout << "Стоимость: " << fixed << setprecision(2)
                            << tariff->getFinalPrice() << " RUB\n";
                        if (tariff->hasDiscount()) {
                            cout << "Применена скидка: " << fixed << setprecision(2)
                                << tariff->getDiscountAmount() << " RUB\n";
                        }
                    }
                }
                catch (const AirportException& e) {
                    cout << e.what() << "\n";
                }
                break;
            }

            case 4:
                airport.displayMaxPriceTariff();
                break;

            case 5: {
                bool shouldCheckUnique = false;
                string passport = inputPassport("Введите паспорт пассажира: ", shouldCheckUnique);

                if (!airport.passengerExists(passport)) {
                    cout << "Ошибка: пассажир не найден.\n";
                    break;
                }

                double sum = airport.getTotalForPassenger(passport);
                cout << "Общая стоимость билетов пассажира: "
                    << fixed << setprecision(2) << sum << " RUB\n";
                break;
            }

            case 6: {
                double total = airport.getTotalAllTickets();
                cout << "Суммарная стоимость всех проданных билетов: "
                    << fixed << setprecision(2) << total << " RUB\n";
                break;
            }

            case 7:
                airport.listTariffs();
                break;

            case 8:
                airport.listPassengers();
                break;

            case 9: {
                cout << "\n=== Статистика аэропорта ===\n";
                cout << "Количество тарифов: " << airport.getTariffCount() << "\n";
                cout << "Количество пассажиров: " << airport.getPassengerCount() << "\n";
                cout << "Количество проданных билетов: " << airport.getTicketCount() << "\n";

                const Tariff* maxTariff = airport.findMaxPriceTariff();
                if (maxTariff) {
                    cout << "Направление с максимальной ценой: " << maxTariff->getDirection()
                        << " (" << fixed << setprecision(2) << maxTariff->getFinalPrice() << " RUB)\n";
                }
                break;
            }

            case 10:
                airport.listDirectionsWithFixedDiscount();
                break;
            }
        }
    }
    catch (...) {
        cout << "Критическая ошибка в работе программы.\n";
    }

    return 0;
}