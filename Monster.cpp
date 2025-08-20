#include "Monster.h"
#include "Player.h"
#include <iostream>

Monster::Monster(std::string name) {
    this->name = name;
    this->HP = 100;
    this->power = 30;
    this->defence = 10;
    this->speed = 10;
}

void Monster::attack(Player* player) {
    std::cout << "* " << this->name << "이(가) " << player->getNickname() << "에게 공격을 시전했습니다!" << std::endl;
    int damage = this->power - player->getDefence();
    if (damage < 1) {
        damage = 1;
    }

    std::cout << "* " << player->getNickname() << "은(는) " << damage << "의 피해를 입었다!" << std::endl;
    bool isSurvived = player->setHP(player->getHP() - damage);

    if (isSurvived) {
        std::cout << "* " << player->getNickname() << "의 남은 HP: " << player->getHP() << std::endl;
    }
    else {
        std::cout << "* " << player->getNickname() << "이(가) 쓰러졌습니다." << std::endl;
        std::cout << "* " << this->name << "의 승리!" << std::endl;
    }
}

std::string Monster::getName() { return name; }
int Monster::getHP() { return HP; }
int Monster::getPower() { return power; }
int Monster::getDefence() { return defence; }
int Monster::getSpeed() { return speed; }

void Monster::setName(std::string name) { this->name = name; }

bool Monster::setHP(int HP) {
    this->HP = HP;
    if (this->HP <= 0) {
        this->HP = 0;
        return false;
    }
    return true;
}

void Monster::setPower(int power) { this->power = power; }
void Monster::setDefence(int defence) { this->defence = defence; }
void Monster::setSpeed(int speed) { this->speed = speed; }
