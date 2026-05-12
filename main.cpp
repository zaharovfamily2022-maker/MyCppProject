#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

const int N = 5;

string cities[N] = { "Амстердам", "Берлин", "Варшава", "Париж", "Прага" };

int mapDist[N][N] = {
    {0, 650, 1100, 500, 800},
    {650, 0, 570, 1050, 350},
    {1100, 570, 0, 1300, 520},
    {500, 1050, 1300, 0, 900},
    {800, 350, 520, 900, 0}
};

struct Order {
    int from;
    int to;
    int reward;
};

struct Driver {
    bool hired = false;
    int salary = 20;
};

int skillLevel = 1;
int maxSkill = 7;

int fuel = 200;
int money = 50;
int position = 0;

int truckLevel = 1;
int truckPrice = 100;

Driver drivers[3];

void showMap(int pos) {
    cout << "\n=== КАРТА ЕВРОПЫ ===\n\n";

    cout << "СЕВЕР\n\n";

    auto mark = [&](int i, string name) {
        if (pos == i) cout << "🚚[" << name << "]";
        else cout << "[" << name << "]";
        };

    cout << "        ";
    mark(0, cities[0]); cout << "\n";
    cout << "              |\n";

    cout << "        ";
    mark(1, cities[1]); cout << " -------- ";
    mark(2, cities[2]); cout << "\n";

    cout << "           |                |\n";

    cout << "        ";
    mark(3, cities[3]); cout << " -------- ";
    mark(4, cities[4]); cout << "\n\n";

    cout << "Навык: " << skillLevel << "/" << maxSkill << "\n";
    cout << "Фура уровень: " << truckLevel << "\n";
}

Order generateOrder() {
    Order o;

    o.from = rand() % N;
    do {
        o.to = rand() % N;
    } while (o.to == o.from);

    int dist = mapDist[o.from][o.to];

    int baseReward = dist / 2;

    // рост оплаты от навыка
    o.reward = baseReward + (skillLevel * 50) + rand() % 100;

    return o;
}

void payDrivers() {
    for (int i = 0; i < 3; i++) {
        if (drivers[i].hired) {
            money += drivers[i].salary;
        }
    }
}

int main() {
    srand(time(0));

    cout << "ДАЛЬНОБОЙЩИК: СИМУЛЯТОР\n";

    while (fuel > 0) {

        payDrivers();

        showMap(position);

        cout << "------------------------\n";
        cout << "Город: " << cities[position] << "\n";
        cout << "Топливо: " << fuel << "\n";
        cout << "Деньги: " << money << "\n";
        cout << "Навык: " << skillLevel << "\n";
        cout << "------------------------\n";

        Order o = generateOrder();

        cout << "Заказ:\n";
        cout << cities[o.from] << " -> " << cities[o.to] << "\n";
        cout << "Награда: " << o.reward << "\n\n";

        cout << "1 - Принять\n";
        cout << "2 - Пропустить\n";
        cout << "3 - Заправка\n";
        cout << "4 - Улучшить фуру\n";
        cout << "5 - Повысить навык\n";
        cout << "6 - Нанять водителя (200)\n";

        int choice;
        cin >> choice;

        if (choice == 1) {

            if (position != o.from) {
                cout << "Ты не в городе отправления\n";
                continue;
            }

            int dist = mapDist[o.from][o.to];
            int fuelNeed = dist / (5 + truckLevel);

            if (fuel < fuelNeed) {
                cout << "Нет топлива\n";
                continue;
            }

            fuel -= fuelNeed;
            money += o.reward;
            position = o.to;

            cout << "Доставка выполнена +" << o.reward << "\n";
        }

        else if (choice == 2) {
            cout << "Пропущено\n";
        }

        else if (choice == 3) {
            if (money >= 10) {
                money -= 10;
                fuel += 20;
            }
        }

        else if (choice == 4) {
            if (money >= truckPrice) {
                money -= truckPrice;
                truckLevel++;
                truckPrice += 100;
                cout << "Фура улучшена\n";
            }
        }

        else if (choice == 5) {
            if (skillLevel < maxSkill && money >= 150) {
                money -= 150;
                skillLevel++;
                cout << "Навык повышен до " << skillLevel << "\n";
            }
            else {
                cout << "Максимум или нет денег\n";
            }
        }

        else if (choice == 6) {
            for (int i = 0; i < 3; i++) {
                if (!drivers[i].hired && money >= 200) {
                    money -= 200;
                    drivers[i].hired = true;
                    cout << "Водитель нанят\n";
                    break;
                }
            }
        }

        if (fuel <= 0) {
            cout << "Игра окончена\n";
            break;
        }
    }

    cout << "Конец\n";
    return 0;
}