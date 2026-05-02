#include "Leaderboard.hpp"
#include "PlayerStream.hpp"

#include <iostream>
#include <vector>
#include <cstdlib> // rand
#include <ctime>

void printTop(const std::vector<Player>& top) {
    std::cout << "Top Players (ascending by level):\n";
    for (const auto& p : top) {
        std::cout << p.name_ << " (Level " << p.level_ << ")\n";
    }
    std::cout << "-----------------------------\n";
}

void printCutoffs(const std::unordered_map<size_t, size_t>& cutoffs) {
    std::cout << "Cutoffs:\n";
    for (const auto& [count, level] : cutoffs) {
        std::cout << "After " << count << " players -> min level: " << level << "\n";
    }
    std::cout << "-----------------------------\n";
}

int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    //Creates sample players
    std::vector<Player> players;
    for (int i = 1; i <= 100; ++i) {
        size_t level = rand() % 1000 + 1;
        players.emplace_back("Player_" + std::to_string(i), level);
    }

    std::cout << "===== OFFLINE: HEAP RANK =====\n";
    auto players_copy1 = players;
    RankingResult heapRes = Offline::heapRank(players_copy1);
    printTop(heapRes.top_);
    std::cout << "Elapsed: " << heapRes.elapsed_ << " ms\n\n";

    std::cout << "===== OFFLINE: QUICKSELECT RANK =====\n";
    auto players_copy2 = players;
    RankingResult quickRes = Offline::quickSelectRank(players_copy2);
    printTop(quickRes.top_);
    std::cout << "Elapsed: " << quickRes.elapsed_ << " ms\n\n";

    std::cout << "===== ONLINE: STREAM RANK =====\n";
    VectorPlayerStream stream(players);

    size_t reporting_interval = 10;
    RankingResult onlineRes = Online::rankIncoming(stream, reporting_interval);

    printTop(onlineRes.top_);
    printCutoffs(onlineRes.cutoffs_);
    std::cout << "Elapsed: " << onlineRes.elapsed_ << " ms\n";

    return 0;
}
