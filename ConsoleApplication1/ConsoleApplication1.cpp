// int - целочисленный ~ -2 147 483 648 до ~ +2 147 483 648 | HP, урон, уровень, кол-во чего-то
// float - дробные числа | Координаты, скорость, время кадра
// double - более большое дробное число | Более точные расчеты, редакторы, физика вне realtime
// long - большие числа | Опыт, деньги, ID
// char - один символ или очень маленькое число
// bool - логическая | жив ли игрок, открыта ли дверь
// size_t - размер контейнера, а также можно получить индекс ячейки памяти
// int32_t - точный 32-битный int 
// uint32_t - беззнаковый 32-битный int
// int64_t - точный 64-битный int

// Сравнение double и float
// Почему double не всегда лучше float
// double точнее, но занимает больше памяти
// float a = 0.5f;    займет 4 байта
// double b = 0.5f;   займет 8 байт

// Беззнаковые типы данных

// Важно! Если допустить ошибку и выйти за диапазон в минус - то число как бы перевернется
unsigned int gold = 0; 
//gold = gold - 1; станет 2 147 483 647
// gold = std::max(0, gold - cost)
// безопасный максимальный вычет числа


// Kotlin:
// val damage = (baseDamage * multiplier).toInt()
// int damage = static_cast<int>(baseDamage * multiplier);
// static_cast<int> - Явное изменение типа данных

// Для использования in/out
#include <iostream>
// Для просмотра границ типов данных
#include <limits>
// Для использования фиксированных типов данных int32_t и int64_t
#include <cstdint>
// Для использования пространства имен std::
using namespace std;
#include <string>
#include <vector>

enum class ItemType{
    Weapon,
    Armor,
    Potion,
};  // Точка с запятой обязательна после класса enum/class/struct

struct Item{  // простой тип данных, похожий на data class у котлин
    string id;
    string name;
    ItemType type;
    int maxStack;
};

struct ItemStack{
    Item item;
    int count;
};

// Функция, которая переводит ItemType в текст
string ItemTypeToString(ItemType type){
    switch (type){  // Switch выбирает ветку по enum
        case ItemType::Weapon: return "Weapon";   // Если в enum weapon выбран - то вернуть текст
        case ItemType::Armor: return "Armor";
        case ItemType::Potion: return "Potion";
    }
    
    return "Unknown";
}

void PrintStack(const ItemStack& stack){
    cout << stack.item.name << endl;  // Печатаем имя предмета
    cout << " x" << stack.count << endl;
    cout << " [" << ItemTypeToString(stack.item.type) << "]" << endl;
    cout << endl;
}


#include <iostream>
#include <cmath>
using namespace std;

struct Enemy{
    string name;
    int hp;
    int armor;
};

int CalculateDamage(int baseDamage, float critMultiplier, int armor) {
    float rawDamage = baseDamage * critMultiplier;
    float afterArmor = rawDamage - armor;
    
    if (afterArmor < 0.0f){
        afterArmor = 0.0f;
    }
    
    return static_cast<int>(round(afterArmor));
}

void ApplyDamage(Enemy& enemy, int damage){
    enemy.hp = max(0, enemy.hp - damage);
}

int main(){
    Enemy slime{"Slime", 50, 3};
    
    int baseDamage = 20;
    float critMultiplier = 1.5f;
    
    int damage = CalculateDamage(baseDamage, critMultiplier, slime.armor);
    
    ApplyDamage(slime, damage);
    
    cout << "Enemy: " << slime.name << endl;
    cout << "Damage: " << damage << endl;
    cout << "Enemy hp: " << slime.hp << endl;
    
    return 0;
}


int main(){ // Точка входа программы с++ или точка запуска программы
    setlocale(LC_ALL, "Russia");
    
    Item potion {"potion_heal", "Healing potion", ItemType::Potion, 12};
    Item sword {"sword", "Sword", ItemType::Weapon, 1};
    
    // Список стаков инвентаря
    vector<ItemStack> inventory;
    
    inventory.push_back(ItemStack{potion, 6}); // Добавляем в инвентарь стак зелий
    inventory.push_back(ItemStack{sword, 1});
    
    cout << "Inventory: " << endl;
    
    for (const ItemStack& stack : inventory){
        PrintStack(stack);  // печатаем текущий стак
    }
    
    // struct не дает автоматически как в котлин: copy(), equals, hashCode и красивый toString
    
    cout << "bool: " << sizeof(bool) << " битов" << endl;
    cout << "char: " << sizeof(char) << " битов" << endl;
    cout << "int: " << sizeof(int) << " битов" << endl;
    cout << "float: " << sizeof(float) << " битов" << endl;
    cout << "double: " << sizeof(double) << " битов" << endl;
    cout << "int32_t: " << sizeof(int32_t) << " битов" << endl;
    cout << "int64_t: " << sizeof(int64_t) << " битов" << endl;
    // Вывод размеров всех типов данных
    
    cout << endl; // Вывод пустой строки
    
    cout << "=== Лимиты типов данных ===" << endl;
    cout << "int min :" << numeric_limits<int>::min() << endl; 
    cout << "int max :" << numeric_limits<int>::max() << endl;
    
    cout << "float min: " << numeric_limits<float>::min() << endl;
    cout << "float max: " << numeric_limits<float>::max() << endl;
    
    cout << "double min: " << numeric_limits<double>::min() << endl;
    cout << "double max: " << numeric_limits<double>::max() << endl;
    
    int baseDamage = 20;
    float critMultiplier = 1.5f;
    int armor = 7;
    
    float rawDamage = baseDamage * critMultiplier;  // Считаем урон до брони
    float afterArmor = rawDamage - armor;
    
    if (afterArmor < 0.0f){  // Проверяем, не ушел ли урон ниже нуля
        afterArmor = 0.0f;  // Если ушел ниже нуля - то ограничиваем нулем
    }
    
    int finalDamage = static_cast<int>(round(afterArmor));  // Округляем float
    cout << "baseDamage: " << baseDamage << endl;
    cout << "CritMultiplier: " << critMultiplier << endl;
    cout << "armor: " << armor << endl;
    cout << "rawDamage: " << rawDamage << endl;
    cout << "afterArmor: " << afterArmor << endl;
    cout << "finalDamage: " << finalDamage << endl;
    
    
    ///////////////////////////////////////////////
    // Калькулятор боевого урона
    // Нужно написать программу, которая:
    // У игрока есть базовый урон
    // У врага есть hp и броня
    // Есть множитель крит урона
    // Итоговый урон не может стать меньше 0
    // hp врага не может стать меньше 0
    // Все изменения выводятся в консоль
    // Сделать простой тип данных Enemy
    // Сделать функцию CalculateDamage(int baseDamage, float critDamage, int armor)
    // Функция с крит уроном:
    // Вычитает броню
    // Проверяет, не стал ли урон ниже 0.0f
    // Функция округляет и возвращает int
    //
    // Написать функцию ApplyDamage(Enemy& enemy, int damage) // Функция применения урона к врагу
    // Отнимаем здоровье врага
    // Проверяем, не ушло ли ниже 0
    // Ничего не возвращаем
    
    return 0;  // Сообщаем ОС, что программа завершена успешно и очистить память
}




























