#include "Thief.h"
#include "Monster.h"
#include <iostream>

Thief::Thief(std::string nickname) : Player(nickname) {
    this->job_name = "도적";
    this->HP = 100;
    this->MP = 70;
    this->power = 25;
    this->defence = 15;
    this->accuracy = 20;
    this->speed = 25;
}

void Thief::attack() {
    std::cout << "* " << this->nickname << "이(가) 단검으로 빠르게 공격합니다!" << std::endl;
}

void Thief::attack(Monster* monster) {
    int total_damage = this->power - monster->getDefence();
    if (total_damage < 1) {
        total_damage = 1;
    }
    int hit_damage = total_damage / 5;
    if (hit_damage < 1) {
        hit_damage = 1;
    }

    for (int i = 0; i < 5; ++i) {
        std::cout << "* " << this->nickname << "이(가) " << monster->getName() << "에게 " << hit_damage << "의 피해를 입혔다! (단검 공격)" << std::endl;
        bool isSurvived = monster->setHP(monster->getHP() - hit_damage);
        if (!isSurvived) {
            std::cout << "* " << monster->getName() << "을(를) 쓰러트렸다!" << std::endl;
            return;
        }
    }
    std::cout << "* " << monster->getName() << "의 남은 HP: " << monster->getHP() << std::endl;
}