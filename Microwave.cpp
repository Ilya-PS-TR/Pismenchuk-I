// microwave.cpp
// Компиляция: g++ -std=c++17 -O2 microwave.cpp -o microwave
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

using namespace std;

// ---------- Состояния ----------
enum class State { Idle, Heating, Paused };

// ---------- Уровни мощности (4.1.1) ----------
const int POWER_LEVELS[] = { 100, 80, 60, 40, 20 };
const int POWER_COUNT = sizeof(POWER_LEVELS) / sizeof(POWER_LEVELS[0]);

// ---------- Микроволновка ----------
class Microwave {
public:
    // --- Установка мощности (до запуска) ---
    void setPower(int power) {
        power_ = power;
        cout << "  [мощность установлена: " << power_ << "%]\n";
    }

    // --- Установка времени (до запуска) ---
    void setTime(int seconds) {
        time_ = seconds;
        cout << "  [время установлено: " << time_ << " с]\n";
    }

    int power() const { return power_; }
    int time()  const { return time_;  }

    // --- Запуск с уже установленными мощностью и временем ---
    void start() {
        if (doorOpen_) {
            cout << "[ОШИБКА] Дверца открыта! Закройте дверцу перед запуском.\n";
            return;
        }
        if (time_ < 1 || time_ > 3600) {
            cout << "[ОШИБКА] Время не задано или вне диапазона (1..3600 с).\n";
            return;
        }

        remaining_ = time_;

        cout << "\n== Старт: мощность " << power_ << "%, время "
             << remaining_ << " с ==\n";
        cout << "  [стол вращается, подсветка вкл, магнетрон вкл]\n";

        state_ = State::Heating;
        run();
    }

    void openDoor() {
        doorOpen_ = true;
        cout << "  [дверца ОТКРЫТА — подсветка вкл, магнетрон ВЫКЛ]\n";
        if (state_ == State::Heating) {
            state_ = State::Paused;
            cout << "  [нагрев приостановлен, таймер на паузе]\n";
        }
    }

    void closeDoor() {
        doorOpen_ = false;
        cout << "  [дверца ЗАКРЫТА — подсветка выкл]\n";
        if (state_ == State::Paused) {
            state_ = State::Heating;
            cout << "  [нагрев продолжен]\n";
            run();
        }
    }

private:
    void run() {
        while (state_ == State::Heating && remaining_ > 0) {
            this_thread::sleep_for(chrono::seconds(1));
            if (state_ != State::Heating) break;
            --remaining_;
            cout << "  таймер: " << remaining_ << " с\n";
        }
        if (state_ == State::Heating && remaining_ == 0) finish();
    }

    void finish() {
        cout << "  [магнетрон ВЫКЛ, стол остановлен, подсветка выкл]\n";
        cout << "  [БИП! БИП! БИП!]  — 3 коротких сигнала (4.1.7)\n";
        cout << "== Программа завершена ==\n";
        state_ = State::Idle;
    }

    int   power_     = 100;   // установленная мощность
    int   time_      = 0;     // установленное время (0 = не задано)
    int   remaining_ = 0;     // оставшееся время при работе
    State state_     = State::Idle;
    bool  doorOpen_  = false;
};

// ---------- Выбор мощности (отдельная функция) ----------
int choosePower() {
    cout << "Выберите уровень мощности:\n";
    for (int i = 0; i < POWER_COUNT; ++i)
        cout << "  " << (i + 1) << ") " << POWER_LEVELS[i] << "%\n";
    cout << "Выбор мощности: ";

    int choice;
    cin >> choice;
    if (choice < 1 || choice > POWER_COUNT) {
        cout << "[ОШИБКА] Неверный уровень мощности.\n";
        return -1;
    }
    return POWER_LEVELS[choice - 1];
}

// ---------- Ввод времени (отдельная функция) ----------
int chooseTime() {
    cout << "Введите время в секундах (1..3600): ";
    int sec;
    cin >> sec;
    if (sec < 1 || sec > 3600) {
        cout << "[ОШИБКА] Время должно быть от 1 до 3600 с.\n";
        return -1;
    }
    return sec;
}

// ---------- Меню ----------
int main() {
    Microwave mw;
    int choice = 0;

    while (true) {
        cout << "\n--- Микроволновка «Волна-800» ---\n"
             << "Мощность: " << mw.power() << "%  |  "
             << "Время: ";
        if (mw.time() > 0) cout << mw.time() << " с\n";
        else               cout << "не задано\n";
        cout << "1) Установить мощность\n"
             << "2) Установить время\n"
             << "3) Старт\n"
             << "4) Открыть дверцу\n"
             << "5) Закрыть дверцу\n"
             << "0) Выход\n"
             << "Выбор: ";
        cin >> choice;

        if (choice == 1) {
            int p = choosePower();
            if (p > 0) mw.setPower(p);
        } else if (choice == 2) {
            int t = chooseTime();
            if (t > 0) mw.setTime(t);
        } else if (choice == 3) {
            mw.start();                  // использует установленные мощность и время
        } else if (choice == 4) {
            mw.openDoor();
        } else if (choice == 5) {
            mw.closeDoor();
        } else if (choice == 0) {
            cout << "Пока!\n";
            break;
        } else {
            cout << "[ОШИБКА] Нет такого пункта меню.\n";
        }
    }
    return 0;
}