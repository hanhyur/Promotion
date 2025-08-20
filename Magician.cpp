#include "Magician.h"
#include "Monster.h"
#include <iostream>

Magician::Magician(std::string nickname) : Player(nickname) {
    this->job_name = "마법사";
    this->HP = 80;
    this->MP = 150;
    this->power = 40;
    this->defence = 10;
    this->accuracy = 15;
    this->speed = 10;
}

void Magician::attack() {
    std::cout << "* " << this->nickname << "이(가) 파이어볼을 시전합니다!" << std::endl;
}

void Magician::attack(Monster* monster) {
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