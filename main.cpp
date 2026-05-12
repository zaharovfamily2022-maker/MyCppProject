#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

const int N = 5;
const int MAX_DRIVERS = 3;

string cities[N] = { "Амстердам", "Берлин", "Варшава", "Париж", "Прага" };

int mapDist[N][N] = {
    {0, 650, 1100, 500, 800},
    {650, 0, 570, 1050, 350},
    {1100, 570, 0, 1300, 520},
    {500, 1050, 1300, 0, 900},
    {800, 350, 520, 900, 0}
};

enum OrderType { NORMAL, URGENT, VIP };

struct Order {
    int from;
    int to;
    int reward;
    OrderType type;
    bool active;
};

struct House {
    bool owned = false;
    int income = 20;
};

struct Driver {
    bool hired = false;
    int income = 25;
};

struct GameState {
    int fuel = 200;
    int money = 150;
    int position = 0;

    int skill = 1;
    int maxSkill = 7;

    int truckLevel = 1;
    int truckPrice = 100;

    int reputation = 0;

    Order order;
    House houses[N];
    Driver drivers[MAX_DRIVERS];
} game;

// -------------------- УТИЛИТЫ --------------------

int fuelCost(int dist) {
    return dist / (5 + game.truckLevel);
}

int baseReward(int dist) {
    return dist / 2 + game.skill * 40;
}

// -------------------- СЛУЧАЙНЫЕ СОБЫТИЯ --------------------

void randomEvent() {
    int e = rand() % 10;

    if (e == 0) {
        cout << "\nШТРАФ ПОЛИЦИИ: -20$\n";
        game.money -= 20;
    }
    else if (e == 1) {
        cout << "\nСЛУЧАЙНЫЙ БОНУС: +30$\n";
        game.money += 30;
    }
    else if (e == 2) {
        cout << "\nПОЛОМКА ФУРЫ: -15 топлива\n";
        game.fuel -= 15;
    }
}

// -------------------- ДОХОД ОТ БИЗНЕСА --------------------

void passiveIncome() {
    for (int i = 0; i < N; i++) {
        if (game.houses[i].owned) {
            game.money += game.houses[i].income;
        }
    }

    for (int i = 0; i < MAX_DRIVERS; i++) {
        if (game.drivers[i].hired) {
            game.money += game.drivers[i].income;
        }
    }
}

// -------------------- ЗАКАЗ --------------------

Order generateOrder(int pos) {
    Order o;

    o.from = pos;
    do {
        o.to = rand() % N;
    } while (o.to == o.from);

    int dist = mapDist[o.from][o.to];

    int bonus = 0;
    int typeRoll = rand() % 100;

    if (typeRoll < 60) {
        o.type = NORMAL;
        bonus = 0;
    }
    else if (typeRoll < 90) {
        o.type = URGENT;
        bonus = 80;
    }
    else {
        o.type = VIP;
        bonus = 200;
    }

    o.reward = baseReward(dist) + bonus;
    o.active = true;

    return o;
}

// -------------------- UI --------------------

void showStatus() {
    cout << "\n=== СОСТОЯНИЕ ===\n";
    cout << "Город: " << cities[game.position] << "\n";
    cout << "Деньги: " << game.money << "\n";
    cout << "Топливо: " << game.fuel << "\n";
    cout << "Навык: " << game.skill << "/" << game.maxSkill << "\n";
    cout << "Репутация: " << game.reputation << "\n";
    cout << "Фура: " << game.truckLevel << "\n";
}

void showOrder() {
    if (!game.order.active) return;

    cout << "\n=== ЗАКАЗ ===\n";
    cout << cities[game.order.from] << " -> " << cities[game.order.to] << "\n";
    cout << "Награда: " << game.order.reward << "\n";
}

// -------------------- ЛОГИКА РЕЙСА --------------------

void completeOrder() {

    if (!game.order.active) return;

    if (game.position != game.order.from) {
        cout << "Ошибка: не в городе отправки\n";
        return;
    }

    int dist = mapDist[game.order.from][game.order.to];
    int fuelNeed = fuelCost(dist);

    if (game.fuel < fuelNeed) {
        cout << "Нет топлива\n";
        return;
    }

    game.fuel -= fuelNeed;
    game.money += game.order.reward;
    game.position = game.order.to;

    cout << "Доставка выполнена +" << game.order.reward << "\n";

    game.skill++;
    if (game.skill > game.maxSkill) game.skill = game.maxSkill;

    game.reputation += 1;

    game.order.active = false;
}

// -------------------- ФУНКЦИИ --------------------

void refuel() {
    if (game.money >= 10) {
        game.money -= 10;
        game.fuel += 20;
    }
}

void upgradeTruck() {
    if (game.money >= game.truckPrice) {
        game.money -= game.truckPrice;
        game.truckLevel++;
        game.truckPrice += 100;
        cout << "Фура улучшена\n";
    }
}

void buyHouse() {
    if (!game.houses[game.position].owned && game.money >= 300) {
        game.money -= 300;
        game.houses[game.position].owned = true;
        cout << "Дом куплен\n";
    }
}

void hireDriver() {
    for (int i = 0; i < MAX_DRIVERS; i++) {
        if (!game.drivers[i].hired && game.money >= 200) {
            game.money -= 200;
            game.drivers[i].hired = true;
            cout << "Водитель нанят\n";
            return;
        }
    }
}

// -------------------- MAIN --------------------

int main() {
    srand(time(0));

    cout << "ДАЛЬНОБОЙЩИК: МАСШТАБНЫЙ СИМУЛЯТОР\n";

    game.position = rand() % N;

    while (game.fuel > 0) {

        passiveIncome();
        randomEvent();

        if (!game.order.active) {
            game.order = generateOrder(game.position);
        }

        showStatus();
        showOrder();

        cout << "\n1 - Принять\n";
        cout << "2 - Пропустить\n";
        cout << "3 - Заправка\n";
        cout << "4 - Фура\n";
        cout << "5 - Дом\n";
        cout << "6 - Водитель\n";
        cout << "7 - Выполнить заказ\n";

        int c;
        cin >> c;

        if (c == 1) game.order.active = true;
        else if (c == 2) game.order.active = false;
        else if (c == 3) refuel();
        else if (c == 4) upgradeTruck();
        else if (c == 5) buyHouse();
        else if (c == 6) hireDriver();
        else if (c == 7) completeOrder();

        if (game.fuel <= 0) {
            cout << "Игра окончена\n";
            break;
        }
    }

    return 0;
}