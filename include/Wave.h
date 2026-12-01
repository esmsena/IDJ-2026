#ifndef WAVE_H
#define WAVE_H

#include <vector>

// Uma wave e um preset de fila de comandos: criar Zombie, criar NPC ou esperar.
class Wave {
public:
    class Command {
    public:
        enum CommandType { SPAWN_ZOMBIE, SPAWN_NPC, WAIT };

        Command(CommandType type, float seconds = 0.0f) : type(type), seconds(seconds) {}

        CommandType type;
        float seconds;
    };

    Wave();
    // Preset simples: um Zombie a cada cooldown segundos.
    Wave(int zombies, float cooldown);

    Wave& Zombies(int amount);
    Wave& Npcs(int amount);
    Wave& Wait(float seconds);

    int zombies;
    float cooldown;
    std::vector<Command> commands;
};

#endif
