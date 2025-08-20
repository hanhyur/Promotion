#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "Player.h"
#include "Warrior.h"
#include "Magician.h"
#include "Thief.h"
#include "Archer.h"
#include "Monster.h"

const int MAX_PLAYERS = 4;

int main() {
    srand(time(0)); // 랜덤 시드 초기화

    std::string job_names[] = { "전사", "마법사", "도적", "궁수" };
    std::vector<Player*> players;

    std::cout << "< 파티원 구성 >" << std::endl;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        int job_choice = 0;
        std::string nickname;

        std::cout << "\n* 파티원 " << i + 1 << "의 닉네임을 입력해주세요: ";
        std::cin >> nickname;

        std::cout << "* 원하시는 직업을 선택해주세요." << std::endl;
        for (int j = 0; j < 4; j++) {
            std::cout << (j + 1) << ". " << job_names[j] << std::endl;
        }
        std::cout << "선택: ";
        std::cin >> job_choice;

        Player* new_player = nullptr;
        switch (job_choice) {
        case 1:
            new_player = new Warrior(nickname);
            break;
        case 2:
            new_player = new Magician(nickname);
            break;
        case 3:
            new_player = new Thief(nickname);
            break;
        case 4:
            new_player = new Archer(nickname);
            break;
        default:
            std::cout << "잘못된 입력입니다. 해당 파티원은 생성되지 않습니다." << std::endl;
            break;
        }
        if (new_player != nullptr) {
            players.push_back(new_player);
        }
    }

    std::cout << "\n...파티 구성 완료!" << std::endl;

    Monster* monster = new Monster("슬라임");
    std::cout << "\n" << monster->getName() << "이(가) 나타났다!" << std::endl;

    int turn = 1;
    while (monster->getHP() > 0 && !players.empty()) {
        std::cout << "\n--- Turn " << turn << " ---" << std::endl;

        // 플레이어 공격
        std::cout << "\n[플레이어 턴]" << std::endl;
        for (Player* player : players) {
            if (player->getHP() > 0) {
                player->attack(monster);
                if (monster->getHP() <= 0) break;
            }
        }

        if (monster->getHP() <= 0) {
            break; // 몬스터가 죽으면 전투 종료
        }

        // 몬스터 공격
        std::cout << "\n[몬스터 턴]" << std::endl;
        int target_index = rand() % players.size();
        Player* target_player = players[target_index];
        monster->attack(target_player);

        // 죽은 플레이어 파티에서 제거
        if (target_player->getHP() <= 0) {
            players.erase(players.begin() + target_index);
            if (players.empty()) {
                std::cout << "\n모든 파티원이 쓰러졌습니다..." << std::endl;
                break; // 모든 플레이어가 죽으면 전투 종료
            }
        }
        turn++;
    }

    // 메모리 해제
    for (Player* player : players) {
        delete player;
    }
    delete monster;

    return 0;
}
