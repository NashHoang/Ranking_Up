#include "Leaderboard.hpp"
#include <algorithm>
#include <chrono>

/**
 * @brief Constructor for RankingResult with top players, cutoffs, and elapsed time.
 *
 * @param top Vector of top-ranked Player objects, in sorted order.
 * @param cutoffs Map of player count thresholds to minimum level cutoffs.
 *   NOTE: This is only ever non-empty for Online::rankIncoming().
 *         This parameter & the corresponding member should be empty
 *         for all Offline algorithms.
 * @param elapsed Time taken to calculate the ranking, in seconds.
 */
RankingResult::RankingResult(const std::vector<Player>& top, const std::unordered_map<size_t, size_t>& cutoffs, double elapsed)
    : top_ { top }
    , cutoffs_ { cutoffs }
    , elapsed_ { elapsed }
{
}

namespace Offline {

RankingResult heapRank(std::vector<Player>& players) {

    using namespace std::chrono;

    auto start = high_resolution_clock::now();

    size_t n = players.size();
    size_t k = n / 10; // floor

    if (k == 0) {
        return RankingResult({}, {}, 0);
    }

    // Step 1: Build max heap
    std::make_heap(players.begin(), players.end());

    // Step 2: Extract max k times
    for (size_t i = 0; i < k; ++i) {
        std::pop_heap(players.begin(), players.end() - i);
    }

    // Step 3: Get top k elements
    auto top_start = players.end() - k;

    // Step 4: Sort them ascending
    std::sort(top_start, players.end());

    std::vector<Player> top(top_start, players.end());

    auto end = high_resolution_clock::now();
    double elapsed = duration<double, std::milli>(end - start).count();

    return RankingResult(top, {}, elapsed);
}}

namespace Offline {

int partition(std::vector<Player>& arr, int low, int high) {
    Player pivot = arr[high];
    int i = low;

    for (int j = low; j < high; ++j) {
        if (arr[j] < pivot) {
            std::swap(arr[i], arr[j]);
            i++;
        }
    }

    std::swap(arr[i], arr[high]);
    return i;
}

void quickSelect(std::vector<Player>& arr, int low, int high, int target) {
    if (low >= high) return;

    int pivotIndex = partition(arr, low, high);

    if (pivotIndex == target) return;
    else if (pivotIndex < target)
        quickSelect(arr, pivotIndex + 1, high, target);
    else
        quickSelect(arr, low, pivotIndex - 1, target);
}

RankingResult quickSelectRank(std::vector<Player>& players) {
    using namespace std::chrono;

    auto start = high_resolution_clock::now();

    size_t n = players.size();
    size_t k = n / 10;

    if (k == 0) {
        return RankingResult({}, {}, 0);
    }

    int target = n - k;

    // Step 1: Partition so top k are at end
    quickSelect(players, 0, n - 1, target);

    // Step 2: Sort only top k
    auto top_start = players.begin() + target;
    std::sort(top_start, players.end());

    std::vector<Player> top(top_start, players.end());

    auto end = high_resolution_clock::now();
    double elapsed = duration<double, std::milli>(end - start).count();

    return RankingResult(top, {}, elapsed);
}}

namespace Online {

void replaceMin(PlayerIt first, PlayerIt last, Player& target) {
    // Put new value at root
    *first = std::move(target);

    auto size = last - first;
    size_t i = 0;

    while (true) {
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;
        size_t smallest = i;

        if (left < size && *(first + left) < *(first + smallest)) {
            smallest = left;
        }

        if (right < size && *(first + right) < *(first + smallest)) {
            smallest = right;
        }

        if (smallest == i) break;

        std::swap(*(first + i), *(first + smallest));
        i = smallest;
    }
}}

#include <algorithm>
#include <chrono>

namespace Online {

RankingResult rankIncoming(PlayerStream& stream, const size_t& reporting_interval) {
    using namespace std::chrono;

    auto start = high_resolution_clock::now();

    std::vector<Player> heap;
    std::unordered_map<size_t, size_t> cutoffs;

    size_t count = 0;

    while (stream.remaining() > 0) {
        Player p = stream.nextPlayer();
        count++;

        if (heap.size() < reporting_interval) {
            heap.push_back(p);

            if (heap.size() == reporting_interval) {
                std::make_heap(heap.begin(), heap.end(), std::greater<Player>());
            }
        } else {
            // heap[0] is min
            if (p > heap.front()) {
                replaceMin(heap.begin(), heap.end(), p);
            }
        }

        if (count % reporting_interval == 0 && !heap.empty()) {
            cutoffs[count] = heap.front().level_;
        }
    }

    // Final cutoff (even if not multiple)
    if (!heap.empty()) {
        cutoffs[count] = heap.front().level_;
    }

    // Sort ascending
    std::sort(heap.begin(), heap.end());

    auto end = high_resolution_clock::now();
    double elapsed = duration<double, std::milli>(end - start).count();

    return RankingResult(heap, cutoffs, elapsed);
}

}