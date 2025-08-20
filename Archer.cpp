#include "Archer.h"
#include "Monster.h"
#include <iostream>

Archer::Archer(std::string nickname) : Player(nickname) {
    this->job_name = "궁수";
    this->HP = 110;
    this->MP = 80;
    this->power = 28;
    this->defence = 12;
    this->accuracy = 25;
    this->speed = 15;
}

void Archer::attack() {
    std::cout << "* " << this->nickname << "이(가) 활을 쏘아 공격합니다!" << std::endl;
}

void Archer::attack(Monster* monster) {
    int total_damage = this->power - monster->getDefence();
    if (total_damage < 1) {
        total_damage = 1;
    }
    int hit_damage = total_damage / 3;
    if (hit_damage < 1) {
        hit_damage = 1;
    }

    for (int i = 0; i < 3; ++i) {
        std::cout << "* " << this->nickname << "이(가) " << monster->getName() << "에게 " << hit_damage << "의 피해를 입혔다! (화살 공격)" << std::endl;
        bool isSurvived = monster->setHP(monster->getHP() - hit_damage);
        if (!isSurvived) {
            std::cout << "* " << monster->getName() << "을(를) 쓰러트렸다!" << std::endl;
            return;
        }
    }
    std::cout << "* " << monster->getName() << "의 남은 HP: " << monster->getHP() << std::endl;
}