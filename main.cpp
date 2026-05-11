#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

const int N = 5;

string cities[N] = { "Амстердам", "Берлин", "Варшава", "Париж", "Прага" };

// расстояния между городами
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

void showMap(int pos) {
    cout << "\n🗺️ === КАРТА ЕВРОПЫ === 🗺️\n\n";

    cout << "                 🌍 СЕВЕР\n\n";

    auto mark = [&](int i, string name) {
        if (pos == i) cout << "🚚[" << name << "]";
        else cout << "[" << name << "]";
        };

    cout << "        ";
    mark(0, cities[0]); cout << " 🇳🇱\n";
    cout << "              |\n";
    cout << "              |\n";

    cout << "        ";
    mark(1, cities[1]); cout << " 🇩🇪 -------- ";
    mark(2, cities[2]); cout << " 🇵🇱\n";

    cout << "           |                      |\n";
    cout << "           |                      |\n";

    cout << "        ";
    mark(3, cities[3]); cout << " 🇫🇷 -------- ";
    mark(4, cities[4]); cout << " 🇨🇿\n\n";

    cout << "                 🌍 ЮГ\n\n";
    cout << "🚚 = твоя позиция\n\n";
}

Order generateOrder() {
    Order o;

    o.from = rand() % N;
    do {
        o.to = rand() % N;
    } while (o.to == o.from);

    int dist = mapDist[o.from][o.to];
    o.reward = dist / 2 + rand() % 100;

    return o;
}

int main() {
    srand(time(0));

    int fuel = 200;
    int money = 50;
    int position = rand() % N;

    cout << "=== 🚚 ДАЛЬНОБОЙЩИК: СИМУЛЯТОР ===\n";

    while (fuel > 0) {

        showMap(position);

        cout << "------------------------\n";
        cout << "Ты в городе: " << cities[position] << "\n";
        cout << "Топливо: " << fuel << "\n";
        cout << "Деньги: " << money << "$\n";
        cout << "------------------------\n";

        Order o = generateOrder();

        cout << "📦 Новый заказ:\n";
        cout << "Откуда: " << cities[o.from] << "\n";
        cout << "Куда: " << cities[o.to] << "\n";
        cout << "Расстояние: " << mapDist[o.from][o.to] << " км\n";
        cout << "Награда: " << o.reward << "$\n\n";

        cout << "1 - Принять заказ\n";
        cout << "2 - Пропустить\n";
        cout << "3 - Заправиться (10$ = 20 топлива)\n";
        cout << "Выбор: ";

        int choice;
        cin >> choice;

        if (choice == 1) {

            if (position != o.from) {
                cout << "❌ Ты не в городе отправления! Штраф -15$\n";
                money -= 15;
                continue;
            }

            int dist = mapDist[o.from][o.to];
            int fuelNeed = dist / 5;

            if (fuel < fuelNeed) {
                cout << "❌ Недостаточно топлива!\n";
                continue;
            }

            fuel -= fuelNeed;
            money += o.reward;
            position = o.to;

            cout << "✔ Доставка выполнена! +" << o.reward << "$\n";
        }
        else if (choice == 2) {
            cout << "Пропущен заказ\n";
        }
        else if (choice == 3) {
            if (money >= 10) {
                money -= 10;
                fuel += 20;
                cout << "Заправка выполнена\n";
            }
            else {
                cout << "Нет денег!\n";
            }
        }

        if (fuel <= 0) {
            cout << "\n💀 Ты встал на трассе без топлива!\n";
            break;
        }
    }

    cout << "\n=== ИГРА ОКОНЧЕНА ===\n";
    return 0;
}