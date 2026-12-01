#include "Wave.h"

Wave::Wave() : zombies(0), cooldown(0.0f) {}

Wave::Wave(int zombies, float cooldown) : Wave() {
    for (int index = 0; index < zombies; ++index) {
        Wait(cooldown);
        Zombies(1);
    }
    this->cooldown = cooldown;
}

Wave& Wave::Zombies(int amount) {
    for (int index = 0; index < amount; ++index) {
        commands.emplace_back(Command::SPAWN_ZOMBIE);
    }
    zombies += amount;
    return *this;
}

Wave& Wave::Npcs(int amount) {
    for (int index = 0; index < amount; ++index) {
        commands.emplace_back(Command::SPAWN_NPC);
    }
    return *this;
}

Wave& Wave::Wait(float seconds) {
    commands.emplace_back(Command::WAIT, seconds);
    return *this;
}
