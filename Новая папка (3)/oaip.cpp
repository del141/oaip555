#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <limits>
#include <stdexcept>
#include <windows.h>
#undef max

using namespace std;

class Character {
public:
    string name;
    int hp;
    int damage;

    Character(const string& characterName, int health, int attackDamage)
        : name(characterName), hp(health), damage(attackDamage) {}

    void showInfo(int number) const {
        cout << number << " - " << name << " | HP: " << hp
             << " | Урон: " << damage << "\n";
    }

    void attack(Character& enemy) const {
        enemy.hp -= damage;
        if (enemy.hp < 0) enemy.hp = 0;
        cout << name << " атакует " << enemy.name << " и наносит "
             << damage << " урона.\n";
        cout << "У " << enemy.name << " осталось " << enemy.hp << " HP.\n";
    }
};

int getChoice(int minValue, int maxValue) {
    string line;
    if (!getline(cin, line)) throw runtime_error("Ввод завершен.");

    istringstream input(line);
    int choice;
    char extra;
    if (!(input >> choice) || (input >> extra) ||
        choice < minValue || choice > maxValue) {
        throw invalid_argument("Введите целое число из предложенного диапазона.");
    }
    return choice;
}

int askChoice(const string& prompt, int minValue, int maxValue) {
    while (true) {
        cout << prompt;
        try {
            return getChoice(minValue, maxValue);
        }
        catch (const exception& error) {
            if (!cin) throw;
            cout << "Ошибка: " << error.what() << " Попробуйте еще раз.\n";
        }
    }
}

string askText(const string& prompt) {
    while (true) {
        cout << prompt;
        string value;
        if (!getline(cin, value)) throw runtime_error("Ввод завершен.");
        if (value.find_first_not_of(" \t\r\n") != string::npos) return value;
        cout << "Строка не должна быть пустой.\n";
    }
}

void showCharacters(const vector<Character>& heroes) {
    if (heroes.empty()) {
        cout << "Список персонажей пуст.\n";
        return;
    }
    cout << "\nПерсонажи арены:\n";
    for (size_t i = 0; i < heroes.size(); ++i)
        heroes[i].showInfo(static_cast<int>(i) + 1);
}

void addCharacter(vector<Character>& heroes) {
    cout << "\nДобавление персонажа\n";
    string name = askText("Имя: ");
    int hp = askChoice("Начальное HP (1-500): ", 1, 500);
    int damage = askChoice("Урон (1-100): ", 1, 100);
    heroes.emplace_back(name, hp, damage);
    cout << "Персонаж добавлен.\n";
}

void editCharacter(vector<Character>& heroes) {
    if (heroes.empty()) {
        cout << "Нет персонажей для изменения.\n";
        return;
    }
    showCharacters(heroes);
    int index = askChoice("Номер персонажа для изменения: ", 1,
                          static_cast<int>(heroes.size())) - 1;
    Character& hero = heroes[index];
    cout << "Введите новые данные персонажа.\n";
    hero.name = askText("Новое имя: ");
    hero.hp = askChoice("Новое HP (1-500): ", 1, 500);
    hero.damage = askChoice("Новый урон (1-100): ", 1, 100);
    cout << "Данные персонажа обновлены.\n";
}

void deleteCharacter(vector<Character>& heroes) {
    if (heroes.size() <= 2) {
        cout << "Нельзя удалить персонажа: для боя должны остаться минимум двое.\n";
        return;
    }
    showCharacters(heroes);
    int index = askChoice("Номер персонажа для удаления: ", 1,
                          static_cast<int>(heroes.size())) - 1;
    cout << "Персонаж " << heroes[index].name << " удален.\n";
    heroes.erase(heroes.begin() + index);
}

void startBattle(vector<Character>& heroes) {
    if (heroes.size() < 2) {
        cout << "Для боя нужны как минимум два персонажа.\n";
        return;
    }
    showCharacters(heroes);
    int player = askChoice("Выберите своего героя: ", 1,
                           static_cast<int>(heroes.size())) - 1;

    cout << "\nВыберите соперника:\n";
    for (size_t i = 0; i < heroes.size(); ++i) {
        if (static_cast<int>(i) != player)
            heroes[i].showInfo(static_cast<int>(i) + 1);
    }
    int enemy;
    while (true) {
        enemy = askChoice("Номер соперника: ", 1,
                          static_cast<int>(heroes.size())) - 1;
        if (enemy != player) break;
        cout << "Нельзя выбрать своего героя.\n";
    }

    cout << "\nБой начинается: " << heroes[player].name << " против "
         << heroes[enemy].name << "!\n";
    while (heroes[player].hp > 0 && heroes[enemy].hp > 0) {
        cout << "\n" << heroes[player].name << ": " << heroes[player].hp << " HP\n";
        cout << heroes[enemy].name << ": " << heroes[enemy].hp << " HP\n";
        cout << "1 - Атаковать\n2 - Защищаться\n";
        int action = askChoice("Ваш ход: ", 1, 2);

        if (action == 1) {
            heroes[player].attack(heroes[enemy]);
            if (heroes[enemy].hp == 0) break;
        } else {
            cout << heroes[player].name << " защищается.\n";
        }

        int incomingDamage = heroes[enemy].damage;
        if (action == 2) incomingDamage /= 2;
        heroes[player].hp -= incomingDamage;
        if (heroes[player].hp < 0) heroes[player].hp = 0;
        cout << heroes[enemy].name << " атакует и наносит " << incomingDamage
             << " урона.\nУ " << heroes[player].name << " осталось "
             << heroes[player].hp << " HP.\n";
    }

    if (heroes[player].hp > 0)
        cout << "\nПоздравляем! Вы победили!\n";
    else
        cout << "\nВы проиграли сражение. Игра окончена.\n";
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    vector<Character> heroes = {
        Character("Миха Обдолбанный", 100, 16),
        Character("Саня Смоук", 90, 20),
        Character("Лизок Пьяница", 115, 13),
        Character("Тагир", 125, 15)
    };

    bool running = true;
    while (running) {
        cout << "\n=============================\n";
        cout << "       АРЕНА ГЕРОЕВ\n";
        cout << "=============================\n";
        cout << "1 - Начать бой\n";
        cout << "2 - Показать персонажей\n";
        cout << "3 - Добавить персонажа\n";
        cout << "4 - Изменить персонажа\n";
        cout << "5 - Удалить персонажа\n";
        cout << "0 - Выход\n";

        int menu = askChoice("Ваш выбор: ", 0, 5);
        try {
            switch (menu) {
            case 1: startBattle(heroes); break;
            case 2: showCharacters(heroes); break;
            case 3: addCharacter(heroes); break;
            case 4: editCharacter(heroes); break;
            case 5: deleteCharacter(heroes); break;
            case 0:
                cout << "Вы вышли из игры.\n";
                running = false;
                break;
            }
        }
        catch (const exception& error) {
            cout << "Операция прервана: " << error.what() << "\n";
            if (!cin) return 0;
        }
    }
    return 0;
}

