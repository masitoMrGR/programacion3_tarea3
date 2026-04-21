#pragma once
#include "Entity.h"
#include <functional>
#include <map>
#include <list>
#include <string>
#include <iostream>
#include <stdexcept>

using namespace std;

// Tipo de comando según la tarea
using Command = function<void(const list<string>&)>;

class CommandCenter {
private:
    map<string, Command> commands;

    // Historial: cada entrada describe el comando y el estado antes/después
    list<string> history;

    map<string, list<pair<string, list<string>>>> macros;

    Entity& entity;

    void logHistory(const string& cmdName, const string& before, const string& after) {
        string entry = "CMD[" + cmdName + "] | ANTES: " + before + " | DESPUES: " + after;
        history.push_back(entry);
    }

public:
    explicit CommandCenter(Entity& e) : entity(e) {}

    void registerCommand(const string& name, Command cmd) {
        commands[name] = cmd;
        cout << "[CommandCenter] Comando registrado: '" << name << "'\n";
    }

    void execute(const string& name, const list<string>& args) {
        map<string, Command>::iterator it = commands.find(name);
        if (it == commands.end()) {
            cerr << "[CommandCenter] ERROR: Comando '" << name << "' no encontrado\n";
            return;
        }

        string before = entity.statusString();
        try {
            it->second(args);
            string after = entity.statusString();
            logHistory(name, before, after);
        } catch (const exception& ex) {
            cerr << "[CommandCenter] ERROR en '" << name << "': " << ex.what() << "\n";
            logHistory(name + "(ERROR)", before, before);
        }
    }

    void removeCommand(const string& name) {
        map<string, Command>::iterator it = commands.find(name);
        if (it == commands.end()) {
            cerr << "[CommandCenter] WARN: No se puede eliminar '" << name
                 << "' (no existe)\n";
            return;
        }
        commands.erase(it);
        cout << "[CommandCenter] Comando eliminado: '" << name << "'\n";
    }

    void registerMacro(
        const string& name,
        const list<pair<string, list<string>>>& steps)
    {
        macros[name] = steps;
        cout << "[CommandCenter] Macro registrado: '" << name
             << "' con " << steps.size() << " pasos\n";
    }

    void executeMacro(const string& name) {
        auto macroIt = macros.find(name);
        if (macroIt == macros.end()) {
            cerr << "[CommandCenter] ERROR: Macro '" << name << "' no encontrado\n";
            return;
        }

        cout << "\n>>> Ejecutando macro: '" << name << "' <<<\n";

        list<pair<string, list<string>>>::iterator stepIt = macroIt->second.begin();

        while (stepIt != macroIt->second.end()) {
            const string& cmdName = stepIt->first;

            map<string, Command>::iterator cmdIt = commands.find(cmdName);
            if (cmdIt == commands.end()) {
                cerr << "[CommandCenter] ERROR en macro '" << name
                     << "': el comando '" << cmdName << "' no existe. Macro abortado.\n";
                return;
            }

            execute(cmdName, stepIt->second);
            ++stepIt;
        }

        cout << ">>> Macro '" << name << "' completado <<<\n\n";
    }

    void printHistory() const {
        cout << "\n=== Historial de ejecución (" << history.size() << " entradas) ===\n";
        list<string>::const_iterator it = history.begin();
        int idx = 1;
        while (it != history.end()) {
            cout << "  " << idx++ << ". " << *it << "\n";
            ++it;
        }
        cout << "===========================================\n\n";
    }

    // Listar comandos registrados
    void listCommands() const {
        cout << "\n=== Comandos disponibles (" << commands.size() << ") ===\n";
        map<string, Command>::const_iterator it = commands.begin();
        while (it != commands.end()) {
            cout << "  - " << it->first << "\n";
            ++it;
        }
        cout << "===========================\n\n";
    }
};
