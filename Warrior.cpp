#include "Warrior.h"
#include "Monster.h"
#include <iostream>

Warrior::Warrior(std::string nickname) : Player(nickname) {
    this->job_name = "전사";
    this->HP = 150;
    this->MP = 50;
    this->power = 30;
    this->defence = 25;
    this->accuracy = 10;
    this->speed = 5;
}

void Warrior::attack() {
    std::cout << "* " << this->nickname << "이(가) 검을 휘둘러 공격합니다!" << std::endl;
}

void Warrior::attack(Monster* monster) {
    int damage = this->power - monster->getDefence();
    if (damage < 1) {
        damage = 1;
    }

    std::cout << "* " << this->nickname << "이(가) " << monster->getName() << "에게 " << damage << "의 피해를 입혔다!" << std::endl;

    bool isSurvived = monster->setHP(monster->getHP() - damage);
    if (isSurvived) {
        std::cout << "* " << monster->getName() << "의 남은 HP: " << monster->getHP() << std::endl;
    }
    else {
        std::cout << "* " << monster->getName() << "을(를) 쓰러트렸다!" << std::endl;
    }
}