#pragma once
#include <string>
#include <iostream>

using namespace std;

class Entity {
private:
    string name;
    float hp;
    float maxHp;
    int level;
    float x, y;
    int resources;

public:
    Entity(const string& name, float maxHp = 100.0f, int level = 1)
        : name(name), hp(maxHp), maxHp(maxHp), level(level), x(0), y(0), resources(50) {}

    // --- Getters ---
    string getName()  const { return name; }
    float  getHp()    const { return hp; }
    float  getMaxHp() const { return maxHp; }
    int    getLevel() const { return level; }
    float  getX()     const { return x; }
    float  getY()     const { return y; }
    int    getResources() const { return resources; }

    // Declaraciones y modificionaces---
    void move(float nx, float ny) {
        x = nx;
        y = ny;
    }

    void heal(float amount) {
        if (amount < 0) return;
        hp += amount;
        if (hp > maxHp) hp = maxHp;
    }

    void damage(float amount) {
        if (amount < 0) return;
        hp -= amount;
        if (hp < 0) hp = 0;
    }

    void reset() {
        hp = maxHp;
        x = 0;
        y = 0;
        resources = 50;
    }

    void addResources(int amount) {
        resources += amount;
        if (resources < 0) resources = 0;
    }

    void levelUp() {
        ++level;
        maxHp += 20.0f;
        hp = maxHp;
    }

    string statusString() const {
        return "[" + name + "] HP:" + to_string(hp) + "/" + to_string(maxHp)
             + " Pos:(" + to_string(x) + "," + to_string(y) + ")"
             + " Lvl:" + to_string(level)
             + " Res:" + to_string(resources);
    }

    void printStatus() const {
        cout << statusString() << "\n";
    }
};
