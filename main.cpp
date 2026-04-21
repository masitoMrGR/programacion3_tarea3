#include "Entity.h"
#include "Commands.h"
#include "CommandCenter.h"

#include <iostream>
#include <list>
#include <string>

using namespace std;


static void section(const string& title) {
    cout << "\n╔══════════════════════════════════════════════╗\n";
    cout << "  " << title << "\n";
    cout << "╚══════════════════════════════════════════════╝\n";
}

int main() {


    //  Aca creamos la entidad
    Entity hero("HeroX", 100.0f, 1);

    //  Aca creamos el CommandCenter
    CommandCenter center(hero);

    //  REGISTRO DE COMANDOS
    section("REGISTRO DE COMANDOS");

    // ── 1. Funciones libres (envueltas en lambda para adaptar firma) ──
    center.registerCommand("move", [&hero](const list<string>& args) {
        cmdMove(hero, args);
    });

    center.registerCommand("reset", [&hero](const list<string>& args) {
        cmdReset(hero, args);
    });

    center.registerCommand("levelup", [&hero](const list<string>& args) {
        cmdLevelUp(hero, args);
    });

    center.registerCommand("status", [&hero](const list<string>& args) {
        (void)args;
        cout << "[status] ";
        hero.printStatus();
    });


    int boostAmount = 25;
    center.registerCommand("boost", [&hero, boostAmount](const list<string>& args) {
        (void)args;
        hero.addResources(boostAmount);
        cout << "[boost] +" << boostAmount << " recursos (fijo) | Recursos: "
             << hero.getResources() << "\n";
    });

    // Lambda: info – muestra nombre y nivel sin modificar estado
    center.registerCommand("info", [&hero](const list<string>& args) {
        (void)args;
        cout << "[info] Nombre: " << hero.getName()
             << " | Nivel: " << hero.getLevel() << "\n";
    });

    DamageCommand      damageCmd(hero, 10);   
    ResourceCommand    resourceCmd(hero);
    LimitedHealCommand healCmd(hero, 5);      

    center.registerCommand("damage",   damageCmd);
    center.registerCommand("resource", resourceCmd);
    center.registerCommand("heal",     healCmd);

    center.listCommands();

    section("COMANDOS VÁLIDOS");

    // status (x3)
    { list<string> args; center.execute("status", args); }
    { list<string> args; center.execute("status", args); }
    { list<string> args; center.execute("status", args); }

    // move (x3)
    { list<string> args{"10", "20"}; center.execute("move", args); }
    { list<string> args{"0",  "5"};  center.execute("move", args); }
    { list<string> args{"-3", "7"};  center.execute("move", args); }

    // heal (x3)
    { list<string> args{"15"};  center.execute("heal", args); }
    { list<string> args{"7.5"}; center.execute("heal", args); }
    { list<string> args{"20"};  center.execute("heal", args); }

    // damage (x3)
    { list<string> args{"10"};   center.execute("damage", args); }
    { list<string> args{"25.5"}; center.execute("damage", args); }
    { list<string> args{"5"};    center.execute("damage", args); }

    // resource (x3)
    { list<string> args{"30"};  center.execute("resource", args); }
    { list<string> args{"-10"}; center.execute("resource", args); }
    { list<string> args{"50"};  center.execute("resource", args); }

    // boost (x3)
    { list<string> args; center.execute("boost", args); }
    { list<string> args; center.execute("boost", args); }
    { list<string> args; center.execute("boost", args); }

    // info (x3)
    { list<string> args; center.execute("info", args); }
    { list<string> args; center.execute("info", args); }
    { list<string> args; center.execute("info", args); }

    // levelup (x3)
    { list<string> args; center.execute("levelup", args); }
    { list<string> args; center.execute("levelup", args); }
    { list<string> args; center.execute("levelup", args); }

    // reset (x3)
    { list<string> args; center.execute("reset", args); }
    { list<string> args; center.execute("reset", args); }
    { list<string> args; center.execute("reset", args); }

    section("COMANDOS INVÁLIDOS (manejo de errores)");

    { list<string> args; center.execute("fly", args); }

    { list<string> args{"abc", "20"}; center.execute("move", args); }

    { list<string> args{"10"}; center.execute("move", args); }

    { list<string> args{"-5"}; center.execute("heal", args); }

    { list<string> args{"mucho"}; center.execute("damage", args); }


    { list<string> args; center.execute("resource", args); }

    section("ELIMINACIÓN DINÁMICA DE COMANDOS");

    center.removeCommand("boost");
    center.removeCommand("info");
    center.removeCommand("nonexistent"); 

    { list<string> args; center.execute("boost", args); }
    { list<string> args; center.execute("info",  args); }

    center.listCommands();

    section("MACRO COMANDOS");

    {
        list<pair<string, list<string>>> steps;
        steps.push_back({"heal",   {"10"}});
        steps.push_back({"status", {}});
        center.registerMacro("heal_and_status", steps);
    }

    {
        list<pair<string, list<string>>> steps;
        steps.push_back({"damage", {"30"}});
        steps.push_back({"damage", {"15"}});
        steps.push_back({"heal",   {"5"}});
        steps.push_back({"status", {}});
        center.registerMacro("battle_sequence", steps);
    }

    {
        list<pair<string, list<string>>> steps;
        steps.push_back({"reset",    {}});
        steps.push_back({"levelup",  {}});
        steps.push_back({"resource", {"100"}});
        steps.push_back({"status",   {}});
        center.registerMacro("full_restore", steps);
    }


    {
        list<pair<string, list<string>>> steps;
        steps.push_back({"heal",  {"10"}});
        steps.push_back({"boost", {}});     
        steps.push_back({"status",{}});
        center.registerMacro("bad_macro", steps);
    }

    center.executeMacro("heal_and_status");
    center.executeMacro("battle_sequence");
    center.executeMacro("full_restore");
    center.executeMacro("bad_macro");          
    center.executeMacro("nonexistent_macro");  

    //  ESTADO FINAL
    section("ESTADO FINAL DEL SISTEMA");

    cout << "Estado final de la entidad:\n  ";
    hero.printStatus();

    center.printHistory();

    return 0;
}
