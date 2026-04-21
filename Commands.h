#pragma once
#include "Entity.h"
#include <list>
#include <string>
#include <iostream>
#include <stdexcept>

using namespace std;

inline void requireArgs(const list<string>& args, size_t expected, const string& cmdName) {
    if (args.size() != expected)
        throw invalid_argument(cmdName + ": se esperaban " +
                               to_string(expected) + " argumento(s), se recibieron " +
                               to_string(args.size()));
}

inline float toFloat(const string& s, const string& ctx) {
    try { return stof(s); }
    catch (...) { throw invalid_argument(ctx + ": '" + s + "' no es un número válido"); }
}

inline int toInt(const string& s, const string& ctx) {
    try { return stoi(s); }
    catch (...) { throw invalid_argument(ctx + ": '" + s + "' no es un entero válido"); }
}

// ─────────────────────────────────────────────
//  1. Función libre: move
// ─────────────────────────────────────────────
inline void cmdMove(Entity& entity, const list<string>& args) {
    requireArgs(args, 2, "move");
    auto it = args.begin();
    float nx = toFloat(*it, "move"); ++it;
    float ny = toFloat(*it, "move");
    entity.move(nx, ny);
    cout << "[move] Entidad movida a (" << nx << ", " << ny << ")\n";
}

// Función libre reset
inline void cmdReset(Entity& entity, const list<string>& args) {
    requireArgs(args, 0, "reset");
    entity.reset();
    cout << "[reset] Entidad restaurada a estado inicial\n";
}

// Función libre levelup
inline void cmdLevelUp(Entity& entity, const list<string>& args) {
    requireArgs(args, 0, "levelup");
    entity.levelUp();
    cout << "[levelup] Nivel aumentado a " << entity.getLevel() << "\n";
}


class DamageCommand {
private:
    Entity& entity;
    int useCount;
    int maxUses;

public:
    explicit DamageCommand(Entity& e, int maxUses = 100)
        : entity(e), useCount(0), maxUses(maxUses) {}

    void operator()(const list<string>& args) {
        requireArgs(args, 1, "damage");
        if (useCount >= maxUses) {
            cout << "[damage] Límite de usos alcanzado (" << maxUses << ")\n";
            return;
        }
        float amount = toFloat(args.front(), "damage");
        if (amount < 0) throw invalid_argument("damage: el valor no puede ser negativo");
        entity.damage(amount);
        ++useCount;
        cout << "[damage] -" << amount << " HP | Usos: " << useCount
             << "/" << maxUses << " | HP actual: " << entity.getHp() << "\n";
    }

    int getUseCount() const { return useCount; }
};

//ResourceCommand
class ResourceCommand {
private:
    Entity& entity;
    int transactionCount;

public:
    explicit ResourceCommand(Entity& e) : entity(e), transactionCount(0) {}

    void operator()(const list<string>& args) {
        requireArgs(args, 1, "resource");
        int amount = toInt(args.front(), "resource");
        entity.addResources(amount);
        ++transactionCount;
        cout << "[resource] " << (amount >= 0 ? "+" : "") << amount
             << " recursos | Total transacciones: " << transactionCount
             << " | Recursos actuales: " << entity.getResources() << "\n";
    }

    int getTransactionCount() const { return transactionCount; }
};


class LimitedHealCommand {
private:
    Entity& entity;
    int healCount;
    int healLimit;

public:
    explicit LimitedHealCommand(Entity& e, int limit = 5)
        : entity(e), healCount(0), healLimit(limit) {}

    void operator()(const list<string>& args) {
        requireArgs(args, 1, "heal");
        if (healCount >= healLimit) {
            cout << "[heal] Sin cargas de curación restantes (límite: " << healLimit << ")\n";
            return;
        }
        float amount = toFloat(args.front(), "heal");
        if (amount < 0) throw invalid_argument("heal: el valor no puede ser negativo");
        entity.heal(amount);
        ++healCount;
        cout << "[heal] +" << amount << " HP | Cargas usadas: " << healCount
             << "/" << healLimit << " | HP actual: " << entity.getHp() << "\n";
    }

    int getHealCount() const { return healCount; }
};
